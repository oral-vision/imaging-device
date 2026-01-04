# Oral Cancer Detection Camera System

A medical imaging system using XIAO ESP32-C6 with ArduCAM OV5642 for capturing oral images and sending them to a Raspberry Pi 5 for cancer detection ML processing.

## Hardware Requirements

- **Seeed XIAO ESP32-C6** - WiFi-enabled microcontroller
- **ArduCAM OV5642** - 5MP camera module (SPI interface)
- **Momentary Push Button** - For triggering image capture
- **Raspberry Pi 5** - For receiving images and running ML model

## Wiring Diagram

### XIAO ESP32-C6 Pinout Reference

```
D0=GPIO0   D1=GPIO1   D2=GPIO2   D3=GPIO21  D4=GPIO22  D5=GPIO23
D6=GPIO16  D7=GPIO17  D8=GPIO19  D9=GPIO20  D10=GPIO18
```

### Camera (OV5642) to ESP32-C6

| OV5642 Pin | ESP32-C6 Pin | Description |
|------------|--------------|-------------|
| CS         | GPIO21 (D3)  | SPI Chip Select |
| MOSI       | GPIO18 (D10) | SPI MOSI |
| MISO       | GPIO20 (D9)  | SPI MISO |
| SCK        | GPIO19 (D8)  | SPI Clock |
| SDA        | GPIO22 (D4)  | I2C Data |
| SCL        | GPIO23 (D5)  | I2C Clock |
| VCC        | 3V3          | 3.3V Power |
| GND        | GND          | Ground |

### Push Button

| Button Pin | ESP32-C6 Pin |
|------------|--------------|
| One leg    | GPIO0 (D0)   |
| Other leg  | GND          |

> Note: The button uses the internal pull-up resistor. No external resistor needed.

## Project Structure

```
oral-vision-instrument/
├── platformio.ini          # PlatformIO configuration
├── src/
│   ├── main.cpp            # Main ESP32-C6 firmware
│   ├── config.h            # Configuration (WiFi, server, pins)
│   └── memorysaver.h       # ArduCAM configuration
├── server/                 # Raspberry Pi 5 files
│   ├── app.py              # Flask server for RPi5
│   ├── requirements.txt    # Python dependencies
│   ├── setup_ap.sh         # WiFi Access Point setup script
│   ├── stop_ap.sh          # Stop Access Point script
│   └── captures/           # Directory for saved images
└── tools/                  # Local development tools
    ├── usb_receiver.py     # USB debug mode image receiver
    ├── requirements.txt    # Python dependencies (pyserial)
    └── captures/           # USB debug mode saved images
```

## Setup Instructions

### 1. ESP32-C6 Firmware Setup

