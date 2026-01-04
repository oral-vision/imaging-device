# 📝 main.cpp Walkthrough

This document explains the main firmware code line by line. We'll cover what each section does and why.

---

## 📍 File Location

```
src/
├── main.cpp          ← This file
├── config.h
└── memorysaver.h
```

---

## 📚 Section 1: File Header and Includes (Lines 1-21)

```cpp
/**
 * Oral Cancer Detection Camera
 * 
 * XIAO ESP32-C6 firmware for capturing images with ArduCAM OV5642
 * and sending them to a Raspberry Pi 5 server for ML processing.
 */

#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <SPI.h>
#include <ArduCAM.h>
#include "memorysaver.h"
#include "config.h"
```

### What's Happening

The `#include` statements bring in external code libraries:

| Include | What It Provides |
|---------|------------------|
| `Arduino.h` | Basic Arduino functions (`pinMode`, `digitalWrite`, etc.) |
| `WiFi.h` | WiFi connectivity for ESP32 |
| `HTTPClient.h` | HTTP request functions |
| `Wire.h` | I2C communication protocol |
| `SPI.h` | SPI communication protocol |
| `ArduCAM.h` | Camera control library |
| `memorysaver.h` | Our camera selection file |
| `config.h` | Our configuration settings |

### Analogy

Think of `#include` like importing a toolbox. Instead of building every tool from scratch, we use pre-made ones.

---

## 🌍 Section 2: Global Objects and Variables (Lines 22-39)

```cpp
// ============================================
// Global Objects
// ============================================
ArduCAM myCAM(OV5642, CAM_CS_PIN);

// ============================================
// State Variables
// ============================================
volatile bool buttonPressed = false;
unsigned long lastDebounceTime = 0;
unsigned long lastCaptureTime = 0;
uint32_t captureSequence = 0;
bool cameraReady = false;
bool wifiConnected = false;

// Image buffer
#define MAX_IMAGE_SIZE 150000  // 150KB max for JPEG
uint8_t* imageBuffer = nullptr;
```

### What Each Variable Does

| Variable | Type | Purpose |
|----------|------|---------|
| `myCAM` | ArduCAM | The camera object we'll use to control the hardware |
| `buttonPressed` | bool | (Currently unused, reserved for interrupt-based button) |
| `lastDebounceTime` | unsigned long | When we last detected a button state change |
| `lastCaptureTime` | unsigned long | When we last captured an image |
| `captureSequence` | uint32_t | Counter of how many images we've taken |
| `cameraReady` | bool | Is the camera successfully initialized? |
| `wifiConnected` | bool | Are we connected to WiFi? |
| `MAX_IMAGE_SIZE` | constant | Maximum image size we can handle (150KB) |
| `imageBuffer` | uint8_t* | Pointer to memory where we'll store images |

### Why `volatile`?

The `volatile` keyword tells the compiler that `buttonPressed` might change unexpectedly (e.g., from an interrupt). This prevents certain optimizations that could cause bugs.

### Why `nullptr`?

`imageBuffer` starts as `nullptr` (null pointer) because we haven't allocated memory yet. We'll do that in `setup()`.

---

## 📋 Section 3: Function Prototypes (Lines 41-51)

```cpp
// ============================================
// Function Prototypes
// ============================================
void setupWiFi();
void setupCamera();
void setupButton();
bool isButtonHeld();
bool captureImage(uint32_t* imageSize);
bool sendImageToServer(uint8_t* data, uint32_t size);
void debugPrint(const char* message);
void debugPrintf(const char* format, ...);
```

### What Are Prototypes?

**Function prototypes** declare functions before they're defined. This tells the compiler:
- The function exists
- What parameters it takes
- What it returns

This allows functions to call each other regardless of their order in the file.

---

## 🚀 Section 4: setup() Function (Lines 53-82)

