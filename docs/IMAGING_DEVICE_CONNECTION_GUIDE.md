# Imaging Device Connection Guide

Step-by-step instructions for running the Oral Vision imaging device: **USB connection**, **switching to WiFi**, and **sending images wirelessly** to your computer.

---

## Part 1: Running the Device via USB (Direct Connection)

Use this when the ESP32-C6 is connected to your computer with a USB cable. Images are sent over the serial connection and viewed in your browser.

### Prerequisites

- ESP32-C6 connected to the computer via USB
- [PlatformIO](https://platformio.org/install) installed (e.g. in VS Code/Cursor)
- Python 3 with `pip` (for the USB receiver on your PC)

### Step 1: Set firmware to USB mode

1. Open **`src/config.h`** in the project.
2. Ensure USB debug mode is **on**:
   ```c
   #define USB_DEBUG_MODE true
   ```
3. Save the file.

### Step 2: Build and upload firmware

1. Connect the ESP32-C6 to the computer with a USB cable.
2. In the project folder, run:
   ```bash
   pio run --target upload
   ```
3. Wait until the upload finishes. You can use the PlatformIO “Upload” button in the IDE instead if you prefer.

### Step 3: Install the USB receiver on your computer

1. Open a terminal/command prompt and go to the project’s **`tools`** folder:
   ```bash
   cd tools
   ```
2. Install the Python dependencies:
   ```bash
   pip install -r requirements.txt
   ```
   (This installs `pyserial` and `flask`.)

### Step 4: Find the serial port

**Windows (PowerShell or Command Prompt):**

```bash
python usb_receiver.py --list
```

Look for a port like **`COM3`**, **`COM4`**, etc. (often described as “USB Serial” or “CP210x”).

**Alternatively (Windows):** Device Manager → Ports (COM & LPT) → note the COM port for the ESP32 (e.g. “USB-SERIAL CH340 (COM3)”).

### Step 5: Run the USB receiver

Use the port you found (replace `COM3` with your actual port):

```bash
python usb_receiver.py --port COM3
```

You should see something like:

- `Serial reader started. Waiting for data from ESP32...`
- `USB Stream Receiver - Ready`
- `Then open http://localhost:8080 in your browser`

### Step 6: View the stream and capture images

1. In your browser, open: **http://localhost:8080**
2. **Hold the button** on the ESP32-C6:
   - Live preview frames appear in the browser while you hold it.
   - When you **release** the button, the final image is **captured** and saved.
3. Saved images go to **`tools/captures/`** (with timestamps in the filename).

### Quick reference (USB mode)

| Step | Action |
|------|--------|
| 1 | `USB_DEBUG_MODE true` in `src/config.h` |
| 2 | `pio run --target upload` |
| 3 | `cd tools` → `pip install -r requirements.txt` |
| 4 | `python usb_receiver.py --list` → note COM port |
| 5 | `python usb_receiver.py --port COM3` (use your port) |
| 6 | Open **http://localhost:8080** and hold the button to stream, release to capture |

---

## Part 2: Switching the Connection Type to WiFi

To send images over WiFi instead of USB, you switch the firmware from USB debug mode to WiFi mode and re-upload.

### Step 1: Turn off USB debug mode

1. Open **`src/config.h`**.
2. Set:
   ```c
   #define USB_DEBUG_MODE false
   ```
3. Save the file.

### Step 2: (Optional) Set WiFi and server for your setup

In the same **`src/config.h`** file you can adjust:

- **`WIFI_SSID`** – Name of the WiFi network the ESP32 will join (e.g. your RPi5 access point or your home network).
- **`WIFI_PASSWORD`** – Password for that network.
- **`SERVER_IP`** – IP address of the computer that will receive images (RPi5 or your PC; see Part 3).
- **`SERVER_PORT`** – Usually `5000` if you use the provided Flask server.

Default values (for the Raspberry Pi 5 access point):

```c
#define WIFI_SSID "OralVisionAP"
#define WIFI_PASSWORD "oralvision2026"
#define SERVER_IP "192.168.4.1"  // RPi5 AP IP
#define SERVER_PORT 5000
```

If you will receive on your **Windows PC** over WiFi, set **`SERVER_IP`** to your PC’s IP on that network (e.g. `192.168.4.100`). You’ll run the image server on the PC (Part 3).

### Step 3: Rebuild and upload firmware

1. ESP32 can stay connected via USB for this step.
2. Run:
   ```bash
   pio run --target upload
   ```
3. After upload, the device will use **WiFi** to send images (no USB receiver needed for that path).

### Step 4: Power and usage

- You can **unplug USB** and power the ESP32 from battery or another 5 V source if your hardware supports it.
- On boot, the ESP32 will connect to the WiFi network defined in `config.h` and send images to `SERVER_IP:SERVER_PORT`.

**Summary: switching to WiFi**

| Step | Action |
|------|--------|
| 1 | In `src/config.h`: `#define USB_DEBUG_MODE false` |
| 2 | Set `WIFI_SSID`, `WIFI_PASSWORD`, `SERVER_IP`, `SERVER_PORT` if needed |
| 3 | `pio run --target upload` |
| 4 | Ensure the receiver (RPi5 or PC) is on and running the server (Part 3) |

---

## Part 3: Sending Wirelessly from the ESP32 to Your Computer

In WiFi mode, the ESP32 sends images over the network via HTTP. Your “computer” can be either a **Raspberry Pi 5** or your **Windows PC**. In both cases, you run a small server that receives the images.

### Option A: Raspberry Pi 5 as the receiver (recommended in docs)

The project is set up so the RPi5 is both the WiFi access point and the image server.

1. **On the Raspberry Pi 5**
   - Copy the **`server/`** folder from the project to the RPi5.
   - Install dependencies and start the Access Point (one-time setup):
     ```bash
     cd server
     pip install -r requirements.txt
     sudo bash setup_ap.sh
     ```
   - Start the image server:
     ```bash
     python app.py
     ```
   - The server listens on **http://192.168.4.1:5000** (RPi5 is `192.168.4.1` on its AP).

2. **ESP32 configuration** (in `src/config.h` with `USB_DEBUG_MODE false`):
   - `WIFI_SSID "OralVisionAP"`
   - `WIFI_PASSWORD "oralvision2026"`
   - `SERVER_IP "192.168.4.1"`
   - `SERVER_PORT 5000`

3. **Usage**
   - Power the ESP32 (or connect to the same AP). It will join **OralVisionAP** and send images to the RPi5.
   - **Hold the button** to capture and send; images are saved in **`server/captures/`** on the RPi5.

---

### Option B: Your Windows PC as the receiver over WiFi

To receive images **wirelessly on your Windows PC**, the ESP32 and PC must be on the **same WiFi network**, and the PC must run the same upload server and use a fixed (or known) IP address.

#### Step 1: Put the PC and ESP32 on the same WiFi

- Connect your **PC** to your WiFi (e.g. home router or a hotspot).
- In **`src/config.h`** (with `USB_DEBUG_MODE false`), set:
  - **`WIFI_SSID`** = your WiFi name
  - **`WIFI_PASSWORD`** = your WiFi password

#### Step 2: Find your PC’s IP address

**Windows (PowerShell or Command Prompt):**

```bash
ipconfig
```

Under the adapter used for WiFi (e.g. “Wireless LAN adapter Wi-Fi”), note **IPv4 Address** (e.g. `192.168.1.100`).

#### Step 3: Configure the ESP32 to send to the PC

In **`src/config.h`**:

```c
#define SERVER_IP "192.168.1.100"   // Your PC’s IP (use the one from ipconfig)
#define SERVER_PORT 5000
```

Then run:

```bash
pio run --target upload
```

#### Step 4: Run the image server on your PC

1. On your **Windows PC**, open a terminal in the project folder and go to **`server`**:
   ```bash
   cd server
   ```
2. Install dependencies (one time):
   ```bash
   pip install -r requirements.txt
   ```
3. Start the server so it listens on all interfaces (so the ESP32 can reach it):
   ```bash
   python app.py
   ```
   (If `app.py` is written to bind to `0.0.0.0`, it will accept connections from the ESP32. If it only binds to `127.0.0.1`, you’d need to change it to `0.0.0.0`.)

4. **Allow the server through Windows Firewall** if prompted (Python or the port 5000).

#### Step 5: Use the device

1. Power the ESP32 (or reset it). It will connect to your WiFi and send to your PC’s IP.
2. **Hold the button** to capture and send images.
3. Images are saved in **`server/captures/`** on your PC.

**Summary: wireless to your computer**

| Receiver | WiFi network | SERVER_IP in config.h | Run server |
|----------|--------------|------------------------|------------|
| **RPi5** | RPi5 AP (OralVisionAP) | `192.168.4.1` | On RPi5: `python server/app.py` |
| **Windows PC** | Same WiFi as PC | PC’s IP (e.g. `192.168.1.100`) | On PC: `cd server` → `python app.py` |

---

## Troubleshooting

### USB mode

- **“Port not found” or “Access denied”**  
  - Close Serial Monitor or any other app using the COM port.  
  - Try unplugging and reconnecting the ESP32; run `python usb_receiver.py --list` again.

- **No image in browser**  
  - Confirm `USB_DEBUG_MODE true` and that you re-uploaded after changing config.  
  - Hold the button for a second or two so at least one frame is sent.

### WiFi mode

- **ESP32 doesn’t connect to WiFi**  
  - Check `WIFI_SSID` and `WIFI_PASSWORD` in `src/config.h`.  
  - Open Serial Monitor (115200 baud) while connected via USB to see connection status and errors.

- **Images not reaching the computer**  
  - Confirm the receiver (RPi5 or PC) is on the same network and the server is running.  
  - Confirm `SERVER_IP` and `SERVER_PORT` match the receiver.  
  - On PC, ensure firewall allows incoming connections on port 5000.

### Battery power

- **Voltage regulator (boost board) LED turns green for a few seconds, then turns off**  
  This usually means the 5 V boost converter is starting, then shutting down when the ESP32 and camera draw current. Common causes:

  1. **Input voltage sag (most likely)**  
     - 2× AA NiMH = 2.4 V nominal; under load (WiFi + camera startup) the voltage can drop below the boost board’s minimum input (~1.8–2.2 V).  
     - **Fix:** Use **fully charged** NiMH cells. If possible, use high-capacity (2000 mAh+) or low-self-discharge (LSD) AAs.  
     - Check battery voltage with a multimeter **under load** (device on); if it drops below about 2.0 V, the board will cut out.

  2. **Weak or old batteries**  
     - Partially charged or aged cells sag more under load.  
     - **Fix:** Charge batteries fully, or try a fresh set. Replace if they’re old or no longer hold charge.

  3. **Overcurrent / protection**  
     - The boost board may have overcurrent or undervoltage protection; a short current spike at boot can trigger it.  
     - **Fix:** Confirm the boost board is rated for at least **500 mA** output (ESP32 + camera can briefly draw 200–300 mA). If your board supports it, 3× AA (3.6 V nominal) can reduce sag; check the board’s max input voltage first.

  **Quick check:** Run the device from **USB** (same firmware). If it works on USB but not on battery, the issue is almost certainly battery voltage or boost board input limits. For more hardware checks, see [Troubleshooting Hardware](03-hardware-guide/troubleshooting-hardware.md).

---

## At a glance

| Goal | Config | Then |
|------|--------|------|
| **Use over USB cable** | `USB_DEBUG_MODE true` | Upload firmware → run `tools/usb_receiver.py --port COMx` → open http://localhost:8080 |
| **Switch to WiFi** | `USB_DEBUG_MODE false`, set WiFi + `SERVER_IP` | Upload firmware → run server on RPi5 or PC |
| **Send wirelessly to RPi5** | RPi5 AP + `SERVER_IP "192.168.4.1"` | Run `server/app.py` on RPi5, use OralVisionAP |
| **Send wirelessly to Windows PC** | Same WiFi + `SERVER_IP` = PC’s IP | Run `server/app.py` on PC, allow firewall |
