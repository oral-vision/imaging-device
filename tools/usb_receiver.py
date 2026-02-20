#!/usr/bin/env python3
"""
USB Image Receiver with Live Streaming for Oral Cancer Detection Camera

Receives JPEG images from ESP32-C6 over USB serial connection.
- Streams live preview frames to browser at http://localhost:8080
- Saves captured images to the captures/ directory when button is released

Usage:
    python usb_receiver.py --port COM3        # Windows
    python usb_receiver.py --port /dev/ttyUSB0  # Linux
    python usb_receiver.py --port /dev/cu.usbmodem*  # macOS

Protocol:
    <FRAME:size>     - Preview frame for streaming (not saved)
    base64 data
    <FRAME_END>
    
    <CAPTURE:size>   - Final capture to save to disk
    base64 data
    <CAPTURE_END>
"""

import argparse
import base64
import re
import sys
import threading
import time
from datetime import datetime
from pathlib import Path

try:
    import serial
    import serial.tools.list_ports
except ImportError:
    print("ERROR: pyserial not installed. Run: pip install pyserial")
    sys.exit(1)

try:
    from flask import Flask, Response, render_template_string
except ImportError:
    print("ERROR: flask not installed. Run: pip install flask")
    sys.exit(1)


# HTML template for the viewer page
HTML_TEMPLATE = """
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Oral Vision - Live Stream</title>
    <style>
        @import url('https://fonts.googleapis.com/css2?family=JetBrains+Mono:wght@400;600&display=swap');
        
        * {
            margin: 0;
            padding: 0;
            box-sizing: border-box;
        }
        
        body {
            font-family: 'JetBrains Mono', monospace;
            background: linear-gradient(135deg, #0a0a0f 0%, #1a1a2e 50%, #0f0f1a 100%);
            min-height: 100vh;
            display: flex;
            flex-direction: column;
            align-items: center;
            padding: 2rem;
            color: #e0e0e0;
        }
        
        .container {
            max-width: 900px;
            width: 100%;
        }
        
        header {
            text-align: center;
            margin-bottom: 2rem;
        }
        
        h1 {
            font-size: 1.8rem;
            font-weight: 600;
            color: #00ff88;
            text-shadow: 0 0 20px rgba(0, 255, 136, 0.3);
            letter-spacing: 2px;
            margin-bottom: 0.5rem;
        }
        
        .subtitle {
            color: #666;
            font-size: 0.85rem;
        }
        
        .stream-container {
            background: #111118;
            border: 1px solid #2a2a3a;
            border-radius: 12px;
            padding: 1rem;
            box-shadow: 
                0 4px 30px rgba(0, 0, 0, 0.5),
                inset 0 1px 0 rgba(255, 255, 255, 0.05);
        }
        
        .stream-header {
            display: flex;
            justify-content: space-between;
            align-items: center;
            margin-bottom: 1rem;
            padding-bottom: 0.75rem;
            border-bottom: 1px solid #2a2a3a;
        }
        
        .status {
            display: flex;
            align-items: center;
            gap: 0.5rem;
            font-size: 0.8rem;
        }
        
        .status-dot {
            width: 8px;
            height: 8px;
            border-radius: 50%;
            background: #00ff88;
            animation: pulse 2s infinite;
        }
        
        @keyframes pulse {
            0%, 100% { opacity: 1; box-shadow: 0 0 8px #00ff88; }
            50% { opacity: 0.5; box-shadow: 0 0 4px #00ff88; }
        }
        
        .stream-wrapper {
            position: relative;
            background: #000;
            border-radius: 8px;
            overflow: hidden;
            aspect-ratio: 4/3;
        }
        
        #stream {
            width: 100%;
            height: 100%;
            object-fit: contain;
            display: block;
        }
        
        .placeholder {
            position: absolute;
            inset: 0;
            display: flex;
            flex-direction: column;
            align-items: center;
            justify-content: center;
            color: #444;
            font-size: 0.9rem;
        }
        
        .placeholder-icon {
            font-size: 3rem;
            margin-bottom: 1rem;
            opacity: 0.5;
        }
        
        .instructions {
            margin-top: 2rem;
            background: #111118;
            border: 1px solid #2a2a3a;
            border-radius: 12px;
            padding: 1.5rem;
        }
        
        .instructions h2 {
            font-size: 1rem;
            color: #00ff88;
            margin-bottom: 1rem;
        }
        
        .instructions ol {
            list-style-position: inside;
            color: #888;
            font-size: 0.85rem;
            line-height: 1.8;
        }
        
        .instructions li::marker {
            color: #00ff88;
        }
        
        .highlight {
            color: #ff6b6b;
            font-weight: 600;
        }
        
        footer {
            margin-top: 2rem;
            text-align: center;
            color: #444;
            font-size: 0.75rem;
        }
    </style>
</head>
<body>
    <div class="container">
        <header>
            <h1>ORAL VISION</h1>
            <p class="subtitle">Live Camera Stream</p>
        </header>
        
        <div class="stream-container">
            <div class="stream-header">
                <div class="status">
                    <div class="status-dot"></div>
                    <span>STREAMING</span>
                </div>
                <span style="color: #444; font-size: 0.75rem;">localhost:8080</span>
            </div>
            <div class="stream-wrapper">
                <img id="stream" src="/stream" alt="Live Stream" 
                     onerror="this.style.display='none'; document.querySelector('.placeholder').style.display='flex';"
                     onload="this.style.display='block'; document.querySelector('.placeholder').style.display='none';">
                <div class="placeholder">
                    <div class="placeholder-icon">📷</div>
                    <div>Waiting for stream...</div>
                    <div style="margin-top: 0.5rem; font-size: 0.75rem;">Hold the button to start</div>
                </div>
            </div>
        </div>
        
        <div class="instructions">
            <h2>How to Use</h2>
            <ol>
                <li><span class="highlight">Hold</span> the button to stream live preview</li>
                <li><span class="highlight">Release</span> the button to capture and save</li>
                <li>Captured images saved to <code style="color: #00ff88;">captures/</code> folder</li>
            </ol>
        </div>
        
        <footer>
            Oral Cancer Detection Camera System
        </footer>
    </div>
</body>
</html>
"""