```cpp
void setup() {
    // Initialize serial for debugging
    #if DEBUG_SERIAL
    Serial.begin(SERIAL_BAUD_RATE);
    while (!Serial && millis() < 3000);
    delay(1000);
    debugPrint("\n\n=================================");
    debugPrint("Oral Cancer Detection Camera");
    debugPrint("=================================\n");
    #endif

    // Allocate image buffer
    imageBuffer = (uint8_t*)malloc(MAX_IMAGE_SIZE);
    if (imageBuffer == nullptr) {
        debugPrint("ERROR: Failed to allocate image buffer!");
        while (1) delay(1000);  // Halt forever
    }
    debugPrint("Image buffer allocated successfully");

    // Initialize components
    setupButton();
    setupWiFi();
    setupCamera();

    debugPrint("\n--- System Ready ---");
    debugPrint("Hold button to capture and send images\n");
}
```

### Step-by-Step Breakdown

**Lines 58-65: Initialize Serial Communication**
```cpp
#if DEBUG_SERIAL
Serial.begin(SERIAL_BAUD_RATE);
while (!Serial && millis() < 3000);
```
- `#if DEBUG_SERIAL` — Only compile this code if debugging is enabled
- `Serial.begin(115200)` — Start serial at 115200 baud
- `while (!Serial && millis() < 3000)` — Wait up to 3 seconds for serial to be ready

**Lines 68-73: Allocate Image Buffer**
```cpp
imageBuffer = (uint8_t*)malloc(MAX_IMAGE_SIZE);
if (imageBuffer == nullptr) {
    debugPrint("ERROR: Failed to allocate image buffer!");
    while (1) delay(1000);
}
```
- `malloc(MAX_IMAGE_SIZE)` — Request 150KB of RAM
- If allocation fails (returns `nullptr`), we can't continue
- `while (1) delay(1000)` — Infinite loop (halts the program)

**Lines 76-78: Initialize Components**
```cpp
setupButton();
setupWiFi();
setupCamera();
```
Each function handles its own initialization. Order matters:
1. Button first (simple, always works)
2. WiFi second (can work without camera)
3. Camera last (most complex)

---

## 🔄 Section 5: loop() Function (Lines 84-116)

```cpp
void loop() {
    // Check if button is being held
    if (isButtonHeld()) {
        // Check if enough time has passed since last capture
        unsigned long currentTime = millis();
        if (currentTime - lastCaptureTime >= CAPTURE_INTERVAL_MS) {
            lastCaptureTime = currentTime;
            
            debugPrintf("\n[Capture #%lu]", ++captureSequence);
            
            // Capture image
            uint32_t imageSize = 0;
            if (captureImage(&imageSize)) {
                debugPrintf("Image captured: %lu bytes", imageSize);
                
                // Send to server
                if (sendImageToServer(imageBuffer, imageSize)) {
                    debugPrint("Image sent successfully!");
                } else {
                    debugPrint("Failed to send image");
                }
            } else {
                debugPrint("Failed to capture image");
            }
        }
    }
    
    // Small delay to prevent watchdog issues
    delay(10);
}
```

### Visual Flow