1. Install [PlatformIO](https://platformio.org/install) in VS Code or Cursor

2. Open this project folder in your IDE

3. **No configuration needed!** The `src/config.h` is pre-configured to connect to the RPi5 access point:
   - SSID: `OralVisionAP`
   - Password: `oralvision2026`
   - Server IP: `192.168.4.1`
   
   (Only edit `config.h` if you changed the AP settings in `setup_ap.sh`)

4. Build and upload:
   ```bash
   # Using PlatformIO CLI
   pio run --target upload
   
   # Or use the PlatformIO IDE upload button
   ```

5. Open Serial Monitor (115200 baud) to see debug output

### 2. Raspberry Pi 5 Server Setup

1. Copy the `server/` folder to your Raspberry Pi 5

2. Install dependencies:
   ```bash
   cd server
   pip install -r requirements.txt
   ```

3. **Set up the WiFi Access Point** (one-time setup):
   ```bash
   sudo bash setup_ap.sh
   ```
   
   This creates a WiFi network:
   - **SSID:** `OralVisionAP`
   - **Password:** `oralvision2026`
   - **RPi5 IP:** `192.168.4.1`

4. Start the server:
   ```bash
   python app.py
   ```

5. The server will start on `http://192.168.4.1:5000`

### 3. Network Architecture

The Raspberry Pi 5 acts as both the WiFi access point AND the image server.
No external router or internet connection required.

```
┌──────────────────────────────────────────────────────┐
│                   Raspberry Pi 5                     │
│  ┌─────────────────┐    ┌─────────────────────────┐  │
│  │  WiFi AP        │    │  Flask Server           │  │
│  │  OralVisionAP   │    │  192.168.4.1:5000       │  │
│  │  192.168.4.1    │    │  /upload endpoint       │  │
│  └────────┬────────┘    └───────────┬─────────────┘  │
│           │                         │                │
└───────────┼─────────────────────────┼────────────────┘
            │ WiFi                    │ HTTP POST
            │                         │
┌───────────┴─────────────────────────┴────────────────┐
│                   ESP32-C6 + Camera                  │
│         Connects to OralVisionAP, sends images       │
└──────────────────────────────────────────────────────┘
```

## Usage (WiFi Mode)

1. Power on the ESP32-C6 (it will connect to WiFi automatically)
2. Start the Flask server on your Raspberry Pi 5
3. **Hold the button** to capture and send images
4. Images are saved to `server/captures/` with timestamps
5. Release the button to stop capturing

## USB Debug Mode

For local testing without the RPi5 setup, you can send images directly over USB to your computer.

### Setup

1. **Enable USB debug mode** in `src/config.h`:
   ```cpp
   #define USB_DEBUG_MODE true
   ```

2. **Upload firmware** to ESP32-C6:
   ```bash
   pio run --target upload
   ```

3. **Install Python dependencies** on your computer:
   ```bash
   cd tools
   pip install -r requirements.txt
   ```

4. **Find your COM port**:
   ```bash
   python usb_receiver.py --list
   ```

5. **Run the receiver**:
   ```bash
   # Windows
   python usb_receiver.py --port COM3
   
   # Linux
   python usb_receiver.py --port /dev/ttyUSB0
   
   # macOS
   python usb_receiver.py --port /dev/cu.usbmodem*
   ```

6. **Hold the button** on the ESP32-C6 to capture images
   - Images are saved to `tools/captures/` with timestamps

### Switching Back to WiFi Mode

1. Set `#define USB_DEBUG_MODE false` in `src/config.h`
2. Re-upload the firmware: `pio run --target upload`

## Configuration Options

Edit `src/config.h` to customize:

| Setting | Default | Description |
|---------|---------|-------------|
| `USB_DEBUG_MODE` | `false` | Set `true` for USB mode, `false` for WiFi |
| `WIFI_SSID` | `OralVisionAP` | RPi5 Access Point name |
| `WIFI_PASSWORD` | `oralvision2026` | RPi5 Access Point password |
| `SERVER_IP` | `192.168.4.1` | RPi5 Access Point IP (fixed) |
| `SERVER_PORT` | `5000` | Flask server port |
| `CAMERA_RESOLUTION` | `OV5642_640x480` | Image resolution |
| `CAPTURE_INTERVAL_MS` | `500` | Time between captures (ms) |
| `BUTTON_PIN` | `GPIO0` | Button input pin (D0) |

### Available Resolutions

- `OV5642_320x240` - QVGA (fast, small files)
- `OV5642_640x480` - VGA (recommended)
- `OV5642_1280x960` - XGA (higher quality)
- `OV5642_1600x1200` - UXGA
- `OV5642_2048x1536` - QXGA
- `OV5642_2592x1944` - Full 5MP

## Managing the Access Point

### Start/Stop the Access Point

```bash
# Start (or restart) the access point
sudo nmcli connection up OralVisionAP

# Stop the access point
sudo nmcli connection down OralVisionAP
# Or use the helper script:
bash stop_ap.sh
```

### Check Connected Devices

```bash
# List all connected devices
arp -a

# Show WiFi interface status
nmcli device show wlan0
```

### Remove Access Point Configuration

```bash
sudo nmcli connection delete OralVisionAP
```

### Custom Access Point Settings

Edit `setup_ap.sh` to change the default settings before running:

```bash
AP_SSID="OralVisionAP"        # WiFi network name
AP_PASSWORD="oralvision2026"  # WiFi password (min 8 characters)
AP_IP="192.168.4.1"           # RPi5 IP address
```

If you change these, also update `src/config.h` to match.

## Server API Endpoints

| Endpoint | Method | Description |
|----------|--------|-------------|
| `/` | GET | Health check |
| `/upload` | POST | Upload image (multipart/form-data) |
| `/captures` | GET | List captured images |
| `/clear` | POST | Delete all captured images |

## Integrating Your ML Model

In `server/app.py`, find the `/upload` endpoint and add your model integration:

```python
# After saving the file
from your_ml_module import OralCancerDetector

detector = OralCancerDetector()
result = detector.predict(filepath)

return jsonify({
    'success': True,
    'filename': filename,
    'prediction': result
})
```

## Troubleshooting

### Camera not detected
- Check SPI wiring (CS, MOSI, MISO, SCK)
- Verify I2C connections (SDA, SCL)
- Ensure 3.3V power supply is stable

### WiFi connection fails
- Verify SSID and password in config.h match the access point settings
- Make sure the RPi5 access point is running: `nmcli connection show --active`
- Check the ESP32-C6 is within range of the RPi5 (a few meters for reliable connection)
- Restart the access point: `sudo nmcli connection up OralVisionAP`

### Access Point not starting
- Ensure you're running with sudo: `sudo bash setup_ap.sh`
- Check if WiFi hardware is enabled: `rfkill list`
- If blocked, unblock with: `sudo rfkill unblock wifi`
- Make sure no other connection is using wlan0: `nmcli device status`

### Images not sending
- Verify SERVER_IP matches your RPi5's IP
- Ensure Flask server is running
- Check that both devices are on the same network
- Look at Serial Monitor for error messages

### Button not responding
- Check wiring (GPIO2 to button, button to GND)
- Try a different GPIO pin and update config.h

## License

This project is for medical research purposes.

