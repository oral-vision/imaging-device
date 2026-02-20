/**
 * Oral Cancer Detection Camera
 * 
 * XIAO ESP32-C6 firmware for capturing images with ArduCAM OV5642
 * and sending them to a Raspberry Pi 5 server for ML processing.
 * 
 * Supports two modes:
 * - WiFi Mode: Send images to RPi5 server via HTTP POST
 * - USB Debug Mode: Send images over serial to local computer
 * 
 * Hardware:
 * - Seeed XIAO ESP32-C6
 * - ArduCAM OV5642 5MP Camera
 * - Momentary Push Button
 */

#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
// Include WiFi/HTTPClient before ArduCAM so C++ stdlib headers (e.g. <memory>) are
// processed without ArduCAM's swap(type,i,j) macro, which conflicts with std::swap.
#if !USB_DEBUG_MODE
#include <WiFi.h>
#include <HTTPClient.h>
#endif
#include <ArduCAM.h>
#undef swap  // ArduCAM defines swap(type,i,j); restore normal swap for rest of TU
#include "memorysaver.h"
#include "config.h"

// ============================================
// Base64 Encoding (for USB debug mode)
// ============================================
#if USB_DEBUG_MODE
static const char base64_chars[] = 
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

void base64_encode_chunk(uint8_t* input, int len, char* output) {
    int i = 0, j = 0;
    uint8_t char_array_3[3];
    uint8_t char_array_4[4];
    int output_idx = 0;
    
    while (len--) {
        char_array_3[i++] = *(input++);
        if (i == 3) {
            char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
            char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
            char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
            char_array_4[3] = char_array_3[2] & 0x3f;
            
            for (i = 0; i < 4; i++)
                output[output_idx++] = base64_chars[char_array_4[i]];
            i = 0;
        }
    }
    
    if (i) {
        for (j = i; j < 3; j++)
            char_array_3[j] = '\0';
        
        char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
        char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
        char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
        
        for (j = 0; j < i + 1; j++)
            output[output_idx++] = base64_chars[char_array_4[j]];
        
        while (i++ < 3)
            output[output_idx++] = '=';
    }
    
    output[output_idx] = '\0';
}
#endif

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

#if USB_DEBUG_MODE
// Track button state for stream-on-hold, capture-on-release behavior
bool wasButtonHeld = false;
uint32_t lastImageSize = 0;  // Size of last captured image for final capture
#endif

#if !USB_DEBUG_MODE
bool wifiConnected = false;
unsigned long lastDebugStatusTime = 0;  // For periodic status when DEBUG_SERIAL
#endif

// Image buffer
#define MAX_IMAGE_SIZE 150000  // 150KB max for JPEG
uint8_t* imageBuffer = nullptr;

// ============================================
// Function Prototypes
// ============================================
#if !USB_DEBUG_MODE
void setupWiFi();
bool sendImageToServer(uint8_t* data, uint32_t size);
#else
bool sendFrameOverUSB(uint8_t* data, uint32_t size);    // For streaming preview
bool sendCaptureOverUSB(uint8_t* data, uint32_t size);  // For final capture
#endif

void setupCamera();
void setupButton();
bool isButtonHeld();
bool captureImage(uint32_t* imageSize);
void debugPrint(const char* message);
void debugPrintf(const char* format, ...);

// ============================================
// Setup
// ============================================
void setup() {
    // Initialize serial
    Serial.begin(SERIAL_BAUD_RATE);
    unsigned long serialWaitStart = millis();
    while (!Serial && millis() - serialWaitStart < 3000) {}  // Wait up to 3s for USB
    delay(500);
    #if DEBUG_SERIAL
    if (Serial) {
        Serial.println("[DBG] Serial ready (USB connected)");
    }
    // If Serial is false here, USB likely not connected; debug logs will be dropped.
    #endif

    #if USB_DEBUG_MODE
    Serial.println("\n\n=================================");
    Serial.println("Oral Cancer Detection Camera");
    Serial.println("*** USB DEBUG MODE ***");
    Serial.println("=================================\n");
    #else
    debugPrint("\n\n=================================");
    debugPrint("Oral Cancer Detection Camera");
    debugPrint("*** WiFi Mode ***");
    debugPrint("=================================\n");
    #endif

    // Allocate image buffer
    imageBuffer = (uint8_t*)malloc(MAX_IMAGE_SIZE);
    if (imageBuffer == nullptr) {
        debugPrint("ERROR: Failed to allocate image buffer!");
        while (1) delay(1000);
    }
    debugPrint("Image buffer allocated successfully");

    // Initialize components
    setupButton();
    
    #if !USB_DEBUG_MODE
    setupWiFi();
    #else
    debugPrint("WiFi disabled in USB debug mode");
    #endif
    
    setupCamera();

    debugPrint("\n--- System Ready ---");
    #if USB_DEBUG_MODE
    debugPrint("Hold button to stream, release to capture\n");
    Serial.println("Waiting for USB receiver...");
    Serial.println("Run: python tools/usb_receiver.py --port COMx");
    Serial.println("Then open http://localhost:8080 in your browser");
    #else
    debugPrint("Hold button to capture and send images\n");
    #endif
}

