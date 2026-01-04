# 🔧 Troubleshooting Guide

Comprehensive guide for diagnosing and fixing common issues.

---

## 🔍 Quick Diagnostic Flowchart

```
┌─────────────────────────────────────────────────────────────┐
│                  TROUBLESHOOTING FLOWCHART                   │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│   Start here: What's the symptom?                            │
│                                                              │
│   ┌──────────────────────────────────────────────────────┐  │
│   │ ESP32 won't power on                                 │  │
│   │ └──▶ Check USB cable, try different port            │  │
│   └──────────────────────────────────────────────────────┘  │
│                                                              │
│   ┌──────────────────────────────────────────────────────┐  │
│   │ ESP32 powers but no serial output                    │  │
│   │ └──▶ Check baud rate (115200), try reset button     │  │
│   └──────────────────────────────────────────────────────┘  │
│                                                              │
│   ┌──────────────────────────────────────────────────────┐  │
│   │ "SPI interface error"                                │  │
│   │ └──▶ Check SPI wiring (CS, MOSI, MISO, SCK)         │  │
│   └──────────────────────────────────────────────────────┘  │
│                                                              │
│   ┌──────────────────────────────────────────────────────┐  │
│   │ "Camera not detected"                                │  │
│   │ └──▶ Check I2C wiring (SDA, SCL) and power          │  │
│   └──────────────────────────────────────────────────────┘  │
│                                                              │
│   ┌──────────────────────────────────────────────────────┐  │
│   │ "WiFi connection failed"                             │  │
│   │ └──▶ Check AP is running, credentials match         │  │
│   └──────────────────────────────────────────────────────┘  │
│                                                              │
│   ┌──────────────────────────────────────────────────────┐  │
│   │ Images not saving                                    │  │
│   │ └──▶ Check server is running, HTTP response codes   │  │
│   └──────────────────────────────────────────────────────┘  │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

---

## 🔌 Hardware Issues

### Problem: ESP32 Won't Power On

**Symptoms:**
- No LED lights
- Computer doesn't recognize device

**Solutions:**

| Check | Action |
|-------|--------|
| USB Cable | Try a different cable (must be data cable, not charge-only) |
| USB Port | Try a different port on your computer |
| Power Source | Try a USB hub with external power |
| Board Damage | Inspect for burn marks or broken components |

---

### Problem: "SPI interface error!"

**Symptoms:**
```
SPI interface error! Retrying...
SPI interface error! Retrying...
```

**Cause:** ESP32 cannot communicate with camera over SPI.

**Solutions:**

1. **Verify SPI wiring:**
   | ESP32 | Camera |
   |-------|--------|
   | D3 (GPIO21) | CS |
   | D10 (GPIO18) | MOSI |
   | D9 (GPIO20) | MISO |
   | D8 (GPIO19) | SCK |

2. **Check for loose connections** — Push wires firmly

3. **Verify power:**
   - Camera VCC → 3V3 (NOT 5V)
   - Camera GND → GND

4. **Test with multimeter:**
   - Continuity from ESP32 pin to camera pin

---

### Problem: "Camera not detected!"

**Symptoms:**
```
Camera not detected! VID: 0x00, PID: 0x00
# or
Camera not detected! VID: 0xFF, PID: 0xFF
```

**Cause:** I2C communication failing.

**Solutions:**

1. **Verify I2C wiring:**
   | ESP32 | Camera |
   |-------|--------|
   | D4 (GPIO22) | SDA |
   | D5 (GPIO23) | SCL |

2. **Check power supply:**
   - Weak power causes I2C issues
   - Try powered USB hub

3. **Verify memorysaver.h:**
   ```cpp
   #define OV5642_CAM
   #define OV5642_MINI_5MP
   ```

4. **Reset and retry:**
   - Disconnect power for 10 seconds
   - Reconnect and try again

---

### Problem: Button Doesn't Work

**Symptoms:**
- Pressing button does nothing
- No capture messages in serial

**Solutions:**

1. **Verify wiring:**
   - Button leg 1 → D0 (GPIO0)
   - Button leg 2 → GND

2. **Test button with multimeter:**
   - Continuity mode
   - Should beep when pressed

3. **Check code pin assignment:**
   ```cpp
   #define BUTTON_PIN 0  // Must match wiring
   ```

4. **Test with debug code:**
   ```cpp
   void loop() {
       Serial.println(digitalRead(BUTTON_PIN));
       delay(100);
   }
   ```
   - Should print 1 (not pressed) or 0 (pressed)

---

## 📶 WiFi Issues

### Problem: "WiFi connection failed!"

**Symptoms:**
```
Connecting to WiFi...
SSID: OralVisionAP
..............................
WiFi connection failed!
```

**Solutions:**

1. **Verify AP is running:**
   ```bash
   # On Raspberry Pi
   nmcli connection show --active
   ```
   Should show "OralVisionAP"

2. **Check credentials match EXACTLY:**
   
   ESP32 `config.h`:
   ```cpp
   #define WIFI_SSID "OralVisionAP"
   #define WIFI_PASSWORD "oralvision2026"
   ```
   
   Pi `setup_ap.sh`:
   ```bash
   AP_SSID="OralVisionAP"
   AP_PASSWORD="oralvision2026"
   ```

3. **Move devices closer:**
   - ESP32 should be within a few meters of Pi
   - Check `WiFi.RSSI()` in serial output

4. **Restart Access Point:**
   ```bash
   sudo nmcli connection down OralVisionAP
   sudo nmcli connection up OralVisionAP
   ```

5. **Restart both devices**

---

### Problem: Access Point Not Starting

**Symptoms:**
- "OralVisionAP" doesn't appear in WiFi list
- setup_ap.sh fails

**Solutions:**

1. **Check if WiFi is blocked:**
   ```bash
   rfkill list
   ```
   If blocked:
   ```bash
   sudo rfkill unblock wifi
   ```

2. **Check interface exists:**
   ```bash
   nmcli device status
   ```
   Should show `wlan0` with state `connected` or `disconnected`

3. **Re-run setup:**
   ```bash
   sudo bash setup_ap.sh
   ```

4. **Check for conflicting connections:**
   ```bash
   nmcli connection show
   # Delete any conflicting WiFi connections
   sudo nmcli connection delete <name>
   ```

---

## 🖥️ Server Issues

### Problem: Server Won't Start

**Symptoms:**
- `python app.py` fails
- Port already in use errors

**Solutions:**

1. **Check Python installed:**
   ```bash
   python3 --version
   ```

2. **Check dependencies installed:**
   ```bash
   pip3 list | grep Flask
   ```
   If not:
   ```bash
   pip3 install -r requirements.txt
   ```

3. **Check port availability:**
   ```bash
   sudo lsof -i :5000
   ```
   If something is using it:
   ```bash
   sudo kill -9 <PID>
   ```

4. **Check service status:**
   ```bash
   sudo systemctl status oralvision
   ```

---

### Problem: Images Not Saving

**Symptoms:**
- ESP32 shows "Image sent successfully!"
- But no files in captures/

**Solutions:**

1. **Check captures folder exists:**
   ```bash
   ls -la ~/server/captures/
   ```
   If not:
   ```bash
   mkdir -p ~/server/captures
   ```

2. **Check permissions:**
   ```bash
   chmod 755 ~/server/captures
   ```

3. **Check server logs:**
   ```bash
   sudo journalctl -u oralvision -n 50
   ```

4. **Test upload manually:**
   ```bash
   curl -X POST -F "image=@test.jpg" http://192.168.4.1:5000/upload
   ```

---

### Problem: HTTP Errors

| Error Code | Meaning | Solution |
|------------|---------|----------|
| 400 | Bad request | Check image field name is "image" |
| 404 | Not found | Check URL path is correct |
| 413 | File too large | Reduce resolution |
| 500 | Server error | Check server logs |
| -1 | Connection failed | Server not running or IP wrong |

---

## 📷 Image Issues

### Problem: Blurry Images

**Solutions:**
1. Adjust camera focus ring (rotate gently)
2. Clean lens with soft cloth
3. Stabilize camera during capture
4. Ensure adequate lighting

### Problem: Images Too Large

**Solutions:**
1. Reduce resolution in `config.h`:
   ```cpp
   #define CAMERA_RESOLUTION OV5642_320x240
   ```
2. The 150KB buffer limits maximum size

### Problem: Capture Timeout

**Symptoms:**
```
Capture timeout!
```

**Solutions:**
1. Check camera power is stable
2. Reduce resolution
3. Check for loose SPI connections

---

## 🔄 Reset Procedures

### Reset ESP32

1. Press the RESET button on the board, OR
2. Disconnect and reconnect USB power

### Reset Raspberry Pi

```bash
# Soft reboot
sudo reboot

