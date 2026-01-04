# 📆 Daily Operation Guide

How to use the system day-to-day for capturing oral images.

---

## 🌅 Starting the System

### Step 1: Power On Raspberry Pi

1. Connect USB-C power to Raspberry Pi
2. Wait 1-2 minutes for full boot
3. Access Point starts automatically (if configured)

**Verify:** Look for "OralVisionAP" in WiFi networks nearby.

### Step 2: Start Server (if not auto-starting)

**If using systemd service:**
Server starts automatically. Check status:
```bash
ssh pi@192.168.4.1
sudo systemctl status oralvision
```

**If running manually:**
```bash
ssh pi@192.168.4.1
cd ~/server
python3 app.py
```

### Step 3: Power On ESP32

1. Connect USB power to ESP32
2. Wait ~5 seconds for WiFi connection
3. System is ready when "System Ready" appears (if monitoring serial)

**No computer needed** — ESP32 can run from any USB power source.

---

## 📷 Capturing Images

### Basic Operation

```
┌─────────────────────────────────────────────────────────────┐
│                    CAPTURE WORKFLOW                          │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│   1. Position camera at target area                          │
│                                                              │
│   2. PRESS and HOLD button                                   │
│      • First image captured immediately                      │
│      • Additional images every 500ms                         │
│      • ~2 images per second                                  │
│                                                              │
│   3. RELEASE button to stop                                  │
│                                                              │
│   4. Images are automatically:                               │
│      • Sent to Raspberry Pi                                  │
│      • Saved with timestamps                                 │
│      • Available for review                                  │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

### Tips for Good Images

| Tip | Why |
|-----|-----|
| Hold camera steady | Reduces blur |
| Ensure good lighting | Better image quality |
| Take multiple shots | Ensures good coverage |
| Keep lens clean | Prevents spots/blur |

---

## 📂 Managing Captured Images

### View Image List

**From command line:**
```bash
curl http://192.168.4.1:5000/captures
```

**On the Pi:**
```bash
ls -la ~/server/captures/
```

### Copy Images to Computer

**Using SCP:**
```bash
# Copy all images
scp pi@192.168.4.1:~/server/captures/* ./my_images/

# Copy specific image
scp pi@192.168.4.1:~/server/captures/capture_20260103_140522.jpg ./
```

**Using SFTP (FileZilla, WinSCP):**
1. Connect to `192.168.4.1` or `oralvision.local`
2. Navigate to `/home/pi/server/captures/`
3. Download files

### Delete Images

**Delete all images:**
```bash
curl -X POST http://192.168.4.1:5000/clear
```

**Delete specific image:**
```bash
curl -X DELETE http://192.168.4.1:5000/captures/filename.jpg
```

---

## 🔋 Power Management

### ESP32 Power Options

| Source | Use Case |
|--------|----------|
| Computer USB | Development, monitoring |
| USB wall adapter | Standalone operation |
| USB battery pack | Portable use |

**Power requirement:** 5V, 500mA minimum

### Raspberry Pi Power

- Use official 27W USB-C power supply
- Undervoltage causes instability
- Consider UPS for critical applications

---

## 🌙 Shutting Down

### Proper Shutdown Procedure

**1. Stop the ESP32:**
- Simply disconnect USB power
- No shutdown procedure needed

**2. Stop the Server:**
```bash
# If running manually: Ctrl+C

# If using service:
sudo systemctl stop oralvision
```

**3. Shutdown Raspberry Pi:**
```bash
sudo shutdown now
```
Wait for activity LED to stop blinking before unplugging power.

**⚠️ Important:** Don't just unplug the Pi — improper shutdown can corrupt the SD card.

---

## 📊 Monitoring System Health

### Check ESP32 Status

Via Serial Monitor (if connected to computer):
- Look for periodic messages
- Check WiFi signal strength
- Watch for errors

### Check Server Status

```bash
# Is it running?
curl http://192.168.4.1:5000/

# Check systemd service
sudo systemctl status oralvision

# View recent logs
sudo journalctl -u oralvision --since "1 hour ago"
```

### Check Disk Space

```bash
df -h /home/pi/server/captures
```

Each image is ~30-100KB. A 32GB card holds hundreds of thousands of images.

---

## ⚠️ Common Daily Issues

### "WiFi connection failed" on ESP32

**Quick fixes:**
1. Move ESP32 closer to Pi
2. Restart the Pi
3. Restart the ESP32

### Server not responding

**Quick fixes:**
1. SSH to Pi and check server status
2. Restart server: `sudo systemctl restart oralvision`
3. Reboot Pi: `sudo reboot`

### Images not appearing in captures/

**Quick fixes:**
1. Check server is running
2. Check captures folder exists: `ls -la ~/server/captures/`
3. Check permissions: `chmod 755 ~/server/captures/`

---

## 📋 Daily Checklist

### Before Capturing Session

```
□ Pi powered and AP visible
□ Server running (test with curl)
□ ESP32 powered and connected to WiFi
□ Camera lens clean
□ Sufficient storage space
□ Captures folder backed up (if needed)
```

### After Capturing Session

```
□ Copy important images to backup
□ Clear old images if needed
□ Note any issues for troubleshooting
□ Properly shutdown if not leaving running
```

---

## 📚 Related Guides

- **[Quick Start](quick-start.md)** — Initial setup verification
- **[Troubleshooting](../08-appendices/troubleshooting-guide.md)** — Problem solving
- **[FAQ](../08-appendices/faq.md)** — Common questions

