# 🔧 ESP32 Programming Guide

This guide walks you through uploading the firmware to the ESP32-C6.

---

## 📋 Prerequisites

Before starting, ensure you have:
- ✅ Development environment set up (see [previous guide](development-environment.md))
- ✅ ESP32-C6 connected via USB
- ✅ Hardware wired correctly (see [Wiring Tutorial](../03-hardware-guide/wiring-tutorial.md))

---

## 🔌 Step 1: Connect ESP32-C6

1. Connect ESP32-C6 to your computer using a USB-C cable
2. Wait a few seconds for the driver to initialize

### Verify Connection

**Windows:**
1. Open Device Manager
2. Look under "Ports (COM & LPT)"
3. You should see "USB Serial Device (COM#)"
4. Note the COM number (e.g., COM3)

**Mac/Linux:**
```bash
ls /dev/tty*
# Look for /dev/ttyUSB0 or /dev/ttyACM0 or similar
```

---

## 📂 Step 2: Open Project in VS Code

1. Open VS Code / Cursor
2. File → Open Folder → Select `oral-vision-instrument`
3. Wait for PlatformIO to initialize

The project structure should look like:

```
oral-vision-instrument/
├── platformio.ini      ← PlatformIO will recognize this
├── src/
│   ├── main.cpp
│   ├── config.h
│   └── memorysaver.h
└── server/
    └── ...
```

---

## ⚙️ Step 3: Configure Settings (Optional)

Before uploading, you may want to check `src/config.h`:

```cpp
// WiFi - Match your Raspberry Pi access point
#define WIFI_SSID "OralVisionAP"
#define WIFI_PASSWORD "oralvision2026"

// Server - Default is correct if using setup_ap.sh
#define SERVER_IP "192.168.4.1"
#define SERVER_PORT 5000

// Camera resolution
#define CAMERA_RESOLUTION OV5642_640x480
```

**Default settings work if you haven't changed the Raspberry Pi configuration.**

---

## 🔨 Step 4: Build the Firmware

Building compiles your code into machine code the ESP32 can run.

### Method 1: Click Build Button

Look at the bottom status bar:
```
✓ (Checkmark icon) = Build
```
Click it.

### Method 2: Keyboard Shortcut

Press `Ctrl+Alt+B` (Windows/Linux) or `Cmd+Alt+B` (Mac)

### Method 3: Command Palette

1. Press `Ctrl+Shift+P`
2. Type "PlatformIO: Build"
3. Press Enter

### What You'll See

```
Processing seeed_xiao_esp32c6 (platform: espressif32; board: seeed_xiao_esp32c6)
--------------------------------------------------------------------------------
Verbose mode can be enabled via `-v, --verbose` option
CONFIGURATION: https://docs.platformio.org/...
...
Compiling .pio/build/seeed_xiao_esp32c6/src/main.cpp.o
...
Linking .pio/build/seeed_xiao_esp32c6/firmware.elf
Building .pio/build/seeed_xiao_esp32c6/firmware.bin
============== [SUCCESS] Took 45.23 seconds ==============
```

**If you see `[SUCCESS]`, the build worked!**

---

## 📤 Step 5: Upload the Firmware

Uploading sends the compiled code to the ESP32.

### Method 1: Click Upload Button

Look at the bottom status bar:
```
→ (Arrow icon) = Upload
```
Click it.

### Method 2: Keyboard Shortcut

Press `Ctrl+Alt+U`

### Method 3: Command Palette

1. Press `Ctrl+Shift+P`
2. Type "PlatformIO: Upload"
3. Press Enter

### What You'll See

```
Processing seeed_xiao_esp32c6 (platform: espressif32; board: seeed_xiao_esp32c6)
--------------------------------------------------------------------------------
...
Auto-detected: COM3
...
Writing at 0x00010000... (3 %)
Writing at 0x00014000... (6 %)
...
Writing at 0x0005c000... (100 %)
Wrote 372480 bytes (201234 compressed) at 0x00010000 in 8.3 seconds
Hash of data verified.
...
============== [SUCCESS] Took 15.67 seconds ==============
```

