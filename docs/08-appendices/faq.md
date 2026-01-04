# ❓ Frequently Asked Questions

Common questions and answers about the Oral Cancer Detection Camera System.

---

## 📷 Camera Questions

### Q: Can I use a different camera module?

**A:** Yes, but with modifications:

1. **ArduCAM OV2640** — Works with code changes:
   - Update `memorysaver.h`:
     ```cpp
     #define OV2640_CAM
     ```
   - Change resolution settings (different options)

2. **ESP32-CAM** — Different architecture:
   - Uses parallel interface, not SPI
   - Requires completely different code
   - Not a simple swap

3. **Other ArduCAM models** — May work:
   - Update `memorysaver.h` for your model
   - Test with provided ArduCAM examples first

### Q: How do I improve image quality?

**A:**
1. **Increase resolution** in `config.h`:
   ```cpp
   #define CAMERA_RESOLUTION OV5642_1280x960
   ```
2. **Adjust focus** — Rotate lens gently
3. **Improve lighting** — More light = better images
4. **Clean the lens** — Dust causes blur

### Q: Why are my images dark/bright?

**A:** The OV5642 has auto-exposure, but you can adjust:
1. Increase ambient lighting
2. Use consistent lighting conditions
3. Advanced: Add exposure control code to `setupCamera()`

---

## 🔌 Hardware Questions

### Q: Can I use a different ESP32 board?

**A:** Yes, with modifications:

| Board | Changes Needed |
|-------|----------------|
| ESP32-WROOM-32 | Update pin numbers in `config.h` |
| ESP32-S3 | Update board in `platformio.ini`, adjust pins |
| ESP32-C3 | Similar to C6, adjust pins |
| Arduino boards | Major code changes, different libraries |

### Q: Can I use 5V for the camera?

**A:** **NO!** The camera operates at 3.3V. Using 5V will likely damage it permanently.

### Q: Do I need to solder?

**A:** Not required for prototyping:
- Use breadboard and jumper wires
- For permanent installation, soldering is recommended

### Q: Can I make it portable/battery powered?

**A:** Yes:
- ESP32: Use USB battery pack (5V)
- Raspberry Pi: Use Pi-compatible UPS HAT or USB-C battery bank
- Total power consumption: ~10W

---

## 🌐 Network Questions

### Q: Does this need internet?

**A:** **No!** The system is completely self-contained:
- Pi creates its own WiFi network
- No router required
- No internet required

### Q: Can I use my existing WiFi instead of AP mode?

**A:** Yes, with modifications:

1. Skip `setup_ap.sh`
2. Connect Pi to your WiFi normally
3. Find Pi's IP address on your network
4. Update ESP32 `config.h`:
   ```cpp
   #define WIFI_SSID "YourHomeWiFi"
   #define WIFI_PASSWORD "YourPassword"
   #define SERVER_IP "192.168.1.XXX"  // Pi's IP
   ```

### Q: What's the WiFi range?

**A:** Typically 3-10 meters indoors:
- Wall/obstacles reduce range
- 2.4 GHz has better range than 5 GHz
- Keep devices close for reliable operation

### Q: Can multiple cameras connect to one server?

**A:** Yes, the server can handle multiple ESP32 devices:
- Each connects to same AP
- Each sends to same /upload endpoint
- Images are timestamped uniquely

---

## 🖥️ Server Questions

### Q: Can I use a different computer instead of Raspberry Pi?

**A:** Yes:

| Alternative | Pros | Cons |
|-------------|------|------|
| Old laptop | More powerful | Larger, more power |
| Orange Pi | Cheaper | Less community support |
| Intel NUC | Very powerful | Expensive |
| Your desktop | Already have it | Not portable |

Requirements:
- Linux OS (recommended)
- WiFi capability (or use existing network)
- Python 3.8+

### Q: How do I add the ML model?

**A:** See **[Integrating ML Models](../05-server-explained/integrating-ml-models.md)** for complete guide.

Short version:
1. Add your model file to `server/models/`
2. Import in `app.py`
3. Call prediction in `/upload` endpoint
4. Return results in JSON response

### Q: How many images can I store?

**A:** Depends on SD card size:
- Average image: ~50 KB
- 32 GB card: ~500,000+ images
- Monitor with `df -h`

