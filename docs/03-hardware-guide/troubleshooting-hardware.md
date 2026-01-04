# 🔧 Troubleshooting Hardware

This guide helps you diagnose and fix common hardware issues.

---

## 🔍 Quick Diagnostic Checklist

Before diving into specific issues, run through this checklist:

```
□ Is the ESP32-C6 powered? (Check power LED)
□ Is USB cable a data cable? (Not charge-only)
□ Are all wires firmly connected?
□ Is the camera at 3.3V (not 5V)?
□ Does Serial Monitor show any output?
□ Is baud rate set to 115200?
```

---

## ❌ Problem: "SPI interface error!"

### Symptom

Serial Monitor shows:
```
Initializing camera...
I2C initialized
SPI initialized
SPI interface error! Retrying...
SPI interface error! Retrying...
```

### Cause

The ESP32 cannot communicate with the camera over SPI.

### Solutions

**1. Check SPI Wiring**

Verify these connections:

| ESP32 Pin | Camera Pin |
|-----------|------------|
| D3 (GPIO21) | CS |
| D10 (GPIO18) | MOSI |
| D9 (GPIO20) | MISO |
| D8 (GPIO19) | SCK |

**2. Check for Loose Wires**

- Push each wire firmly into the breadboard
- Try different breadboard rows
- Wiggle wires while watching Serial Monitor

**3. Check Power**

- Ensure camera has 3.3V power (not 5V)
- Verify GND is connected
- Try a different USB cable/port

**4. Test SPI Pins with Multimeter**

- Set multimeter to continuity mode
- Test from ESP32 pin to camera pin
- Should beep when connected

---

## ❌ Problem: "Camera not detected!"

### Symptom

Serial Monitor shows:
```
SPI interface OK
Camera not detected! VID: 0x00, PID: 0x00
```
or
```
Camera not detected! VID: 0xFF, PID: 0xFF
```

### Cause

SPI works, but the ESP32 can't read the camera's ID registers over I2C.

### Solutions

**1. Check I2C Wiring**

Verify these connections:

| ESP32 Pin | Camera Pin |
|-----------|------------|
| D4 (GPIO22) | SDA |
| D5 (GPIO23) | SCL |

**2. Check Power Supply**

I2C issues often indicate power problems:
- Camera needs stable 3.3V
- Try a powered USB hub
- Check for voltage drop (measure with multimeter)

**3. Reset Everything**

- Disconnect USB
- Wait 10 seconds
- Reconnect and try again

**4. Check memorysaver.h**

Ensure the correct camera is defined:
```cpp
#define OV5642_CAM
#define OV5642_MINI_5MP
```

---

## ❌ Problem: VID/PID Shows Wrong Values

### Symptom

```
Camera not detected! VID: 0x56, PID: 0x40
```

(VID is 0x56 but PID is not 0x42)

### Cause

You might have a different camera variant or clone.

### Solutions

**1. Check Camera Model**

The OV5642 should report:
- VID: 0x56
- PID: 0x42

If different, you might have:
- OV5640 (different chip)
- Clone/knockoff camera
- Different camera entirely

**2. Try Different memorysaver.h Settings**

For OV5640:
```cpp
//#define OV5642_CAM
#define OV5640_CAM
```

---

## ❌ Problem: Camera Gets Very Hot

### Symptom

Camera module becomes hot to touch within seconds.

### Cause

**DANGER: Usually means wrong voltage or reversed polarity!**

### Immediate Action

1. **DISCONNECT POWER IMMEDIATELY**
2. Let camera cool down
3. Do not reconnect until you've verified wiring

### Solutions

**1. Check Voltage**

- Camera MUST use 3.3V, NOT 5V
- Verify wire goes to "3V3" not "5V" on ESP32

**2. Check Polarity**

- VCC must go to 3V3
- GND must go to GND
- If reversed, camera may be damaged

**3. Check for Shorts**

- No exposed wires touching each other
- No solder bridges
- No metal contact with camera PCB

---

## ❌ Problem: Button Doesn't Work

### Symptom

Serial Monitor shows "System Ready" but pressing button does nothing.

### Solutions

**1. Verify Button Wiring**

```
Button Leg 1 → D0 (GPIO0)
Button Leg 2 → GND
```

**2. Test with Serial Monitor**

Add temporary debug code:
```cpp
void loop() {
    Serial.println(digitalRead(BUTTON_PIN));
    delay(100);
}
```

- Should print 1 when not pressed
- Should print 0 when pressed

**3. Test Button Itself**

- Use multimeter continuity mode
- Should beep when button is pressed
- No beep when released

