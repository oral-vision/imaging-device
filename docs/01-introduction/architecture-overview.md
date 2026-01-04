# 🏗️ Architecture Overview

This document explains how all the pieces of the Oral Cancer Detection Camera System fit together. By the end, you'll have a mental map of the entire system.

---

## 🎯 The Big Picture

At its core, this system does one thing: **takes pictures and sends them to a computer for analysis**.

```
┌─────────────────────────────────────────────────────────────────────────┐
│                         SYSTEM OVERVIEW                                  │
├─────────────────────────────────────────────────────────────────────────┤
│                                                                          │
│    ┌──────────┐        ┌─────────────┐        ┌──────────────────┐      │
│    │  BUTTON  │───────▶│  CAMERA     │───────▶│    SERVER        │      │
│    │  (User)  │        │  DEVICE     │  WiFi  │  (Raspberry Pi)  │      │
│    └──────────┘        │  (ESP32)    │        │                  │      │
│                        └─────────────┘        └──────────────────┘      │
│                                                         │               │
│    "Take a picture"    "Capture & Send"        "Save & Analyze"        │
│                                                         ▼               │
│                                               ┌──────────────────┐      │
│                                               │  Saved Images    │      │
│                                               │  + ML Results    │      │
│                                               └──────────────────┘      │
│                                                                          │
└─────────────────────────────────────────────────────────────────────────┘
```

---

## 🔧 Hardware Components

### Component 1: The Camera Device

This handheld unit contains three parts:

```
┌─────────────────────────────────────────────────────────────┐
│                    CAMERA DEVICE                             │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│   ┌─────────────────┐                                        │
│   │  Push Button    │  ◀── User presses to capture          │
│   └────────┬────────┘                                        │
│            │ GPIO signal                                     │
│            ▼                                                 │
│   ┌─────────────────┐                                        │
│   │   ESP32-C6      │  ◀── The "brain" - controls everything│
│   │   (XIAO board)  │                                        │
│   └────────┬────────┘                                        │
│            │ SPI + I2C                                       │
│            ▼                                                 │
│   ┌─────────────────┐                                        │
│   │  ArduCAM        │  ◀── Takes the actual photo           │
│   │  OV5642 Camera  │                                        │
│   └─────────────────┘                                        │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

**What each part does:**

| Component | Role | Analogy |
|-----------|------|---------|
| Push Button | Triggers image capture | The shutter button on a camera |
| ESP32-C6 | Controls camera, handles WiFi, sends images | The photographer's brain |
| ArduCAM OV5642 | Captures light and creates image data | The camera's eye |

---

### Component 2: The Server

The Raspberry Pi 5 does two jobs simultaneously:

```
┌─────────────────────────────────────────────────────────────┐
│                    RASPBERRY PI 5                           │
├─────────────────────────────────────────────────────────────┤
│                                                             │
│   ┌─────────────────────────────────────────────┐           │
│   │            JOB 1: WiFi Access Point         │           │
│   │                                             │           │
│   │   • Creates network "OralVisionAP"          │           │
│   │   • Assigns IP addresses to devices         │           │
│   │   • No internet/router needed!              │           │
│   └─────────────────────────────────────────────┘           │
│                                                             │
│   ┌─────────────────────────────────────────────┐           │
│   │            JOB 2: Flask Web Server          │           │
│   │                                             │           │
│   │   • Listens on port 5000                    │           │
│   │   • Receives uploaded images                │           │
│   │   • Saves to captures/ folder               │           │
│   │   • (Optional) Runs ML analysis             │           │
│   └─────────────────────────────────────────────┘           │
│                                                             │
│   ┌─────────────────────────────────────────────┐           │
│   │              Storage                        │           │
│   │                                             │           │
│   │   captures/                                 │           │
│   │   ├── capture_20260103_140522_001.jpg       │           │
│   │   ├── capture_20260103_140523_002.jpg       │           │
│   │   └── ...                                   │           │
│   └─────────────────────────────────────────────┘           │
│                                                             │
└─────────────────────────────────────────────────────────────┘
```

---

## 🌐 Network Architecture

One of the clever aspects of this system is that **no external network is required**. The Raspberry Pi creates its own WiFi network:

```
┌─────────────────────────────────────────────────────────────────────┐
│                      NETWORK TOPOLOGY                                │
├─────────────────────────────────────────────────────────────────────┤
│                                                                      │
│                     ┌─────────────────────────┐                      │
│                     │    RASPBERRY PI 5       │                      │
│                     │                         │                      │
│                     │  WiFi Access Point      │                      │
│                     │  ┌─────────────────┐    │                      │
│                     │  │ OralVisionAP    │    │                      │
│                     │  │ 192.168.4.1     │    │                      │
│                     │  └─────────────────┘    │                      │
│                     │                         │                      │
│                     │  Flask Server           │                      │
│                     │  http://192.168.4.1:5000│                      │
│                     └───────────┬─────────────┘                      │
│                                 │                                    │
│                          WiFi Connection                             │
│                      (Password: oralvision2026)                      │
│                                 │                                    │
│                     ┌───────────┴─────────────┐                      │
│                     │      ESP32-C6           │                      │
│                     │                         │                      │
│                     │  Connects as client     │                      │
│                     │  Gets IP: 192.168.4.x   │                      │
│                     │  (assigned by DHCP)     │                      │
│                     └─────────────────────────┘                      │
│                                                                      │
│   ┌──────────────────────────────────────────────────────────────┐   │
│   │  WHY THIS DESIGN?                                             │   │
│   │                                                               │   │
│   │  ✓ Works anywhere - no WiFi router needed                    │   │
│   │  ✓ No internet required - completely standalone              │   │
│   │  ✓ Secure - isolated network, no external access             │   │
│   │  ✓ Reliable - no dependency on hospital/clinic network       │   │
│   │  ✓ Portable - take it anywhere                               │   │
│   └──────────────────────────────────────────────────────────────┘   │
│                                                                      │
└─────────────────────────────────────────────────────────────────────┘
```

**IP Addresses Explained:**
- `192.168.4.1` — The Raspberry Pi (always this address)
- `192.168.4.10` to `192.168.4.50` — Range for connecting devices (ESP32 gets one)

---

## 📊 Data Flow

Here's exactly what happens when you press and hold the button:

```
┌─────────────────────────────────────────────────────────────────────────┐
│                         DATA FLOW DIAGRAM                                │
├─────────────────────────────────────────────────────────────────────────┤
│                                                                          │
│  STEP 1: Button Press Detected                                          │
│  ─────────────────────────────                                          │
│                                                                          │
│    [Button] ──GPIO0──▶ [ESP32-C6]                                       │
│                          │                                               │
│                          │ "Button is LOW (pressed)"                     │
│                          ▼                                               │
│                                                                          │
│  STEP 2: Image Capture                                                  │
│  ─────────────────────                                                  │
│                                                                          │
│    [ESP32-C6] ──I2C──▶ [Camera] "Configure settings"                    │
│    [ESP32-C6] ──SPI──▶ [Camera] "Start capture!"                        │
│    [Camera] ──────────────────▶ [Captures light, creates JPEG]          │
│    [Camera] ──SPI──▶ [ESP32-C6] "Here's the image data"                 │
│                          │                                               │
│                          │ ~50-150 KB of JPEG data                       │
│                          ▼                                               │
│                                                                          │
│  STEP 3: WiFi Transmission                                              │
│  ─────────────────────────                                              │
│                                                                          │
│    [ESP32-C6] ──WiFi──▶ [Raspberry Pi]                                  │
│                                                                          │
│    HTTP POST Request:                                                    │
│    ┌────────────────────────────────────────────┐                       │
│    │ POST /upload HTTP/1.1                      │                       │
│    │ Host: 192.168.4.1:5000                     │                       │
│    │ Content-Type: multipart/form-data          │                       │
│    │                                            │                       │
│    │ [JPEG image binary data]                   │                       │
│    └────────────────────────────────────────────┘                       │
│                          │                                               │
│                          ▼                                               │
│                                                                          │
│  STEP 4: Server Processing                                              │
│  ─────────────────────────                                              │
│                                                                          │
│    [Flask Server]                                                        │
│       │                                                                  │
│       ├──▶ Receive image data                                           │
│       ├──▶ Generate timestamp filename                                  │
│       ├──▶ Save to captures/ folder                                     │
│       ├──▶ (Optional) Run ML model                                      │
│       │                                                                  │
│       ▼                                                                  │
│    [Response to ESP32]                                                  │
│    ┌────────────────────────────────────────────┐                       │
│    │ {                                          │                       │
│    │   "success": true,                         │                       │
│    │   "filename": "capture_20260103_140522.jpg"│                       │
│    │ }                                          │                       │
│    └────────────────────────────────────────────┘                       │
│                                                                          │
│  STEP 5: Repeat (while button held)                                     │
│  ──────────────────────────────────                                     │
│                                                                          │
│    Wait 500ms, then go back to Step 2                                   │
│    (Takes ~2 images per second while button is held)                    │
│                                                                          │
└─────────────────────────────────────────────────────────────────────────┘
```

---

## 📁 Software Architecture

### ESP32-C6 Code Structure

The firmware consists of three files:

```
src/
├── main.cpp          ← Main program logic
├── config.h          ← Settings (WiFi, pins, etc.)
└── memorysaver.h     ← Camera model selection
```

**main.cpp Program Flow:**

```
┌─────────────────────────────────────────────────────────────┐
│                    ESP32-C6 PROGRAM FLOW                     │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│   ┌─────────────────┐                                        │
│   │     setup()     │  ◀── Runs ONCE at power-on            │
│   └────────┬────────┘                                        │
│            │                                                 │
│            ├── Allocate memory buffer (150KB for images)     │
│            ├── Setup button input pin                        │
│            ├── Connect to WiFi network                       │
│            ├── Initialize camera (SPI + I2C)                 │
│            │                                                 │
│            ▼                                                 │
│   ┌─────────────────┐                                        │
│   │     loop()      │  ◀── Runs FOREVER (repeats)           │
│   └────────┬────────┘                                        │
│            │                                                 │
│            ├── Is button being held?                         │
│            │       │                                         │
│            │       ├── NO  → Do nothing, loop again         │
│            │       │                                         │
│            │       └── YES → Has 500ms passed?              │
│            │                   │                             │
│            │                   ├── NO  → Loop again         │
│            │                   │                             │
│            │                   └── YES ↓                     │
│            │                                                 │
│            │   ┌─────────────────────────────────────┐       │
│            │   │  captureImage()                     │       │
│            │   │  • Tell camera to take photo        │       │
│            │   │  • Wait for capture complete        │       │
│            │   │  • Read JPEG data from camera       │       │
│            │   │  • Store in memory buffer           │       │
│            │   └─────────────────────────────────────┘       │
│            │                        │                        │
│            │                        ▼                        │
│            │   ┌─────────────────────────────────────┐       │
│            │   │  sendImageToServer()                │       │
│            │   │  • Build HTTP POST request          │       │
│            │   │  • Send image data over WiFi        │       │
│            │   │  • Wait for server response         │       │
│            │   └─────────────────────────────────────┘       │
│            │                                                 │
│            └──────────────────── Loop back ◀────────────────┘
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