**If you see `[SUCCESS]`, the upload worked!**

---

## 📺 Step 6: Open Serial Monitor

The Serial Monitor shows debug output from the ESP32.

### Method 1: Click Serial Monitor Button

Look at the bottom status bar:
```
🔌 (Plug icon) = Serial Monitor
```
Click it.

### Method 2: Keyboard Shortcut

Press `Ctrl+Alt+S`

### Set Baud Rate

If prompted, select **115200** baud rate.

### What You Should See

```
=================================
Oral Cancer Detection Camera
=================================

Image buffer allocated successfully
Initializing button...
Button configured on GPIO0
Connecting to WiFi...
SSID: OralVisionAP
.....
WiFi connected!
IP Address: 192.168.4.10
Signal Strength: -45 dBm

Initializing camera...
I2C initialized
SPI initialized
SPI interface OK
OV5642 detected (VID: 0x56, PID: 0x42)
Camera resolution set
Camera initialized successfully!

--- System Ready ---
Hold button to capture and send images
```

**Congratulations! The firmware is running!** 🎉

---

## 🔄 Step 7: Test the System

### Test Button

1. Press and hold the button
2. Watch Serial Monitor

You should see:
```
[Capture #1]
FIFO length: 45678 bytes
Image captured: 45678 bytes
```

If WiFi is connected and server is running:
```
Sending to: http://192.168.4.1:5000/upload
HTTP Response: 200
Server response: {"success": true, "filename": "capture_..."}
Image sent successfully!
```

---

## ❌ Common Upload Errors

### "No device found on COM#"

**Cause:** ESP32 not detected.

**Solutions:**
1. Check USB cable (must be data cable, not charge-only)
2. Try different USB port
3. Install USB drivers
4. Press and hold BOOT button while connecting

### "Failed to connect to ESP32"

**Cause:** ESP32 not in upload mode.

**Solution (Manual Boot Mode):**
1. Hold the BOOT button on ESP32
2. Press and release RESET button (while holding BOOT)
3. Release BOOT button
4. Try upload again

### "Permission denied" (Linux/Mac)

**Cause:** No permission to access USB port.

**Solution:**
```bash
sudo chmod 666 /dev/ttyUSB0
# or
sudo usermod -a -G dialout $USER
# then log out and back in
```

### Build error: "ArduCAM.h: No such file"

**Cause:** Library not installed.

**Solution:**
PlatformIO should auto-install, but if not:
1. Check `platformio.ini` has `lib_deps = ArduCAM/ArduCAM@^1.0.0`
2. Click PlatformIO Home → Libraries → Search ArduCAM → Add to Project

---

## 🔧 Useful Commands

### Clean Build

If things are weird, try a clean build:

1. Click PlatformIO icon (sidebar)
2. Click "PROJECT TASKS"
3. Click "seeed_xiao_esp32c6"
4. Click "General" → "Clean"
5. Then Build again

### Monitor While Uploading

To see upload process and immediately open monitor:

```
Upload and Monitor button (in PlatformIO sidebar)
```

Or Command Palette → "PlatformIO: Upload and Monitor"

---

## 📋 Quick Reference

| Action | Button | Keyboard | Command Palette |
|--------|--------|----------|-----------------|
| Build | ✓ | `Ctrl+Alt+B` | PlatformIO: Build |
| Upload | → | `Ctrl+Alt+U` | PlatformIO: Upload |
| Monitor | 🔌 | `Ctrl+Alt+S` | PlatformIO: Monitor |
| Clean | - | - | PlatformIO: Clean |

---

## 📚 Next Steps

After successful upload:
→ **[Raspberry Pi Setup](raspberry-pi-setup.md)** — Set up the server
→ **[Quick Start](../07-using-the-system/quick-start.md)** — Test the complete system