# If unresponsive, disconnect power
# Wait 10 seconds, reconnect
```

### Factory Reset Access Point

```bash
sudo nmcli connection delete OralVisionAP
sudo bash setup_ap.sh
```

### Re-flash ESP32 Firmware

1. Open project in VS Code
2. Click Upload button
3. If stuck, hold BOOT while pressing RESET
4. Try upload again

---

## 📋 Diagnostic Commands Cheat Sheet

### ESP32 (Serial Monitor)

Watch for these messages:
- "SPI interface OK" — SPI working
- "OV5642 detected" — Camera working
- "WiFi connected!" — Network working
- "HTTP Response: 200" — Server working

### Raspberry Pi

```bash
# Check AP status
nmcli connection show --active

# Check server status
sudo systemctl status oralvision

# Check connected devices
arp -a

# Check disk space
df -h

# View server logs
sudo journalctl -u oralvision -f

# Test server
curl http://localhost:5000/

# List captures
ls -la ~/server/captures/
```

---

## 📚 Still Need Help?

If you've tried everything:

1. **Document the issue:**
   - Exact error messages
   - What you've tried
   - Serial monitor output
   - Server logs

2. **Check all wiring** — Most issues are loose connections

3. **Try simpler configuration** — Lower resolution, move devices closer

4. **Search for your specific error message** — Others may have solved it

5. **Ask for help** — With detailed information about what you've tried

