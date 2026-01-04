# 🛒 Components List

This document lists all hardware components needed to build the Oral Cancer Detection Camera System.

---

## 📦 Required Components

### 1. Seeed XIAO ESP32-C6

**The microcontroller (brain) of the camera device.**

| Specification | Value |
|--------------|-------|
| Processor | RISC-V 32-bit @ 160MHz |
| WiFi | 802.11 b/g/n (2.4GHz) |
| RAM | 512 KB |
| Flash | 4 MB |
| GPIO Pins | 22 |
| Size | 21mm × 17.5mm |

**Where to buy:**
- [Seeed Studio (Official)](https://www.seeedstudio.com/Seeed-Studio-XIAO-ESP32C6-p-5884.html)
- Amazon (search "XIAO ESP32-C6")
- DigiKey, Mouser

**Estimated Price:** $5-10 USD

**Why this board:**
- Built-in WiFi
- Very small form factor
- USB-C for easy programming
- Low power consumption
- Affordable

---

### 2. ArduCAM OV5642 Mini 5MP

**The camera module that captures images.**

| Specification | Value |
|--------------|-------|
| Sensor | OV5642 |
| Resolution | 5 Megapixels (2592×1944) |
| Interface | SPI + I2C |
| Output | JPEG |
| Voltage | 3.3V |

**Where to buy:**
- [ArduCAM (Official)](https://www.arducam.com/product/arducam-5mp-plus-spi-cam-arduino-ov5642/)
- Amazon (search "ArduCAM OV5642")
- AliExpress

**Estimated Price:** $25-35 USD

**Why this camera:**
- SPI interface works with ESP32
- Built-in JPEG compression
- ArduCAM library support
- Good image quality
- Compact size

---

### 3. Raspberry Pi 5

**The server that receives and stores images.**

| Specification | Value |
|--------------|-------|
| Processor | ARM Cortex-A76 @ 2.4GHz (4 cores) |
| RAM | 4GB or 8GB |
| WiFi | Built-in |
| Storage | MicroSD card |
| Power | USB-C (27W recommended) |

**Where to buy:**
- [Raspberry Pi (Official)](https://www.raspberrypi.com/products/raspberry-pi-5/)
- Adafruit, SparkFun
- Amazon, MicroCenter

**Estimated Price:** $60-80 USD (board only)

**Additional items needed:**
- MicroSD card (32GB+ recommended) — $10-15
- USB-C power supply (27W) — $15-20
- Case (optional) — $10-20

**Why Raspberry Pi 5:**
- Powerful enough for ML models
- Built-in WiFi for access point
- Full Linux OS
- Large community support
- Good price/performance

---

### 4. Momentary Push Button

**For triggering image capture.**

| Specification | Requirement |
|--------------|-------------|
| Type | Momentary (push-to-make) |
| Legs | 2 (simple switch) |
| Size | Any small button |

**Where to buy:**
- Any electronics store
- Amazon (search "momentary push button")
- Electronics kits often include these

**Estimated Price:** $1-5 USD (often sold in packs)

**Why momentary:**
- Simple operation
- No software complexity
- Uses internal pull-up resistor

---

## 🔌 Wiring Supplies

### Jumper Wires

**For connecting components.**

| Type | Quantity | Purpose |
|------|----------|---------|
| Male-to-Female | 10+ | ESP32 to camera/button |
| Male-to-Male | 5+ | Breadboard connections |

**Where to buy:**
- Amazon (search "jumper wire kit")
- Electronics stores

**Estimated Price:** $5-10 USD for a kit

---

### Breadboard (Optional but Recommended)

**For prototyping without soldering.**

| Type | Size |
|------|------|
| Half-size | 400 tie points |
| Full-size | 830 tie points |

**Estimated Price:** $5-10 USD

**Note:** A breadboard makes testing easy. For a permanent build, you'd solder connections.

---

## 🛠️ Tools Needed

| Tool | Purpose | Required? |
|------|---------|-----------|
| USB-C cable | Program ESP32, power Pi | Yes |
| Computer | Write code, upload firmware | Yes |
| Multimeter | Debug connections | Helpful |
| Soldering iron | Permanent connections | Optional |
| Wire strippers | Prepare wires | If soldering |

---

## 📋 Complete Shopping List

### Essential Components

| Item | Qty | Est. Price |
|------|-----|------------|
| XIAO ESP32-C6 | 1 | $7 |
| ArduCAM OV5642 Mini 5MP | 1 | $30 |
| Raspberry Pi 5 (4GB) | 1 | $60 |
| MicroSD Card (32GB) | 1 | $10 |
| USB-C Power Supply (Pi) | 1 | $15 |
| Momentary Push Button | 1 | $1 |
| Jumper Wires | 1 kit | $7 |
| Breadboard | 1 | $5 |
| USB-C Cable | 1 | $5 |
| **Total** | | **~$140** |

### Optional Additions

| Item | Purpose | Est. Price |
|------|---------|------------|
| Pi Case | Protection | $10-20 |
| Pi Heatsink/Fan | Cooling for ML | $5-10 |
| 3D Printed Enclosure | Custom housing | Varies |
| Li-Po Battery | Portable power | $15-30 |

---

## 🔄 Alternative Components

### Different ESP32 Boards

If XIAO ESP32-C6 is unavailable:

| Alternative | Notes |
|-------------|-------|
| ESP32-S3 | Different pinout, more powerful |
| ESP32-WROOM-32 | Larger, well-documented |
| ESP32-C3 | Similar to C6, less GPIO |

**Note:** You'll need to adjust pin configurations in `config.h`.

### Different Cameras

If ArduCAM OV5642 is unavailable:

| Alternative | Resolution | Notes |
|-------------|------------|-------|
| ArduCAM OV2640 | 2MP | Lower resolution, cheaper |
| ArduCAM OV5640 | 5MP | Similar to OV5642 |

**Note:** You'll need to update `memorysaver.h` to match your camera.

### Different Server

If Raspberry Pi is unavailable:

| Alternative | Notes |
|-------------|-------|
| Raspberry Pi 4 | Slightly slower, widely available |
| Raspberry Pi Zero 2 W | Compact, limited power |
| Orange Pi | Pi-compatible, cheaper |
| Old Laptop | More powerful, larger |

---

## ⚠️ Important Notes

### Voltage Compatibility

- ESP32-C6 operates at **3.3V logic**
- ArduCAM OV5642 is **3.3V compatible**
- Do **NOT** connect 5V signals directly to ESP32

### Power Requirements

| Device | Power Source | Current |
|--------|--------------|---------|
| ESP32-C6 | USB (5V) | ~100-300mA |
| ArduCAM | From ESP32 (3.3V) | ~100mA |
| Raspberry Pi 5 | USB-C (27W) | ~3A peak |

### Quality Matters

For medical imaging applications:
- Use genuine ArduCAM, not cheap clones
- Use quality jumper wires (loose connections cause issues)
- Use adequate power supplies (underpowered Pi = crashes)

---

## 🔗 Quick Links

- [Seeed XIAO ESP32-C6](https://wiki.seeedstudio.com/xiao_esp32c6_getting_started/)
- [ArduCAM Documentation](https://www.arducam.com/docs/spi-cameras-for-arduino/hardware/spi-camera-for-arduino-introduction/)
- [Raspberry Pi Documentation](https://www.raspberrypi.com/documentation/)

---

## 📚 Next Steps

After gathering components:
→ **[Wiring Tutorial](wiring-tutorial.md)** — Connect everything together

