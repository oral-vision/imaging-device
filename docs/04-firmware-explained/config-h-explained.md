# ⚙️ config.h Explained

This document explains every setting in the `config.h` configuration file. This is the main file you'll edit to customize the system.

---

## 📍 File Location

```
src/
├── main.cpp
├── config.h          ← This file
└── memorysaver.h
```

---

## 🌐 WiFi Configuration

```cpp
// ============================================
// WiFi Configuration
// Connect to Raspberry Pi 5 Access Point
// ============================================
#define WIFI_SSID "OralVisionAP"
#define WIFI_PASSWORD "oralvision2026"
```

### `WIFI_SSID`

**What it is:** The name of the WiFi network to connect to.

**Default:** `"OralVisionAP"`

**When to change:** Only if you changed the network name in `setup_ap.sh` on the Raspberry Pi.

**Requirements:**
- Must be inside double quotes
- Case-sensitive (must match exactly)
- Maximum 32 characters

**Example:**
```cpp
#define WIFI_SSID "MyCustomNetwork"
```

---

### `WIFI_PASSWORD`

**What it is:** The password for the WiFi network.

**Default:** `"oralvision2026"`

**When to change:** Only if you changed the password in `setup_ap.sh`.

**Requirements:**
- Must be inside double quotes
- Minimum 8 characters for WPA2
- Case-sensitive

**Example:**
```cpp
#define WIFI_PASSWORD "MySecurePassword123"
```

---

## 🖥️ Server Configuration

```cpp
// ============================================
// Server Configuration (Raspberry Pi 5)
// The RPi5 acts as both the WiFi AP and the server
// ============================================
#define SERVER_IP "192.168.4.1"  // RPi5 Access Point IP (fixed)
#define SERVER_PORT 5000
#define UPLOAD_ENDPOINT "/upload"
```

### `SERVER_IP`

**What it is:** The IP address of the Raspberry Pi server.

**Default:** `"192.168.4.1"`

**When to change:** Usually never. The Raspberry Pi's access point IP is always `192.168.4.1` by default.

**Note:** If you modified `AP_IP` in `setup_ap.sh`, you must update this to match.

---

### `SERVER_PORT`

**What it is:** The port number the Flask server listens on.

**Default:** `5000`

**When to change:** Only if you modified the Flask server to use a different port.

**Common ports:**
- 5000 (our default, common for Flask)
- 8080 (alternative)
- 80 (standard HTTP, requires root on Pi)

---

### `UPLOAD_ENDPOINT`

**What it is:** The URL path for uploading images.

**Default:** `"/upload"`

**When to change:** Only if you modified the Flask server's endpoint name.

**The full URL becomes:** `http://192.168.4.1:5000/upload`

---

## 📷 Camera Configuration

```cpp
// ============================================
// Camera Configuration
// ============================================
// Image resolution options:
// OV5642_320x240, OV5642_640x480, OV5642_1280x960,
// OV5642_1600x1200, OV5642_2048x1536, OV5642_2592x1944
#define CAMERA_RESOLUTION OV5642_640x480

// JPEG quality (0-100, higher = better quality, larger file)
#define JPEG_QUALITY 80
```

### `CAMERA_RESOLUTION`

**What it is:** The size of captured images in pixels.

**Default:** `OV5642_640x480`

**Options:**

| Setting | Resolution | Pixels | Typical Size | Use Case |
|---------|------------|--------|--------------|----------|
| `OV5642_320x240` | 320×240 | 76,800 | 10-20 KB | Fast preview |
| `OV5642_640x480` | 640×480 | 307,200 | 30-60 KB | **Recommended** |
| `OV5642_1280x960` | 1280×960 | 1.2M | 100-200 KB | Higher detail |
| `OV5642_1600x1200` | 1600×1200 | 1.9M | 200-300 KB | High quality |
| `OV5642_2048x1536` | 2048×1536 | 3.1M | 300-500 KB | Very high |
| `OV5642_2592x1944` | 2592×1944 | 5M | 500+ KB | Maximum |

**Trade-offs:**

```
Higher Resolution
      │
      ├── ✓ More detail (better for diagnosis)
      ├── ✗ Larger files (slower transfer)
      ├── ✗ May exceed buffer size
      └── ✗ Slower capture rate

Lower Resolution
      │
      ├── ✓ Smaller files (faster transfer)
      ├── ✓ Faster capture rate
      └── ✗ Less detail
```

**Recommendation:** Start with `OV5642_640x480`. Increase only if more detail is needed.

---

### `JPEG_QUALITY`

**What it is:** Compression quality for JPEG images.

**Default:** `80`

**Range:** 0-100

| Quality | File Size | Visual Quality | Use |
|---------|-----------|----------------|-----|
| 30-50 | Very small | Noticeably blurry | Thumbnails |
| 60-70 | Small | Good | Web images |
| **80** | Medium | **Very good** | **Medical (default)** |
| 90-100 | Large | Near-perfect | Professional |

**Note:** This setting is defined but not actively used in the current code. The camera uses its default quality settings.

---

## 🔘 Button Configuration

```cpp
// ============================================
// Button Configuration
// ============================================
#define BUTTON_PIN 0          // GPIO0 (D0 on XIAO ESP32-C6)
#define DEBOUNCE_DELAY_MS 50  // Debounce time in milliseconds
```

### `BUTTON_PIN`

**What it is:** The GPIO pin number where the button is connected.

**Default:** `0` (GPIO0, labeled D0 on the XIAO board)

**When to change:** If you connect your button to a different pin.