**4. Check for Button Bounce Issues**

If button triggers multiple times, increase debounce:
```cpp
#define DEBOUNCE_DELAY_MS 100  // Try higher value
```

---

## ❌ Problem: "WiFi connection failed!"

### Symptom

```
Connecting to WiFi...
SSID: OralVisionAP
..............................
WiFi connection failed!
```

### Cause

This is a software/network issue, not hardware. But check:

### Solutions

**1. Verify Access Point is Running**

On Raspberry Pi:
```bash
nmcli connection show --active
```

Should show "OralVisionAP".

**2. Check Signal Strength**

Move ESP32 closer to Raspberry Pi (within a few meters).

**3. Verify Credentials**

In `config.h`, check:
```cpp
#define WIFI_SSID "OralVisionAP"      // Exact match
#define WIFI_PASSWORD "oralvision2026" // Exact match
```

---

## ❌ Problem: "Failed to allocate image buffer!"

### Symptom

```
Oral Cancer Detection Camera
=================================

ERROR: Failed to allocate image buffer!
```

And the program halts.

### Cause

ESP32 ran out of RAM.

### Solutions

**1. Check for Memory Leaks**

If this happens after running for a while, there may be a memory leak in custom code.

**2. Reduce Buffer Size**

In `main.cpp`:
```cpp
#define MAX_IMAGE_SIZE 100000  // Try smaller (100KB)
```

**3. Lower Resolution**

In `config.h`:
```cpp
#define CAMERA_RESOLUTION OV5642_320x240  // Smaller images
```

---

## ❌ Problem: Blurry Images

### Cause

Usually a focus issue with the camera lens.

### Solutions

**1. Adjust Focus Ring**

The ArduCAM lens can be rotated to adjust focus:
- Gently rotate the lens clockwise/counterclockwise
- Test at your typical capture distance
- Takes patience to find the sweet spot

**2. Clean the Lens**

- Use a soft, lint-free cloth
- No harsh chemicals
- Dust and fingerprints cause blur

**3. Stabilize the Camera**

- Mount camera firmly
- Avoid movement during capture
- Consider a short capture interval

---

## ❌ Problem: Intermittent Failures

### Symptom

System works sometimes, fails randomly.

### Solutions

**1. Check All Connections**

Loose wires are the #1 cause:
- Push wires firmly
- Check for corrosion
- Consider soldering

**2. Check Power Supply**

Inadequate power causes random behavior:
- Use a quality USB cable
- Try a powered USB hub
- Measure voltage with multimeter

**3. Check for Interference**

- Keep WiFi antenna clear
- Move away from other electronics
- Check for metal obstructions

**4. Check Temperature**

Overheating causes failures:
- Ensure adequate ventilation
- Don't enclose without cooling
- Check ESP32 and camera temperature

---

## 🛠️ Using a Multimeter

A multimeter is invaluable for hardware debugging.

### Continuity Test

1. Set multimeter to continuity mode (speaker icon)
2. Touch one probe to ESP32 pin
3. Touch other probe to camera pin
4. Beep = connected, no beep = not connected

### Voltage Test

1. Set multimeter to DC Voltage (V with straight line)
2. Black probe to GND
3. Red probe to pin being tested
4. Should read ~3.3V for power pins

### Connection Test Table

| Test | Expected |
|------|----------|
| 3V3 to VCC | ~3.3V |
| GND to GND | Continuity |
| D3 to CS | Continuity |
| D4 to SDA | Continuity |
| D5 to SCL | Continuity |
| D8 to SCK | Continuity |
| D9 to MISO | Continuity |
| D10 to MOSI | Continuity |

---

## 📋 Diagnostic Serial Output Reference

### Successful Startup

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

### With Issues

| Message | Meaning | Check |
|---------|---------|-------|
| "SPI interface error!" | SPI wiring problem | CS, MOSI, MISO, SCK wires |
| "Camera not detected!" | I2C issue or power | SDA, SCL, VCC, GND |
| "WiFi connection failed!" | Network issue | AP running, credentials |
| "Capture timeout!" | Camera not responding | All connections, power |
| "Image too large!" | Resolution too high | Lower camera resolution |
| "Failed to allocate" | Out of memory | Reduce buffer size |

---

## 📚 Still Stuck?

If you've tried everything:

1. **Take photos of your wiring** — Fresh eyes often spot issues
2. **Try different components** — Swap wires, try different breadboard rows
3. **Check for damage** — Look for burn marks, bent pins
4. **Search online** — Others may have had the same issue
5. **Ask for help** — Describe what you've tried