class USBStreamReceiver:
    def __init__(self, port, baud_rate=115200, output_dir=None, web_port=8080):
        self.port = port
        self.baud_rate = baud_rate
        
        # Default to captures/ folder next to this script
        if output_dir is None:
            script_dir = Path(__file__).parent.resolve()
            self.output_dir = script_dir / "captures"
        else:
            self.output_dir = Path(output_dir).resolve()
        
        self.output_dir.mkdir(parents=True, exist_ok=True)
        print(f"[Setup] Captures will be saved to: {self.output_dir}")
        self.serial_conn = None
        self.capture_count = 0
        self.web_port = web_port
        
        # Thread-safe frame storage
        self.current_frame = None
        self.frame_lock = threading.Lock()
        self.running = False
        
        # Flask app
        self.app = Flask(__name__)
        self._setup_routes()
        
    def _setup_routes(self):
        """Setup Flask routes."""
        @self.app.route('/')
        def index():
            return render_template_string(HTML_TEMPLATE)
        
        @self.app.route('/stream')
        def stream():
            return Response(
                self._generate_frames(),
                mimetype='multipart/x-mixed-replace; boundary=frame'
            )
    
    def _generate_frames(self):
        """Generator for MJPEG stream."""
        while True:
            with self.frame_lock:
                frame = self.current_frame
            
            if frame is not None:
                yield (b'--frame\r\n'
                       b'Content-Type: image/jpeg\r\n\r\n' + frame + b'\r\n')
            else:
                # Send a small delay if no frame available
                time.sleep(0.1)
                continue
            
            # Small delay to control frame rate
            time.sleep(0.033)  # ~30fps max
    
    def connect(self):
        """Establish serial connection to ESP32."""
        try:
            self.serial_conn = serial.Serial(
                port=self.port,
                baudrate=self.baud_rate,
                timeout=1
            )
            print(f"Connected to {self.port} at {self.baud_rate} baud")
            return True
        except serial.SerialException as e:
            print(f"ERROR: Could not connect to {self.port}: {e}")
            return False
    
    def disconnect(self):
        """Close serial connection."""
        if self.serial_conn and self.serial_conn.is_open:
            self.serial_conn.close()
            print("Disconnected from serial port")
    
    def save_image(self, image_data, expected_size):
        """Save captured image to file."""
        timestamp = datetime.now().strftime('%Y%m%d_%H%M%S_%f')
        filename = f"capture_{timestamp}.jpg"
        filepath = self.output_dir / filename
        
        try:
            with open(filepath, 'wb') as f:
                f.write(image_data)
            
            actual_size = len(image_data)
            self.capture_count += 1
            
            print(f"\n{'='*50}")
            print(f"  CAPTURED: {filename}")
            print(f"  Size: {actual_size} bytes (expected: {expected_size})")
            print(f"  Total captures: {self.capture_count}")
            print(f"{'='*50}\n")
            
            if actual_size != expected_size:
                print(f"  WARNING: Size mismatch!")
            
            return True
        except IOError as e:
            print(f"  ERROR: Failed to save image: {e}")
            return False
    
    def _receive_data(self, end_marker):
        """Receive base64 data until end marker."""
        base64_data = []
        self.serial_conn.timeout = 5  # 5 second timeout per line
        lines_received = 0
        lines_skipped = 0
        empty_count = 0
        max_empty = 10  # Give up after 10 empty reads (timeouts)
        
        while True:
            try:
                line = self.serial_conn.readline().decode('utf-8', errors='ignore').strip()
            except Exception as e:
                print(f"[Error] Serial read error: {e}")
                break
            
            if not line:
                # Empty line due to timeout
                empty_count += 1
                if empty_count >= max_empty:
                    print(f"[Warning] Timeout waiting for data (received {lines_received} lines so far)")
                    break
                continue
            
            empty_count = 0  # Reset on valid data
            
            if line == end_marker:
                break
            elif re.match(r'^[A-Za-z0-9+/=]+$', line):
                base64_data.append(line)
                lines_received += 1
            else:
                # Non-base64 line (probably debug output) - skip it
                lines_skipped += 1
                if lines_skipped <= 3:  # Only print first few skipped lines
                    print(f"[Debug] Skipped: {line[:60]}...")
        
        self.serial_conn.timeout = 1  # Reset timeout
        
        if lines_received == 0:
            print(f"[Warning] No base64 lines received (skipped {lines_skipped} non-base64 lines)")
        
        return ''.join(base64_data)
    
    def _serial_reader(self):
        """Thread function to read serial data."""
        print("\nSerial reader started. Waiting for data from ESP32...")
        
        while self.running:
            try:
                line = self.serial_conn.readline().decode('utf-8', errors='ignore').strip()
                
                if not line:
                    continue
                
                # Check for frame start (streaming preview)
                frame_match = re.match(r'<FRAME:(\d+)>', line)
                if frame_match:
                    expected_size = int(frame_match.group(1))
                    base64_str = self._receive_data('<FRAME_END>')
                    
                    if base64_str:
                        try:
                            image_data = base64.b64decode(base64_str)
                            with self.frame_lock:
                                self.current_frame = image_data
                        except Exception as e:
                            print(f"Frame decode error: {e}")
                    continue
                
                # Check for capture start (final image to save)
                capture_match = re.match(r'<CAPTURE:(\d+)>', line)
                if capture_match:
                    expected_size = int(capture_match.group(1))
                    print(f"\n[Capture] Receiving {expected_size} bytes...")
                    base64_str = self._receive_data('<CAPTURE_END>')
                    
                    if base64_str:
                        try:
                            image_data = base64.b64decode(base64_str)
                            print(f"[Capture] Decoded {len(image_data)} bytes successfully")
                            # Update the current frame as well
                            with self.frame_lock:
                                self.current_frame = image_data
                            # Save to disk
                            self.save_image(image_data, expected_size)
                        except Exception as e:
                            print(f"[Capture] Decode error: {e}")
                    else:
                        print(f"[Capture] ERROR: No base64 data received! Check serial connection.")
                    continue
                
                # Print debug messages from ESP32 (ignore protocol markers)
                if not line.startswith('<'):
                    print(f"[ESP32] {line}")
                    
            except Exception as e:
                if self.running:
                    print(f"Serial read error: {e}")
                    time.sleep(0.1)
    
    def run(self):
        """Main receiver loop with web server."""
        if not self.connect():
            return
        
        self.running = True
        
        # Start serial reader thread
        serial_thread = threading.Thread(target=self._serial_reader, daemon=True)
        serial_thread.start()
        
        print("\n" + "=" * 50)
        print("  USB Stream Receiver - Ready")
        print("=" * 50)
        print(f"Output directory: {self.output_dir.absolute()}")
        print(f"\n  Open in browser: http://localhost:{self.web_port}")
        print("\n  Hold button to stream, release to capture")
        print("  Press Ctrl+C to stop\n")
        
        try:
            # Run Flask server (blocks until Ctrl+C)
            # Use 127.0.0.1 on Windows to avoid "socket forbidden" errors with 0.0.0.0
            import sys
            host = '127.0.0.1' if sys.platform == 'win32' else '0.0.0.0'
            self.app.run(
                host=host,
                port=self.web_port,
                threaded=True,
                use_reloader=False
            )
        except OSError as e:
            if '10013' in str(e) or 'forbidden' in str(e).lower() or 'access' in str(e).lower():
                print(f"\nERROR: Cannot bind to port {self.web_port}. This can happen on Windows when")
                print("  the port is reserved, in use, or blocked. Try a different port:")
                print(f"  python usb_receiver.py --port {self.port} --web-port 5000")
                print("  Then open http://localhost:5000 in your browser.")
            else:
                raise
        except KeyboardInterrupt:
            print("\n\nStopping receiver...")
        finally:
            self.running = False
            self.disconnect()
            print(f"\nSession complete. {self.capture_count} images captured.")


