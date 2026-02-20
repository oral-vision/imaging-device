#ifndef CONFIG_H
#define CONFIG_H

// ============================================
// Operation Mode
// ============================================
// Set to true for USB debug mode (send images over serial to computer)
// Set to false for WiFi mode (send images to RPi5 server)
#define USB_DEBUG_MODE true

// ============================================
// WiFi Configuration (only used when USB_DEBUG_MODE is false)
// Connect to Raspberry Pi 5 Access Point
// ============================================
#define WIFI_SSID "SpectrumSetup-1D"
#define WIFI_PASSWORD "eaglemobile629"

// ============================================
// Server Configuration (Raspberry Pi 5)
// The RPi5 acts as both the WiFi AP and the server
// ============================================
#define SERVER_IP "192.168.1.179"  // RPi5 Access Point IP (fixed)
#define SERVER_PORT 5000
#define UPLOAD_ENDPOINT "/upload"

// ============================================
// Camera Configuration
// ============================================
// Image resolution options:
// OV5642_320x240, OV5642_640x480, OV5642_1280x960, OV5642_1600x1200, OV5642_2048x1536, OV5642_2592x1944
#define CAMERA_RESOLUTION OV5642_640x480

// JPEG quality (0-100, higher = better quality, larger file)
#define JPEG_QUALITY 80

// ============================================
// Button Configuration
// ============================================
#define BUTTON_PIN 0          // GPIO0 (D0 on XIAO ESP32-C6)
#define DEBOUNCE_DELAY_MS 50  // Debounce time in milliseconds

// ============================================
// Capture Configuration
// ============================================
#define CAPTURE_INTERVAL_MS 500  // Time between captures while button held (milliseconds)

// ============================================
// Camera Pin Configuration (SPI + I2C)
// XIAO ESP32-C6 Pinout:
//   D0=GPIO0, D1=GPIO1, D2=GPIO2, D3=GPIO21, D4=GPIO22, D5=GPIO23
//   D6=GPIO16(TX), D7=GPIO17(RX), D8=GPIO19(SCK), D9=GPIO20(MISO), D10=GPIO18(MOSI)
// ============================================
#define CAM_CS_PIN 21     // GPIO21 (D3) - SPI Chip Select
#define CAM_MOSI_PIN 18   // GPIO18 (D10) - SPI MOSI
#define CAM_MISO_PIN 20   // GPIO20 (D9) - SPI MISO
#define CAM_SCK_PIN 19    // GPIO19 (D8) - SPI Clock
#define CAM_SDA_PIN 22    // GPIO22 (D4) - I2C Data
#define CAM_SCL_PIN 23    // GPIO23 (D5) - I2C Clock

// ============================================
// Debug Configuration
// ============================================
#define DEBUG_SERIAL true
#define SERIAL_BAUD_RATE 115200
// How often to print status line when idle (ms); 0 = disable
#define DEBUG_STATUS_INTERVAL_MS 10000

#endif // CONFIG_H