// ============================================
// Main Loop
// ============================================
void loop() {
    bool buttonHeld = isButtonHeld();
    
    #if USB_DEBUG_MODE
    // USB Debug Mode: Stream while held, capture on release
    if (buttonHeld) {
        // Button is being held - stream frames for preview
        unsigned long currentTime = millis();
        if (currentTime - lastCaptureTime >= CAPTURE_INTERVAL_MS) {
            lastCaptureTime = currentTime;
            
            // Capture frame for streaming
            uint32_t imageSize = 0;
            if (captureImage(&imageSize)) {
                lastImageSize = imageSize;  // Remember size for potential capture
                sendFrameOverUSB(imageBuffer, imageSize);
            }
        }
        wasButtonHeld = true;
    } else if (wasButtonHeld) {
        // Button was just released - capture the final image
        wasButtonHeld = false;
        captureSequence++;
        
        debugPrintf("\n[Capture #%lu] Button released - saving image", captureSequence);
        
        // Capture final image
        uint32_t imageSize = 0;
        if (captureImage(&imageSize)) {
            debugPrintf("Final image captured: %lu bytes", imageSize);
            if (sendCaptureOverUSB(imageBuffer, imageSize)) {
                debugPrint("Image captured and sent!");
            } else {
                debugPrint("Failed to send captured image");
            }
        } else {
            debugPrint("Failed to capture final image");
        }
    }
    #else
    // WiFi Mode: capture while button held, send to server
    #if DEBUG_SERIAL && (DEBUG_STATUS_INTERVAL_MS > 0)
    unsigned long now = millis();
    if (now - lastDebugStatusTime >= DEBUG_STATUS_INTERVAL_MS) {
        lastDebugStatusTime = now;
        int ws = (int)WiFi.status();
        const char* wsStr = (ws == WL_CONNECTED) ? "connected" : (ws == WL_IDLE_STATUS) ? "idle" : (ws == WL_NO_SSID_AVAIL) ? "no_ssid" : (ws == WL_CONNECT_FAILED) ? "failed" : (ws == WL_CONNECTION_LOST) ? "lost" : "other";
        debugPrintf("[DBG] Status: WiFi=%s(%d) lastCap#=%lu", wsStr, ws, captureSequence);
    }
    #endif
    if (buttonHeld) {
        unsigned long currentTime = millis();
        if (currentTime - lastCaptureTime >= CAPTURE_INTERVAL_MS) {
            lastCaptureTime = currentTime;
            captureSequence++;
            debugPrintf("\n[DBG] Button held - capture #%lu (WiFi=%s)", captureSequence, wifiConnected ? "OK" : "NO");
            debugPrintf("[Capture #%lu]", captureSequence);

            uint32_t imageSize = 0;
            if (captureImage(&imageSize)) {
                debugPrintf("Image captured: %lu bytes", imageSize);
                debugPrintf("[DBG] Sending to server...");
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
    #endif
    
    // Small delay to prevent watchdog issues
    delay(10);
}

// ============================================
// WiFi Setup (only in WiFi mode)
// ============================================
#if !USB_DEBUG_MODE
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
        debugPrintf("[DBG] Server URL: http://%s:%d%s", SERVER_IP, SERVER_PORT, UPLOAD_ENDPOINT);
    } else {
        debugPrint("\nWiFi connection failed!");
        debugPrintf("[DBG] WiFi.status()=%d (see WL_* in WiFi library)", (int)WiFi.status());
        debugPrint("System will continue but cannot send images.");
    }
}
#endif

// ============================================
// Camera Setup
// ============================================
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

// ============================================
// Button Setup
// ============================================
void setupButton() {
    debugPrint("Initializing button...");
    
    // Configure button pin with internal pull-up
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    
    debugPrintf("Button configured on GPIO%d", BUTTON_PIN);
}

// ============================================
// Button State Check (with debouncing)
// ============================================
bool isButtonHeld() {
    static bool lastButtonState = HIGH;
    static bool stableState = HIGH;
    
    bool currentState = digitalRead(BUTTON_PIN);
    
    // Check if state changed
    if (currentState != lastButtonState) {
        lastDebounceTime = millis();
    }
    lastButtonState = currentState;
    
    // If enough time has passed, update stable state
    if ((millis() - lastDebounceTime) > DEBOUNCE_DELAY_MS) {
        stableState = currentState;
    }
    
    // Button is held when stable state is LOW (active low with pull-up)
    return (stableState == LOW);
}

// ============================================
// Capture Image from Camera
// ============================================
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
        
        // Prevent buffer overflow
        if (i >= MAX_IMAGE_SIZE - 1) {
            break;
        }
    }
    
    myCAM.CS_HIGH();
    myCAM.clear_fifo_flag();
    
    *imageSize = i;
    return (i > 0);
}