def list_ports():
    """List available serial ports."""
    ports = serial.tools.list_ports.comports()
    if not ports:
        print("No serial ports found.")
        return
    
    print("\nAvailable serial ports:")
    print("-" * 50)
    for port in ports:
        print(f"  {port.device}")
        print(f"    Description: {port.description}")
        if port.manufacturer:
            print(f"    Manufacturer: {port.manufacturer}")
        print()


def main():
    parser = argparse.ArgumentParser(
        description="Receive and stream images from ESP32-C6 over USB serial",
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog="""
Examples:
  python usb_receiver.py --port COM3           # Windows
  python usb_receiver.py --port /dev/ttyUSB0   # Linux
  python usb_receiver.py --port /dev/ttyACM0   # Linux (ACM device)
  python usb_receiver.py --list                # List available ports

Then open http://localhost:8080 in your browser to view the stream.
        """
    )
    
    parser.add_argument(
        '--port', '-p',
        help='Serial port (e.g., COM3, /dev/ttyUSB0)'
    )
    parser.add_argument(
        '--baud', '-b',
        type=int,
        default=115200,
        help='Baud rate (default: 115200)'
    )
    parser.add_argument(
        '--output', '-o',
        default=None,
        help='Output directory for captured images (default: tools/captures/)'
    )
    parser.add_argument(
        '--web-port', '-w',
        type=int,
        default=8080,
        help='Web server port for live stream (default: 8080)'
    )
    parser.add_argument(
        '--list', '-l',
        action='store_true',
        help='List available serial ports'
    )
    
    args = parser.parse_args()
    
    if args.list:
        list_ports()
        return
    
    if not args.port:
        print("ERROR: Please specify a serial port with --port")
        print("Use --list to see available ports")
        sys.exit(1)
    
    receiver = USBStreamReceiver(
        port=args.port,
        baud_rate=args.baud,
        output_dir=args.output,
        web_port=args.web_port
    )
    receiver.run()


if __name__ == '__main__':
    main()
