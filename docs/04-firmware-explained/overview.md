# 🔧 Firmware Overview

This section explains the ESP32-C6 firmware — the code that runs on the camera device. By the end, you'll understand exactly what the code does and how it works.

---

## 📁 File Structure

The firmware consists of three files:

```
src/
├── main.cpp          ← Main program (the heart of the system)
├── config.h          ← Configuration settings
└── memorysaver.h     ← Camera module selection
```

### What Each File Does

| File | Purpose | When to Edit |
|------|---------|--------------|
| **main.cpp** | Contains all the logic: WiFi, camera, button, HTTP | Rarely (unless adding features) |
| **config.h** | Settings like WiFi password, pins, resolution | Often (to customize) |
| **memorysaver.h** | Tells ArduCAM library which camera we're using | Never (unless changing camera) |

---

## 🔄 Program Flow

Here's the big picture of what the firmware does:

```
┌─────────────────────────────────────────────────────────────────────┐
│                     FIRMWARE FLOW                                    │
├─────────────────────────────────────────────────────────────────────┤
│                                                                      │
│   POWER ON                                                           │
│      │                                                               │
│      ▼                                                               │
│   ┌─────────────────────────────────────────────────────────────┐   │
│   │                       setup()                                │   │
│   │                                                              │   │
│   │   1. Initialize serial communication (for debug messages)    │   │
│   │   2. Allocate 150KB memory buffer for images                │   │
│   │   3. Configure button pin as input                          │   │
│   │   4. Connect to WiFi network                                │   │
│   │   5. Initialize camera (SPI + I2C)                          │   │
│   │   6. Print "System Ready"                                   │   │
│   │                                                              │   │
│   │   Time: ~3-5 seconds                                        │   │
│   └─────────────────────────────────────────────────────────────┘   │
│      │                                                               │
│      │ (Runs once, then moves to loop)                              │
│      ▼                                                               │
│   ┌─────────────────────────────────────────────────────────────┐   │
│   │                       loop()                                 │   │
│   │                                                              │   │
│   │   ┌─────────────────────────────────────────────────────┐   │   │
│   │   │  Is button being held down?                         │   │   │
│   │   └─────────────────────┬───────────────────────────────┘   │   │
│   │                         │                                    │   │
│   │              ┌──────────┴──────────┐                        │   │
│   │              │                     │                        │   │
│   │              ▼                     ▼                        │   │
│   │           NO                      YES                       │   │
│   │           │                        │                        │   │
│   │           │                        ▼                        │   │
│   │           │         ┌─────────────────────────────┐        │   │
│   │           │         │ Has 500ms passed since     │        │   │
│   │           │         │ last capture?              │        │   │
│   │           │         └─────────────┬───────────────┘        │   │
│   │           │                       │                        │   │
│   │           │            ┌──────────┴──────────┐             │   │
│   │           │            │                     │             │   │
│   │           │            ▼                     ▼             │   │
│   │           │           NO                    YES            │   │
│   │           │            │                     │             │   │
│   │           │            │                     ▼             │   │
│   │           │            │      ┌─────────────────────┐     │   │
│   │           │            │      │ 1. Capture image    │     │   │
│   │           │            │      │ 2. Send to server   │     │   │
│   │           │            │      │ 3. Log result       │     │   │
│   │           │            │      └─────────────────────┘     │   │
│   │           │            │                     │             │   │
│   │           └────────────┴─────────────────────┘             │   │
│   │                         │                                    │   │
│   │                         ▼                                    │   │
│   │                   Wait 10ms                                 │   │
│   │                         │                                    │   │
│   └─────────────────────────┴────────────────────────────────────┘   │
│                              │                                       │
│                              └──────── Repeats forever ◀─────────────┘
│                                                                      │
└─────────────────────────────────────────────────────────────────────┘
```

---

## 📦 Key Components

### 1. Global Objects and Variables

```cpp
// The camera object (uses ArduCAM library)
ArduCAM myCAM(OV5642, CAM_CS_PIN);

// State tracking
volatile bool buttonPressed = false;    // Is button pressed?
unsigned long lastCaptureTime = 0;      // When did we last capture?
uint32_t captureSequence = 0;           // How many images taken?
bool cameraReady = false;               // Is camera initialized?
bool wifiConnected = false;             // Are we connected to WiFi?

// Memory for storing images
uint8_t* imageBuffer = nullptr;         // Pointer to 150KB buffer
```