```
┌─────────────────────────────────────────────────────────────┐
│                        loop()                                │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│   ┌──────────────────────┐                                   │
│   │ isButtonHeld()?      │                                   │
│   └──────────┬───────────┘                                   │
│              │                                               │
│      NO ◀────┴────▶ YES                                      │
│       │              │                                       │
│       │              ▼                                       │
│       │    ┌─────────────────────────────┐                  │
│       │    │ Has 500ms passed?           │                  │
│       │    └──────────┬──────────────────┘                  │
│       │               │                                      │
│       │       NO ◀────┴────▶ YES                            │
│       │        │              │                              │
│       │        │              ▼                              │
│       │        │    ┌─────────────────────┐                 │
│       │        │    │ captureImage()      │                 │
│       │        │    └──────────┬──────────┘                 │
│       │        │               │                             │
│       │        │       FAIL ◀──┴──▶ SUCCESS                 │
│       │        │        │              │                     │
│       │        │        │              ▼                     │
│       │        │        │    ┌─────────────────────┐        │
│       │        │        │    │ sendImageToServer() │        │
│       │        │        │    └─────────────────────┘        │
│       │        │        │                                    │
│       └────────┴────────┴────────────────┐                  │
│                                          │                   │
│                                          ▼                   │
│                                   delay(10ms)                │
│                                          │                   │
│                                          └───── Loop back ───┘
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

### Key Lines Explained

**Line 89: Check if button is held**
```cpp
if (isButtonHeld()) {
```
Calls the debounced button check function.

**Lines 91-92: Time-based capture throttling**
```cpp
unsigned long currentTime = millis();
if (currentTime - lastCaptureTime >= CAPTURE_INTERVAL_MS) {
```
- `millis()` returns milliseconds since boot
- Only capture if 500ms has passed since last capture
- This creates the ~2 captures/second rate

**Lines 97-98: Capture image**
```cpp
uint32_t imageSize = 0;
if (captureImage(&imageSize)) {
```
- `&imageSize` passes the address so the function can set the value
- Returns `true` if capture succeeded

**Lines 102-103: Send to server**
```cpp
if (sendImageToServer(imageBuffer, imageSize)) {
```
Passes the image buffer and its size to the send function.

**Line 115: Watchdog delay**
```cpp
delay(10);
```
A small delay prevents the loop from running too fast, which could trigger the watchdog timer (a safety feature that resets the chip if code appears stuck).

---

## 📶 Section 6: setupWiFi() (Lines 118-147)

```cpp
void setupWiFi() {
    debugPrint("Connecting to WiFi...");
    debugPrintf("SSID: %s", WIFI_SSID);
    
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 30) {
        delay(500);
        #if DEBUG_SERIAL
        Serial.print(".");
        #endif
        attempts++;
    }
    
    if (WiFi.status() == WL_CONNECTED) {
        wifiConnected = true;
        debugPrint("");
        debugPrint("WiFi connected!");
        debugPrintf("IP Address: %s", WiFi.localIP().toString().c_str());
        debugPrintf("Signal Strength: %d dBm", WiFi.RSSI());
    } else {
        debugPrint("\nWiFi connection failed!");
        debugPrint("System will continue but cannot send images.");
    }
}
```

### Step-by-Step

**Line 125: Set WiFi mode**
```cpp
WiFi.mode(WIFI_STA);
```
`WIFI_STA` = Station mode (connect to existing network, not create one).

**Line 126: Start connection**
```cpp
WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
```
Begins the connection process using credentials from `config.h`.

**Lines 128-134: Wait for connection**
```cpp
int attempts = 0;
while (WiFi.status() != WL_CONNECTED && attempts < 30) {
    delay(500);
    attempts++;
}
```
- Try for up to 30 × 500ms = 15 seconds
- `WiFi.status()` returns connection state
- `WL_CONNECTED` means successfully connected

**Lines 136-140: Success handling**
```cpp
if (WiFi.status() == WL_CONNECTED) {
    wifiConnected = true;
    debugPrintf("IP Address: %s", WiFi.localIP().toString().c_str());
    debugPrintf("Signal Strength: %d dBm", WiFi.RSSI());
}
```
- Set the flag so we know WiFi is available
- Print our assigned IP address
- Print signal strength (RSSI) in dBm

---

## 📷 Section 7: setupCamera() (Lines 149-220)

```cpp
void setupCamera() {
    debugPrint("\nInitializing camera...");
    
    // Initialize I2C
    Wire.begin(CAM_SDA_PIN, CAM_SCL_PIN);
    debugPrint("I2C initialized");
    
    // Initialize SPI
    SPI.begin(CAM_SCK_PIN, CAM_MISO_PIN, CAM_MOSI_PIN, CAM_CS_PIN);
    debugPrint("SPI initialized");
    
    // Initialize CS pin
    pinMode(CAM_CS_PIN, OUTPUT);
    digitalWrite(CAM_CS_PIN, HIGH);
    
    delay(100);
    
    // Reset the CPLD
    myCAM.write_reg(0x07, 0x80);
    delay(100);
    myCAM.write_reg(0x07, 0x00);
    delay(100);
    
    // Check SPI interface
    uint8_t temp;
    while (1) {
        myCAM.write_reg(ARDUCHIP_TEST1, 0x55);
        temp = myCAM.read_reg(ARDUCHIP_TEST1);
        if (temp != 0x55) {
            debugPrint("SPI interface error! Retrying...");
            delay(1000);
            continue;
        } else {
            debugPrint("SPI interface OK");
            break;
        }
    }
    
    // Check camera module
    uint8_t vid, pid;
    while (1) {
        myCAM.wrSensorReg16_8(0xff, 0x01);
        myCAM.rdSensorReg16_8(OV5642_CHIPID_HIGH, &vid);
        myCAM.rdSensorReg16_8(OV5642_CHIPID_LOW, &pid);
        if ((vid != 0x56) || (pid != 0x42)) {
            debugPrintf("Camera not detected! VID: 0x%02X, PID: 0x%02X", vid, pid);
            delay(1000);
            continue;
        } else {
            debugPrintf("OV5642 detected (VID: 0x%02X, PID: 0x%02X)", vid, pid);
            break;
        }
    }
    
    // Initialize camera
    myCAM.set_format(JPEG);
    myCAM.InitCAM();
    myCAM.write_reg(ARDUCHIP_TIM, VSYNC_LEVEL_MASK);
    
    // Set resolution
    myCAM.OV5642_set_JPEG_size(CAMERA_RESOLUTION);
    debugPrint("Camera resolution set");
    
    delay(1000);
    myCAM.clear_fifo_flag();
    
    cameraReady = true;
    debugPrint("Camera initialized successfully!");
}
```

### Key Steps

**1. Initialize Communication Buses**
```cpp
Wire.begin(CAM_SDA_PIN, CAM_SCL_PIN);  // I2C for config
SPI.begin(CAM_SCK_PIN, CAM_MISO_PIN, CAM_MOSI_PIN, CAM_CS_PIN);  // SPI for data
```

**2. Reset the Camera's CPLD**
```cpp
myCAM.write_reg(0x07, 0x80);  // Reset
delay(100);
myCAM.write_reg(0x07, 0x00);  // Clear reset
```
The CPLD (Complex Programmable Logic Device) on the ArduCAM needs a reset before use.

**3. Verify SPI Connection**
```cpp
myCAM.write_reg(ARDUCHIP_TEST1, 0x55);
temp = myCAM.read_reg(ARDUCHIP_TEST1);
if (temp != 0x55) { /* error */ }
```
Write a test value and read it back. If they match, SPI is working.

**4. Verify Camera Chip**
```cpp
myCAM.rdSensorReg16_8(OV5642_CHIPID_HIGH, &vid);  // Should be 0x56
myCAM.rdSensorReg16_8(OV5642_CHIPID_LOW, &pid);   // Should be 0x42
```
Read the camera's ID registers to confirm it's an OV5642.

**5. Configure Camera**
```cpp
myCAM.set_format(JPEG);                           // Output JPEG, not raw
myCAM.InitCAM();                                   // Load default settings
myCAM.OV5642_set_JPEG_size(CAMERA_RESOLUTION);   // Set resolution
```

---

## 🔘 Section 8: Button Functions (Lines 222-256)

```cpp
void setupButton() {
    debugPrint("Initializing button...");
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    debugPrintf("Button configured on GPIO%d", BUTTON_PIN);
}

bool isButtonHeld() {
    static bool lastButtonState = HIGH;
    static bool stableState = HIGH;
    
    bool currentState = digitalRead(BUTTON_PIN);
    
    if (currentState != lastButtonState) {
        lastDebounceTime = millis();
    }
    lastButtonState = currentState;
    
    if ((millis() - lastDebounceTime) > DEBOUNCE_DELAY_MS) {
        stableState = currentState;
    }
    
    return (stableState == LOW);
}
```

### Debouncing Explained

```
Physical Button Press:
──────┐     ┌────────────────
      │     │
      └─────┘

What the pin might see (bouncing):
──┐ ┌┐┌┐┌─────┐ ┌┐┌─────────
  └─┘└┘└┘     └─┘└┘

After debouncing (stable):
──────┐           ┌──────────
      │           │
      └───────────┘
```

**Key variables:**
- `lastButtonState` — Previous raw reading
- `stableState` — Debounced (stable) state
- `lastDebounceTime` — When we last saw a change

**Logic:**
1. Read current pin state
2. If it changed, reset the debounce timer
3. Only update `stableState` if stable for 50ms
4. Return `true` if stable state is LOW (button pressed)

---

## 📸 Section 9: captureImage() (Lines 258-335)

```cpp
bool captureImage(uint32_t* imageSize) {
    if (!cameraReady) {
        debugPrint("Camera not ready!");
        return false;
    }
    
    // Clear FIFO and start capture
    myCAM.flush_fifo();
    myCAM.clear_fifo_flag();
    myCAM.start_capture();
    
    // Wait for capture to complete
    unsigned long startTime = millis();
    while (!myCAM.get_bit(ARDUCHIP_TRIG, CAP_DONE_MASK)) {
        if (millis() - startTime > 5000) {
            debugPrint("Capture timeout!");
            return false;
        }
        delay(10);
    }
    
    // Read FIFO length
    uint32_t length = myCAM.read_fifo_length();
    debugPrintf("FIFO length: %lu bytes", length);
    
    if (length >= MAX_IMAGE_SIZE) {
        debugPrint("Image too large!");
        return false;
    }
    
    if (length == 0) {
        debugPrint("FIFO empty!");
        return false;
    }
    
    // Read image data from FIFO
    myCAM.CS_LOW();
    myCAM.set_fifo_burst();
    
    uint32_t i = 0;
    bool isHeader = false;
    uint8_t temp, temp_last;
    
    while (length--) {
        temp_last = temp;
        temp = SPI.transfer(0x00);
        
        // Look for JPEG header (0xFFD8)
        if (!isHeader) {
            if ((temp == 0xD8) && (temp_last == 0xFF)) {
                isHeader = true;
                imageBuffer[i++] = temp_last;
                imageBuffer[i++] = temp;
            }
        } else {
            imageBuffer[i++] = temp;
            
            // Check for JPEG end marker (0xFFD9)
            if ((temp == 0xD9) && (temp_last == 0xFF)) {
                break;
            }
        }
        
        if (i >= MAX_IMAGE_SIZE - 1) {
            break;
        }
    }
    
    myCAM.CS_HIGH();
    myCAM.clear_fifo_flag();
    
    *imageSize = i;
    return (i > 0);
}
```

### Capture Flow

```
┌─────────────────────────────────────────────────────────────┐
│                    IMAGE CAPTURE                             │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│   1. PREPARE                                                 │
│      myCAM.flush_fifo()      ← Clear old data               │
│      myCAM.clear_fifo_flag() ← Reset flags                  │
│                                                              │
│   2. CAPTURE                                                 │
│      myCAM.start_capture()   ← Take the picture!            │
│                                                              │
│   3. WAIT                                                    │
│      while (!capture_done) { wait... }                      │
│      (Timeout after 5 seconds)                               │
│                                                              │
│   4. READ DATA                                               │
│      Check FIFO length                                       │
│      Read bytes via SPI                                      │
│      Look for JPEG markers:                                  │
│        0xFF 0xD8 = Start of JPEG                            │
│        0xFF 0xD9 = End of JPEG                              │
│                                                              │
│   5. RETURN                                                  │
│      Set imageSize to number of bytes read                   │
│      Return true if successful                               │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

### JPEG Marker Detection

The code scans for JPEG markers to extract the valid image:

```cpp
// Look for 0xFF followed by 0xD8 (JPEG start)
if ((temp == 0xD8) && (temp_last == 0xFF)) {
    isHeader = true;  // Found the start!
}

// Look for 0xFF followed by 0xD9 (JPEG end)
if ((temp == 0xD9) && (temp_last == 0xFF)) {
    break;  // Found the end, stop reading
}
```

---

## 📤 Section 10: sendImageToServer() (Lines 337-407)

```cpp
bool sendImageToServer(uint8_t* data, uint32_t size) {
    if (!wifiConnected || WiFi.status() != WL_CONNECTED) {
        debugPrint("WiFi not connected!");
        return false;
    }
    
    HTTPClient http;
    
    // Build URL
    String url = String("http://") + SERVER_IP + ":" + SERVER_PORT + UPLOAD_ENDPOINT;
    debugPrintf("Sending to: %s", url.c_str());
    
    http.begin(url);
    http.setTimeout(10000);
    
    // Create multipart form data
    String boundary = "----ESP32CamBoundary";
    String contentType = "multipart/form-data; boundary=" + boundary;
    
    String bodyStart = "--" + boundary + "\r\n";
    bodyStart += "Content-Disposition: form-data; name=\"image\"; filename=\"capture_";
    bodyStart += String(captureSequence);
    bodyStart += ".jpg\"\r\n";
    bodyStart += "Content-Type: image/jpeg\r\n\r\n";
    
    String bodyEnd = "\r\n--" + boundary + "--\r\n";
    
    // Calculate total length
    uint32_t totalLength = bodyStart.length() + size + bodyEnd.length();
    
    // Set headers
    http.addHeader("Content-Type", contentType);
    http.addHeader("Content-Length", String(totalLength));
    
    // Create combined payload
    uint8_t* payload = (uint8_t*)malloc(totalLength);
    if (payload == nullptr) {
        debugPrint("Failed to allocate payload buffer!");
        http.end();
        return false;
    }
    
    // Copy data into payload
    uint32_t offset = 0;
    memcpy(payload + offset, bodyStart.c_str(), bodyStart.length());
    offset += bodyStart.length();
    memcpy(payload + offset, data, size);
    offset += size;
    memcpy(payload + offset, bodyEnd.c_str(), bodyEnd.length());
    
    // Send POST request
    int httpResponseCode = http.POST(payload, totalLength);
    
    free(payload);
    
    if (httpResponseCode > 0) {
        debugPrintf("HTTP Response: %d", httpResponseCode);
        String response = http.getString();
        debugPrintf("Server response: %s", response.c_str());
        http.end();
        return (httpResponseCode == 200 || httpResponseCode == 201);
    } else {
        debugPrintf("HTTP Error: %s", http.errorToString(httpResponseCode).c_str());
        http.end();
        return false;
    }
}
```

### HTTP Request Structure

```
POST /upload HTTP/1.1
Host: 192.168.4.1:5000
Content-Type: multipart/form-data; boundary=----ESP32CamBoundary
Content-Length: 45789

------ESP32CamBoundary
Content-Disposition: form-data; name="image"; filename="capture_1.jpg"
Content-Type: image/jpeg

[JPEG binary data here...]

------ESP32CamBoundary--
```

### Memory Allocation

```cpp
uint8_t* payload = (uint8_t*)malloc(totalLength);
// ... use payload ...
free(payload);  // Important: free after use!
```

This temporary buffer holds the complete HTTP body. We must `free()` it to avoid memory leaks.

---

## 🐛 Section 11: Debug Functions (Lines 409-427)

```cpp
void debugPrint(const char* message) {
    #if DEBUG_SERIAL
    Serial.println(message);
    #endif
}

void debugPrintf(const char* format, ...) {
    #if DEBUG_SERIAL
    char buffer[256];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    Serial.println(buffer);
    #endif
}
```

### Why Custom Debug Functions?

1. **Conditional compilation** — If `DEBUG_SERIAL` is `false`, no debug code is included
2. **printf-style formatting** — `debugPrintf` supports format strings like `"Value: %d"`
3. **Single point of control** — Easy to change how/where debug output goes

### Usage Examples

```cpp
debugPrint("Simple message");
debugPrintf("Image size: %lu bytes", imageSize);
debugPrintf("VID: 0x%02X, PID: 0x%02X", vid, pid);
```

---

## 🎯 Summary

The firmware:
1. **Initializes** serial, memory, button, WiFi, and camera in `setup()`
2. **Continuously checks** for button press in `loop()`
3. **Captures images** when button is held (max 2/second)
4. **Sends images** via HTTP POST to the Raspberry Pi
5. **Reports status** via serial debug output

Total lines of code: ~430 lines for a complete image capture and transmission system!