// ============================================
// Send Frame Over USB Serial (streaming preview)
// ============================================
#if USB_DEBUG_MODE
bool sendFrameOverUSB(uint8_t* data, uint32_t size) {
    // Protocol for streaming frames:
    // <FRAME:size>
    // base64 encoded data in chunks
    // <FRAME_END>
    
    // Send start marker with size
    Serial.print("<FRAME:");
    Serial.print(size);
    Serial.println(">");
    
    // Encode and send in chunks to avoid memory issues
    const int CHUNK_SIZE = 57;  // 57 bytes -> 76 base64 chars (standard line length)
    char base64_chunk[80];      // Buffer for encoded chunk
    
    uint32_t offset = 0;
    while (offset < size) {
        int chunk_len = min((uint32_t)CHUNK_SIZE, size - offset);
        base64_encode_chunk(data + offset, chunk_len, base64_chunk);
        Serial.println(base64_chunk);
        offset += chunk_len;
        
        // Small delay to prevent serial buffer overflow
        if (offset % (CHUNK_SIZE * 10) == 0) {
            delay(1);
        }
    }
    
    // Send end marker
    Serial.println("<FRAME_END>");
    Serial.flush();
    
    return true;
}

// ============================================
// Send Capture Over USB Serial (final image to save)
// ============================================
bool sendCaptureOverUSB(uint8_t* data, uint32_t size) {
    // Protocol for final capture:
    // <CAPTURE:size>
    // base64 encoded data in chunks
    // <CAPTURE_END>
    
    // Send start marker with size
    Serial.print("<CAPTURE:");
    Serial.print(size);
    Serial.println(">");
    
    // Encode and send in chunks to avoid memory issues
    const int CHUNK_SIZE = 57;  // 57 bytes -> 76 base64 chars (standard line length)
    char base64_chunk[80];      // Buffer for encoded chunk
    
    uint32_t offset = 0;
    while (offset < size) {
        int chunk_len = min((uint32_t)CHUNK_SIZE, size - offset);
        base64_encode_chunk(data + offset, chunk_len, base64_chunk);
        Serial.println(base64_chunk);
        offset += chunk_len;
        
        // Small delay to prevent serial buffer overflow
        if (offset % (CHUNK_SIZE * 10) == 0) {
            delay(1);
        }
    }
    
    // Send end marker
    Serial.println("<CAPTURE_END>");
    Serial.flush();
    
    return true;
}
#endif

// ============================================
// Send Image to Server via HTTP POST (WiFi mode)
// ============================================
#if !USB_DEBUG_MODE
bool sendImageToServer(uint8_t* data, uint32_t size) {
    int wifistat = (int)WiFi.status();
    debugPrintf("[DBG] sendImageToServer: size=%lu wifiConnected=%d WiFi.status()=%d", (unsigned long)size, (int)wifiConnected, wifistat);
    if (!wifiConnected || WiFi.status() != WL_CONNECTED) {
        debugPrint("WiFi not connected!");
        debugPrintf("[DBG] WL_CONNECTED=3; other: WL_IDLE=0 WL_NO_SSID_AVAIL=1 WL_SCAN=2 WL_CONNECT_FAILED=4 WL_CONNECTION_LOST=6");
        return false;
    }

    HTTPClient http;

    // Build URL
    String url = String("http://") + SERVER_IP + ":" + SERVER_PORT + UPLOAD_ENDPOINT;
    debugPrintf("Sending to: %s", url.c_str());
    
    http.begin(url);
    http.setTimeout(10000); // 10 second timeout
    
    // Create multipart form data
    String boundary = "----ESP32CamBoundary";
    String contentType = "multipart/form-data; boundary=" + boundary;
    
    // Build the multipart body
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
        bool ok = (httpResponseCode == 200 || httpResponseCode == 201);
        if (!ok) debugPrintf("[DBG] HTTP not 200/201 - check server");
        return ok;
    } else {
        debugPrintf("HTTP Error: %s", http.errorToString(httpResponseCode).c_str());
        debugPrintf("[DBG] Check: server reachable? Same network? Firewall?");
        http.end();
        return false;
    }
}
#endif

// ============================================
// Debug Print Functions
// ============================================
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
