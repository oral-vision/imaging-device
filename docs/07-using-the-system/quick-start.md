# 🚀 Quick Start Guide

Get the system running in 10 minutes (assuming setup is complete).

---

## ✅ Prerequisites Checklist

Before starting, verify:

```
□ Hardware wired correctly
□ ESP32 firmware uploaded
□ Raspberry Pi has server files
□ Access point configured
```

---

## 🏃 Step 1: Start Raspberry Pi (2 minutes)

### Power On

1. Connect power to Raspberry Pi
2. Wait 1-2 minutes for boot

### Verify Access Point

On your phone or laptop:
1. Open WiFi settings
2. Look for "**OralVisionAP**"
3. You should see it (don't need to connect)

### Start Server (if not auto-starting)

SSH into Pi:
```bash
ssh pi@192.168.4.1
# or
ssh pi@oralvision.local
```

Start server:
```bash
cd ~/server
python3 app.py
```

---

## 🔌 Step 2: Power ESP32 (1 minute)

### Connect Power

1. Plug USB cable into ESP32-C6
2. Connect to:
   - Computer USB port, OR
   - USB power adapter

### Watch for LED

The power LED on the ESP32 should light up.

---

## 📺 Step 3: Verify Connection (2 minutes)

### Option A: Serial Monitor

If connected to computer:
1. Open VS Code with project
2. Click Serial Monitor icon
3. Set baud rate to 115200

### Expected Output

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
...
Camera initialized successfully!

--- System Ready ---
Hold button to capture and send images
```

### Troubleshooting

| Message | Issue | Fix |
|---------|-------|-----|
| `WiFi connection failed!` | Can't find AP | Check Pi is on, AP running |
| `SPI interface error!` | Camera wiring | Check SPI connections |
| `Camera not detected!` | I2C wiring | Check I2C connections |

---

## 📷 Step 4: Capture Your First Image (1 minute)

### Press the Button

1. Point camera at something
2. **Press and hold** the button
3. Watch Serial Monitor or Pi terminal

### Serial Monitor Output

```
[Capture #1]
FIFO length: 45678 bytes
Image captured: 45678 bytes
Sending to: http://192.168.4.1:5000/upload
HTTP Response: 200
Server response: {"success": true, "filename": "capture_20260103_140522.jpg"}
Image sent successfully!
```

### Pi Server Output

```
==================================================
[2026-01-03 14:05:22] Image upload received
Image saved: capture_20260103_140522_123456.jpg
File size: 45678 bytes
Path: /home/pi/server/captures/capture_20260103_140522_123456.jpg
```

---

## ✅ Step 5: Verify Image Saved (1 minute)

### On Raspberry Pi

```bash
ls ~/server/captures/
```

You should see:
```
capture_20260103_140522_123456.jpg
```

### View Image

Copy to your computer:
```bash
scp pi@192.168.4.1:~/server/captures/*.jpg ./
```

Or use the API:
```bash
curl http://192.168.4.1:5000/captures
```

---

## 🎉 Success!

If you got here, the system is working!

```
┌─────────────────────────────────────────────────────────────┐
│                    ✓ SYSTEM OPERATIONAL                      │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│   [ESP32 + Camera]  ────WiFi────▶  [Raspberry Pi]           │
│        │                                │                    │
│    Button Press                    Images Saved              │
│        │                                │                    │
│        └────────── Working! ────────────┘                    │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

---

## 📸 Taking Multiple Images

While **holding** the button:
- Images are captured every 500ms (~2 per second)
- Each is automatically sent to the server
- Each gets a unique timestamp filename

**Release** the button to stop capturing.

---

## 🔄 Quick Troubleshooting

| Problem | Quick Fix |
|---------|-----------|
| No WiFi connection | Restart Pi, check AP |
| Camera errors | Check wiring, restart ESP32 |
| Server not responding | SSH to Pi, restart server |
| Images not saving | Check `captures/` permissions |
| Button not working | Check button wiring |

---

## 📚 Next Steps

- **[Daily Operation](daily-operation.md)** — Regular use guide
- **[Viewing Captured Images](viewing-captured-images.md)** — Managing images
- **[Troubleshooting](../08-appendices/troubleshooting-guide.md)** — Detailed problem solving