---

### Raspberry Pi Server Structure

```
server/
├── app.py            ← Flask web server
├── requirements.txt  ← Python dependencies
├── setup_ap.sh       ← Creates WiFi access point
├── stop_ap.sh        ← Stops WiFi access point
└── captures/         ← Where images are saved
```

**app.py Endpoints:**

```
┌─────────────────────────────────────────────────────────────┐
│                    FLASK SERVER API                          │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│   GET /                                                      │
│   ├── Purpose: Health check                                  │
│   └── Returns: { status: "running", ... }                   │
│                                                              │
│   POST /upload                                               │
│   ├── Purpose: Receive and save images                       │
│   ├── Input: multipart/form-data with "image" field         │
│   └── Returns: { success: true, filename: "...", ... }      │
│                                                              │
│   GET /captures                                              │
│   ├── Purpose: List all saved images                         │
│   └── Returns: { files: ["img1.jpg", "img2.jpg", ...] }     │
│                                                              │
│   POST /clear                                                │
│   ├── Purpose: Delete all saved images                       │
│   └── Returns: { message: "Deleted X files" }               │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

---

## 🔌 Pin Connections Summary

### Physical Wiring Overview

```
┌─────────────────────────────────────────────────────────────────────────┐
│                        WIRING DIAGRAM                                    │
├─────────────────────────────────────────────────────────────────────────┤
│                                                                          │
│                          ┌───────────────┐                               │
│                          │   BUTTON      │                               │
│                          │   ┌───┐       │                               │
│                          │   │   │       │                               │
│                          │   └─┬─┘       │                               │
│                          │     │         │                               │
│                          └─────┼─────────┘                               │
│                                │                                         │
│                     ┌──────────┴──────────┐                              │
│                     │                     │                              │
│   ┌─────────────────┼─────────────────────┼───────────────────────────┐  │
│   │  ESP32-C6       │                     │                           │  │
│   │                 ▼                     ▼                           │  │
│   │            [GPIO0/D0]             [GND]                           │  │
│   │                                                                   │  │
│   │   [GPIO21/D3]────CS                                               │  │
│   │   [GPIO18/D10]───MOSI     ┌─────────────────────┐                │  │
│   │   [GPIO20/D9]────MISO────▶│    ArduCAM          │                │  │
│   │   [GPIO19/D8]────SCK      │    OV5642           │                │  │
│   │   [GPIO22/D4]────SDA      │                     │                │  │
│   │   [GPIO23/D5]────SCL      │    [Camera Lens]    │                │  │
│   │   [3V3]──────────VCC      │        ◉           │                │  │
│   │   [GND]──────────GND      └─────────────────────┘                │  │
│   │                                                                   │  │
│   └───────────────────────────────────────────────────────────────────┘  │
│                                                                          │
│   LEGEND:                                                                │
│   ────  Wire connection                                                  │
│   CS    Chip Select (SPI)                                               │
│   MOSI  Master Out Slave In (SPI data to camera)                        │
│   MISO  Master In Slave Out (SPI data from camera)                      │
│   SCK   Serial Clock (SPI timing)                                       │
│   SDA   Serial Data (I2C)                                               │
│   SCL   Serial Clock (I2C)                                              │
│   VCC   Power (3.3V)                                                    │
│   GND   Ground                                                          │
│                                                                          │
└─────────────────────────────────────────────────────────────────────────┘
```

### Pin Reference Table

| ESP32-C6 Pin | GPIO Number | Connected To | Purpose |
|--------------|-------------|--------------|---------|
| D0 | GPIO0 | Button + GND | Capture trigger |
| D3 | GPIO21 | Camera CS | SPI chip select |
| D4 | GPIO22 | Camera SDA | I2C data |
| D5 | GPIO23 | Camera SCL | I2C clock |
| D8 | GPIO19 | Camera SCK | SPI clock |
| D9 | GPIO20 | Camera MISO | SPI data in |
| D10 | GPIO18 | Camera MOSI | SPI data out |
| 3V3 | - | Camera VCC | 3.3V power |
| GND | - | Camera GND, Button | Ground |

---

## 🧠 Key Concepts to Remember

### 1. Two Communication Protocols

The camera uses **both** SPI and I2C:
- **I2C** (2 wires) — For sending commands and settings to the camera
- **SPI** (4 wires) — For receiving image data quickly

### 2. Self-Contained Network

The Raspberry Pi creates its own WiFi network. You don't need:
- ❌ An internet connection
- ❌ A WiFi router
- ❌ Any network infrastructure

### 3. Continuous Capture Mode

While the button is held:
- Images are captured every 500ms (configurable)
- Each image is immediately sent to the server
- This allows capturing multiple angles quickly

### 4. Stateless Communication

Each image upload is independent:
- No session tracking
- No authentication (secure because it's an isolated network)
- Simple request-response pattern

---

## 📐 System Specifications

| Specification | Value |
|--------------|-------|
| Camera Resolution | 640×480 (default), up to 2592×1944 |
| Image Format | JPEG |
| Typical Image Size | 30-100 KB |
| Capture Rate | ~2 images/second |
| WiFi Protocol | 802.11 b/g/n (2.4 GHz) |
| Effective Range | 3-10 meters |
| Power | USB (5V) for ESP32, USB-C for Pi |

---

## 🔜 Next Steps

Now that you understand how the system fits together, continue to:

1. **[Concepts Section](../02-concepts/)** — Deeper explanations of each technology
2. **[Hardware Guide](../03-hardware-guide/)** — Build the physical device
3. **[Setup Guides](../06-setup-guides/)** — Get everything running