**XIAO ESP32-C6 Pin Reference:**
```
D0 = GPIO0    D1 = GPIO1    D2 = GPIO2    D3 = GPIO21
D4 = GPIO22   D5 = GPIO23   D6 = GPIO16   D7 = GPIO17
D8 = GPIO19   D9 = GPIO20   D10 = GPIO18
```

**Example:** To use pin D2 instead:
```cpp
#define BUTTON_PIN 2  // GPIO2 (D2)
```

---

### `DEBOUNCE_DELAY_MS`

**What it is:** Time to wait for button signal to stabilize.

**Default:** `50` milliseconds

**Why it's needed:**

```
Physical button press creates "bounce":

Real press:     ─────┐     ┌──────────────
                     │     │
                     └─────┘

What the pin sees:  ─┐ ┌┐┌┐     ┌──────────
                     └┘└┘└┘─────┘
                     ▲
                     │
                     Rapid on/off "bouncing"
```

The debounce delay ignores rapid changes, waiting until the signal is stable.

**When to change:**
- Increase to 75-100ms if button seems "jittery"
- Decrease to 25ms if button feels unresponsive

---

## ⏱️ Capture Configuration

```cpp
// ============================================
// Capture Configuration
// ============================================
#define CAPTURE_INTERVAL_MS 500  // Time between captures while button held
```

### `CAPTURE_INTERVAL_MS`

**What it is:** Minimum time between consecutive image captures (in milliseconds).

**Default:** `500` (half a second = 2 images per second)

**When to change:**

| Value | Captures/Second | Use Case |
|-------|----------------|----------|
| 250 | 4 | Fast scanning |
| **500** | 2 | **Normal use** |
| 1000 | 1 | Slow, deliberate |
| 2000 | 0.5 | Very slow |

**Constraints:**
- Going too fast may overwhelm WiFi or server
- Each capture + send takes ~300-500ms anyway
- Values below 300ms won't actually capture faster

---

## 📌 Camera Pin Configuration

```cpp
// ============================================
// Camera Pin Configuration (SPI + I2C)
// ============================================
#define CAM_CS_PIN 21     // GPIO21 (D3) - SPI Chip Select
#define CAM_MOSI_PIN 18   // GPIO18 (D10) - SPI MOSI
#define CAM_MISO_PIN 20   // GPIO20 (D9) - SPI MISO
#define CAM_SCK_PIN 19    // GPIO19 (D8) - SPI Clock
#define CAM_SDA_PIN 22    // GPIO22 (D4) - I2C Data
#define CAM_SCL_PIN 23    // GPIO23 (D5) - I2C Clock
```

### Pin Assignments

These define which ESP32-C6 pins connect to the camera:

| Setting | GPIO | Board Label | Camera Pin | Purpose |
|---------|------|-------------|------------|---------|
| `CAM_CS_PIN` | 21 | D3 | CS | SPI chip select |
| `CAM_MOSI_PIN` | 18 | D10 | MOSI | Data to camera |
| `CAM_MISO_PIN` | 20 | D9 | MISO | Data from camera |
| `CAM_SCK_PIN` | 19 | D8 | SCK | SPI clock |
| `CAM_SDA_PIN` | 22 | D4 | SDA | I2C data |
| `CAM_SCL_PIN` | 23 | D5 | SCL | I2C clock |

**When to change:** Only if you wire the camera differently. The defaults match the recommended wiring in the hardware guide.

**⚠️ Warning:** Changing these requires physically rewiring the camera. Make sure hardware and software match!

---

## 🐛 Debug Configuration

```cpp
// ============================================
// Debug Configuration
// ============================================
#define DEBUG_SERIAL true
#define SERIAL_BAUD_RATE 115200
```

### `DEBUG_SERIAL`

**What it is:** Enable or disable debug messages via USB Serial.

**Default:** `true`

**Options:**
- `true` — Print debug messages (recommended during development)
- `false` — Silent operation (slightly faster, no USB needed)

---

### `SERIAL_BAUD_RATE`

**What it is:** Speed of serial communication in bits per second.

**Default:** `115200`

**Common values:**
- 9600 — Very slow, very compatible
- 115200 — Standard, fast enough for debug
- 921600 — Very fast (may have issues with some adapters)

**Important:** Your Serial Monitor must be set to the same baud rate to see messages correctly.

---

## 📋 Quick Reference

| Setting | Default | Purpose |
|---------|---------|---------|
| `WIFI_SSID` | "OralVisionAP" | WiFi network name |
| `WIFI_PASSWORD` | "oralvision2026" | WiFi password |
| `SERVER_IP` | "192.168.4.1" | Raspberry Pi IP |
| `SERVER_PORT` | 5000 | Flask server port |
| `UPLOAD_ENDPOINT` | "/upload" | Upload URL path |
| `CAMERA_RESOLUTION` | OV5642_640x480 | Image size |
| `JPEG_QUALITY` | 80 | Compression quality |
| `BUTTON_PIN` | 0 | Button GPIO |
| `DEBOUNCE_DELAY_MS` | 50 | Button debounce time |
| `CAPTURE_INTERVAL_MS` | 500 | Time between captures |
| `DEBUG_SERIAL` | true | Enable serial output |
| `SERIAL_BAUD_RATE` | 115200 | Serial speed |

---

## 🔄 After Making Changes

After editing `config.h`:

1. **Save the file**
2. **Rebuild the project** (PlatformIO will recompile)
3. **Upload to ESP32** (press Upload button)
4. **Restart** (automatic after upload)

The new settings take effect immediately after upload.

