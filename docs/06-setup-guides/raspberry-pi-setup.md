# 🍓 Raspberry Pi Setup Guide

This guide walks you through setting up the Raspberry Pi 5 as the image server.

---

## 📋 What You'll Do

1. Install Raspberry Pi OS
2. Configure WiFi Access Point
3. Install Python dependencies
4. Run the Flask server
5. (Optional) Auto-start on boot

---

## 📥 Step 1: Install Raspberry Pi OS

### What You Need

- Raspberry Pi 5
- MicroSD card (32GB+ recommended)
- USB-C power supply (27W recommended)
- Computer with SD card reader

### Download Raspberry Pi Imager

1. Go to: https://www.raspberrypi.com/software/
2. Download Raspberry Pi Imager for your OS
3. Install and open it

### Flash the OS

1. Click "CHOOSE DEVICE" → Raspberry Pi 5
2. Click "CHOOSE OS" → Raspberry Pi OS (64-bit)
3. Click "CHOOSE STORAGE" → Your SD card
4. Click the ⚙️ (gear) icon for settings:

   ```
   ┌─────────────────────────────────────────────┐
   │          Advanced Options                    │
   ├─────────────────────────────────────────────┤
   │  ☑ Set hostname: oralvision                 │
   │  ☑ Enable SSH: Use password authentication  │
   │  ☑ Set username and password                │
   │     Username: pi                            │
   │     Password: [your-password]               │
   │  ☑ Configure wireless LAN (optional)        │
   │  ☑ Set locale settings                      │
   └─────────────────────────────────────────────┘
   ```

5. Click "SAVE" then "WRITE"
6. Wait for flashing to complete

### First Boot

1. Insert SD card into Pi
2. Connect power
3. Wait 2-3 minutes for first boot
4. Connect via SSH or with monitor/keyboard

---

## 🔌 Step 2: Connect to Pi

### Option A: SSH (Recommended)

If your Pi is on your network:

```bash
ssh pi@oralvision.local
# or
ssh pi@<ip-address>
```

### Option B: Direct Connection

Connect monitor and keyboard to Pi.

---

## 📂 Step 3: Copy Server Files

### From Your Computer

Copy the `server` folder to the Pi:

**Using SCP:**
```bash
scp -r server/ pi@oralvision.local:~/
```

**Using SFTP (FileZilla, WinSCP):**
1. Connect to `pi@oralvision.local`
2. Navigate to `/home/pi/`
3. Upload the `server` folder

### Verify Files

On the Pi:
```bash
cd ~/server
ls -la
```

You should see:
```
app.py
requirements.txt
setup_ap.sh
stop_ap.sh
captures/
```

---

## 📡 Step 4: Set Up WiFi Access Point

The Pi will create its own WiFi network that the ESP32 connects to.

### Run Setup Script

```bash
cd ~/server
sudo bash setup_ap.sh
```

### What It Does

```
============================================
  Raspberry Pi 5 Access Point Setup
============================================

AP Settings:
  SSID: OralVisionAP
  Password: oralvision2026
  IP Address: 192.168.4.1

[1/4] Stopping any existing AP configuration...
[2/4] Creating WiFi Access Point...
[3/4] Activating Access Point...
[4/4] Verifying configuration...

============================================
  Access Point Setup Complete!
============================================
```

### Verify Access Point

Check it's running:
```bash
nmcli connection show --active
```

Should show "OralVisionAP" in the list.

### Test Connection

On your phone or laptop:
1. Open WiFi settings
2. Look for "OralVisionAP"
3. Connect with password "oralvision2026"

---

## 📦 Step 5: Install Python Dependencies

### Install pip (if needed)

```bash
sudo apt update
sudo apt install python3-pip
```

### Install Dependencies

```bash
cd ~/server
pip install -r requirements.txt
```

Or with `--break-system-packages` if needed:
```bash
pip install -r requirements.txt --break-system-packages
```

### Verify Installation

```bash
python3 -c "import flask; print(flask.__version__)"
```

Should print a version number like `2.3.2`.

---

## 🚀 Step 6: Run the Server

### Start Manually

```bash
cd ~/server
python3 app.py
```

### What You'll See

```
============================================================
  Oral Cancer Detection - Image Receiver Server
============================================================

Captures will be saved to: /home/pi/server/captures

Endpoints:
  GET  /          - Health check
  POST /upload    - Upload image (multipart/form-data)
  GET  /captures  - List captured images
  POST /clear     - Clear all captures

============================================================

 * Running on all addresses (0.0.0.0)
 * Running on http://127.0.0.1:5000
 * Running on http://192.168.4.1:5000
```

### Test the Server

From another terminal (or your computer on the same network):
```bash
curl http://192.168.4.1:5000/
```

Should return:
```json
{"status":"running","service":"Oral Cancer Detection..."}
```

---

## ⚡ Step 7: Auto-Start on Boot (Optional)

Make the server start automatically when Pi boots.

### Create Service File

```bash
sudo nano /etc/systemd/system/oralvision.service
```

Paste this content:

```ini
[Unit]
Description=Oral Vision Camera Server
After=network.target

[Service]
User=pi
WorkingDirectory=/home/pi/server
ExecStart=/usr/bin/python3 /home/pi/server/app.py
Restart=always
RestartSec=10

[Install]
WantedBy=multi-user.target
```

Save: `Ctrl+O`, Enter, `Ctrl+X`

### Enable Service

```bash
sudo systemctl daemon-reload
sudo systemctl enable oralvision
sudo systemctl start oralvision
```

### Check Status

```bash
sudo systemctl status oralvision
```

Should show "active (running)".

### View Logs

```bash
sudo journalctl -u oralvision -f
```

---

## 🔧 Managing the System

### Start/Stop Access Point

```bash
# Start
sudo nmcli connection up OralVisionAP

# Stop
sudo nmcli connection down OralVisionAP
# or
bash ~/server/stop_ap.sh
```

### Start/Stop Server

```bash
# If using systemd service
sudo systemctl start oralvision
sudo systemctl stop oralvision
sudo systemctl restart oralvision

# If running manually, just Ctrl+C to stop
```

### View Connected Devices

```bash
arp -a
```

### Check Captured Images

```bash
ls -la ~/server/captures/
```

---

## ❌ Common Issues

### "AP not starting"

```bash
# Check if WiFi is blocked
rfkill list

# Unblock if needed
sudo rfkill unblock wifi

# Check interface
nmcli device status
```

### "Server won't start"

```bash
# Check for port in use
sudo lsof -i :5000

# Kill if needed
sudo kill -9 <PID>
```

### "ESP32 can't connect"

1. Verify AP is running: `nmcli connection show --active`
2. Check SSID matches exactly in config.h
3. Check password matches exactly
4. Move devices closer together

### "Permission denied"

```bash
# Fix captures folder permissions
chmod 755 ~/server/captures
```

---

## 📋 Quick Reference

| Task | Command |
|------|---------|
| Start AP | `sudo nmcli connection up OralVisionAP` |
| Stop AP | `sudo nmcli connection down OralVisionAP` |
| Start server | `python3 ~/server/app.py` |
| Check service | `sudo systemctl status oralvision` |
| View server logs | `sudo journalctl -u oralvision -f` |
| List captures | `ls ~/server/captures/` |
| Clear captures | `rm ~/server/captures/*` |
| Check AP clients | `arp -a` |

---

## 📚 Next Steps

Your Raspberry Pi is ready! Continue to:
→ **[Quick Start](../07-using-the-system/quick-start.md)** — Test the complete system
→ **[Daily Operation](../07-using-the-system/daily-operation.md)** — Regular use guide