### Q: Can I view images remotely?

**A:** Not currently, but you could:
1. Add a web interface to Flask
2. Connect Pi to internet (security considerations)
3. Use VPN for secure access
4. Copy images via SCP/SFTP

---

## ⚙️ Configuration Questions

### Q: How do I change the capture rate?

**A:** Edit `config.h`:
```cpp
#define CAPTURE_INTERVAL_MS 500  // 500ms = 2 per second
// Try 250 for faster, 1000 for slower
```

### Q: How do I change the image resolution?

**A:** Edit `config.h`:
```cpp
#define CAMERA_RESOLUTION OV5642_640x480  // Options:
// OV5642_320x240   - Fast, small
// OV5642_640x480   - Balanced (default)
// OV5642_1280x960  - Higher quality
// OV5642_2592x1944 - Maximum (may exceed buffer)
```

### Q: How do I change WiFi credentials?

**A:** Update BOTH:

1. Raspberry Pi `setup_ap.sh`:
   ```bash
   AP_SSID="NewName"
   AP_PASSWORD="NewPassword"
   ```
   Then: `sudo bash setup_ap.sh`

2. ESP32 `config.h`:
   ```cpp
   #define WIFI_SSID "NewName"
   #define WIFI_PASSWORD "NewPassword"
   ```
   Then: Upload firmware

---

## 🔧 Troubleshooting Questions

### Q: Why does the camera get hot?

**A:** **Danger sign!** Check immediately:
- Disconnect power
- Verify VCC → 3V3 (NOT 5V)
- Verify GND → GND
- Check for shorts

### Q: Why do I get "Failed to allocate buffer"?

**A:** ESP32 is out of RAM:
- Reduce buffer size in `main.cpp`
- Lower resolution
- Check for memory leaks in custom code

### Q: Why won't my ESP32 upload?

**A:** Try manual boot mode:
1. Hold BOOT button
2. Press RESET while holding BOOT
3. Release BOOT
4. Try upload

### Q: Why are captures intermittent?

**A:** Usually connection issues:
- Check all wiring
- Move closer to AP
- Check power supply stability
- Try lower resolution

---

## 🔬 Medical/Research Questions

### Q: Is this FDA approved?

**A:** **No.** This is a research/educational project. For clinical use:
- Requires regulatory approval
- Requires clinical validation
- Requires professional medical review
- This is a prototype, not a medical device

### Q: What ML models work for oral cancer?

**A:** Common approaches:
- Transfer learning (ResNet, VGG, etc.)
- Custom CNNs trained on oral lesion datasets
- You must train/obtain your own model
- No model is provided with this project

### Q: What image quality is needed for diagnosis?

**A:** Consult medical literature, but generally:
- 640×480 minimum for screening
- Higher resolution for detailed analysis
- Consistent lighting is crucial
- Focus quality matters more than resolution

---

## 📚 Learning Questions

### Q: Where can I learn more about ESP32?

**A:** Recommended resources:
- [Random Nerd Tutorials](https://randomnerdtutorials.com/)
- [ESP32 Official Documentation](https://docs.espressif.com/)
- [Arduino Reference](https://www.arduino.cc/reference/en/)

### Q: Where can I learn more about Flask?

**A:** Recommended resources:
- [Flask Documentation](https://flask.palletsprojects.com/)
- [Miguel Grinberg's Flask Tutorial](https://blog.miguelgrinberg.com/post/the-flask-mega-tutorial-part-i-hello-world)
- [Real Python Flask Tutorials](https://realpython.com/tutorials/flask/)

### Q: Where can I learn about machine learning for medical imaging?

**A:** Recommended resources:
- [Fast.ai](https://www.fast.ai/)
- [Deep Learning Specialization](https://www.coursera.org/specializations/deep-learning)
- Medical imaging research papers

---

## ❓ Didn't Find Your Question?

If your question isn't here:

1. Check the **[Troubleshooting Guide](troubleshooting-guide.md)**
2. Search this documentation
3. Review the source code comments
4. Search online for your specific error

---

## 📝 Contributing Questions

If you solve a problem or have a useful question to add, consider contributing to this documentation!