### 2. Main Functions

| Function | Purpose |
|----------|---------|
| `setup()` | Initialize everything (runs once) |
| `loop()` | Main program loop (runs forever) |
| `setupWiFi()` | Connect to WiFi network |
| `setupCamera()` | Initialize camera hardware |
| `setupButton()` | Configure button input |
| `isButtonHeld()` | Check button state with debouncing |
| `captureImage()` | Take a photo, store in buffer |
| `sendImageToServer()` | HTTP POST image to Raspberry Pi |
| `debugPrint()` | Print debug messages |

---

## 🧠 Memory Management

The ESP32-C6 has limited RAM (~512KB). We carefully manage memory:

```
┌─────────────────────────────────────────────────────────────┐
│                    MEMORY USAGE                              │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│   Total RAM: ~512 KB                                         │
│                                                              │
│   ┌─────────────────────────────────────────────────┐       │
│   │ Image Buffer                        150 KB      │       │
│   │ (allocated with malloc)                         │       │
│   └─────────────────────────────────────────────────┘       │
│                                                              │
│   ┌─────────────────────────────────────────────────┐       │
│   │ WiFi Stack                          ~50 KB      │       │
│   │ (managed by ESP-IDF)                            │       │
│   └─────────────────────────────────────────────────┘       │
│                                                              │
│   ┌─────────────────────────────────────────────────┐       │
│   │ HTTP Payload Buffer                 ~150 KB     │       │
│   │ (temporary, freed after each send)              │       │
│   └─────────────────────────────────────────────────┘       │
│                                                              │
│   ┌─────────────────────────────────────────────────┐       │
│   │ Stack, Variables, etc.              ~50 KB      │       │
│   └─────────────────────────────────────────────────┘       │
│                                                              │
│   Remaining: ~100 KB (safety margin)                        │
│                                                              │
│   ⚠️  Image buffer is the largest single allocation!        │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

### Why 150KB for Images?

- 640×480 JPEG at quality 80 is typically 30-60KB
- We allow up to 150KB for higher resolutions
- If image exceeds this, capture fails (safety check)

---

## 🔧 Configuration Points

Things you might want to change are in `config.h`:

| Setting | What It Does | Default |
|---------|--------------|---------|
| `WIFI_SSID` | Network name to connect to | "OralVisionAP" |
| `WIFI_PASSWORD` | Network password | "oralvision2026" |
| `SERVER_IP` | Raspberry Pi's IP address | "192.168.4.1" |
| `SERVER_PORT` | Flask server port | 5000 |
| `CAMERA_RESOLUTION` | Image size | OV5642_640x480 |
| `CAPTURE_INTERVAL_MS` | Time between captures | 500 (2 per second) |
| `BUTTON_PIN` | GPIO for button | 0 |
| `DEBUG_SERIAL` | Enable debug output | true |

---

## 📊 Timing Characteristics

| Operation | Typical Time |
|-----------|--------------|
| WiFi connection | 2-5 seconds |
| Camera initialization | 1-2 seconds |
| Single image capture | 100-300ms |
| Image transfer (WiFi) | 100-300ms |
| **Complete capture-to-saved cycle** | **~500ms** |

This means while holding the button, you get approximately **2 images per second**.

---

## 🐛 Debugging

The firmware outputs messages via USB Serial:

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

[Capture #1]
FIFO length: 45678 bytes
Image captured: 45678 bytes
Sending to: http://192.168.4.1:5000/upload
HTTP Response: 200
Server response: {"success": true, "filename": "capture_20260103_140522.jpg"}
Image sent successfully!
```

### Viewing Debug Output

1. Connect ESP32 via USB
2. Open Serial Monitor in PlatformIO/VS Code
3. Set baud rate to **115200**
4. Reset the board to see startup messages

---

## 📚 Continue to Detailed Walkthroughs

- **[config.h Explained](config-h-explained.md)** — Every setting explained
- **[main.cpp Walkthrough](main-cpp-walkthrough.md)** — Line-by-line code explanation
- **[memorysaver.h Explained](memorysaver-explained.md)** — Camera selection file

