# 🔌 Wiring Tutorial

This guide walks you through connecting all hardware components step by step.

---

## 🎯 What We're Building

```
┌─────────────────────────────────────────────────────────────┐
│                    FINISHED ASSEMBLY                         │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│                    ┌─────────────┐                           │
│                    │   BUTTON    │                           │
│                    └──────┬──────┘                           │
│                           │                                  │
│                           │ 2 wires                          │
│                           ▼                                  │
│   ┌─────────────────────────────────────────────────────┐   │
│   │                    XIAO ESP32-C6                     │   │
│   │                                                      │   │
│   │    [USB-C]                                          │   │
│   │                                                      │   │
│   └──────────────────────────┬───────────────────────────┘   │
│                              │                               │
│                              │ 8 wires                       │
│                              ▼                               │
│   ┌──────────────────────────────────────────────────────┐  │
│   │                 ArduCAM OV5642                        │  │
│   │                                                       │  │
│   │                    [ LENS ]                           │  │
│   │                       ◉                              │  │
│   └──────────────────────────────────────────────────────┘  │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

---

## 📌 Pin Reference

### XIAO ESP32-C6 Pinout

```
        USB-C
    ┌─────────────┐
    │  ┌───────┐  │
    │  │       │  │
    │  └───────┘  │
    │             │
D0  ●             ● 5V
D1  ●             ● GND
D2  ●             ● 3V3
D3  ●             ● D10
D4  ●             ● D9
D5  ●             ● D8
D6  ●             ● D7
    └─────────────┘

Pin Mapping:
D0  = GPIO0     D1  = GPIO1     D2  = GPIO2
D3  = GPIO21    D4  = GPIO22    D5  = GPIO23
D6  = GPIO16    D7  = GPIO17    D8  = GPIO19
D9  = GPIO20    D10 = GPIO18
```

### ArduCAM OV5642 Pinout

```
┌─────────────────────────────┐
│  ArduCAM OV5642 Mini 5MP    │
│                             │
│  CS   ●  (Chip Select)      │
│  MOSI ●  (Master Out)       │
│  MISO ●  (Master In)        │
│  SCK  ●  (SPI Clock)        │
│  GND  ●  (Ground)           │
│  VCC  ●  (3.3V Power)       │
│  SDA  ●  (I2C Data)         │
│  SCL  ●  (I2C Clock)        │
│                             │
│      ┌─────────┐            │
│      │  LENS   │            │
│      │    ◉    │            │
│      └─────────┘            │
└─────────────────────────────┘
```

---

## 🔗 Connection Table

### Camera Connections (8 wires)

| ArduCAM Pin | ESP32-C6 Pin | Wire Color (suggested) |
|-------------|--------------|------------------------|
| CS | D3 (GPIO21) | Orange |
| MOSI | D10 (GPIO18) | Yellow |
| MISO | D9 (GPIO20) | Green |
| SCK | D8 (GPIO19) | Blue |
| GND | GND | Black |
| VCC | 3V3 | Red |
| SDA | D4 (GPIO22) | White |
| SCL | D5 (GPIO23) | Gray |

### Button Connections (2 wires)

| Button | ESP32-C6 Pin | Wire Color (suggested) |
|--------|--------------|------------------------|
| Leg 1 | D0 (GPIO0) | Any color |
| Leg 2 | GND | Black |

---

## 📝 Step-by-Step Wiring

### Step 1: Prepare Your Workspace

```
What you need on the table:
✓ XIAO ESP32-C6 board
✓ ArduCAM OV5642 camera
✓ Push button
✓ Breadboard
✓ Jumper wires (M-F recommended)
✓ This wiring guide
```

**Tip:** Work in a well-lit area. Take photos as you go to help with troubleshooting.

---

### Step 2: Place ESP32-C6 on Breadboard

```
   Breadboard
   ┌─────────────────────────────────────────┐
   │  a b c d e   f g h i j                  │
   │  ○ ○ ○ ○ ○   ○ ○ ○ ○ ○   Row 1         │
   │  ○ ○ ○ ○ ○   ○ ○ ○ ○ ○   Row 2         │
   │  ○ ○ ○ ○ ○   ○ ○ ○ ○ ○   Row 3         │
   │  ┌───────┐   ○ ○ ○ ○ ○   Row 4         │
   │  │ XIAO  │   ○ ○ ○ ○ ○   Row 5         │
   │  │ESP32  │   ○ ○ ○ ○ ○   Row 6         │
   │  │  C6   │   ○ ○ ○ ○ ○   Row 7         │
   │  └───────┘   ○ ○ ○ ○ ○   Row 8         │
   │  ○ ○ ○ ○ ○   ○ ○ ○ ○ ○   Row 9         │
   │  ○ ○ ○ ○ ○   ○ ○ ○ ○ ○   Row 10        │
   └─────────────────────────────────────────┘
```

Place the ESP32-C6 straddling the center gap of the breadboard.

---

### Step 3: Connect Power Wires (2 wires)

**These power the camera.**

```
Wire 1: VCC (Power)
ESP32-C6 [3V3] ──────RED────────▶ ArduCAM [VCC]

Wire 2: GND (Ground)
ESP32-C6 [GND] ─────BLACK───────▶ ArduCAM [GND]
```

⚠️ **Double-check polarity!** Reversing power can damage the camera.

---

### Step 4: Connect SPI Wires (4 wires)

**These transfer image data.**

```
Wire 3: Chip Select
ESP32-C6 [D3] ──────ORANGE──────▶ ArduCAM [CS]

Wire 4: MOSI (Data to camera)
ESP32-C6 [D10] ─────YELLOW──────▶ ArduCAM [MOSI]

Wire 5: MISO (Data from camera)
ESP32-C6 [D9] ──────GREEN───────▶ ArduCAM [MISO]

Wire 6: Clock
ESP32-C6 [D8] ──────BLUE────────▶ ArduCAM [SCK]
```

---

### Step 5: Connect I2C Wires (2 wires)

**These configure camera settings.**

```
Wire 7: I2C Data
ESP32-C6 [D4] ──────WHITE───────▶ ArduCAM [SDA]

Wire 8: I2C Clock
ESP32-C6 [D5] ──────GRAY────────▶ ArduCAM [SCL]
```

---

### Step 6: Connect Button (2 wires)

```
┌─────────────────────────────────────────────────────────────┐
│                    BUTTON WIRING                             │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│         ┌─────────────┐                                      │
│         │   Button    │                                      │
│         │  ┌─────┐    │                                      │
│         │  │     │    │                                      │
│         │  └──┬──┘    │                                      │
│         │     │       │                                      │
│         └──┬──┴───┬───┘                                      │
│            │      │                                          │
│         Leg 1   Leg 2                                        │
│            │      │                                          │
│            │      │                                          │
│            ▼      ▼                                          │
│     ┌──────────────────────┐                                │
│     │  ESP32-C6            │                                │
│     │                      │                                │
│     │  [D0]     [GND]      │                                │
│     │   ▲         ▲        │                                │
│     │   │         │        │                                │
│     └───┴─────────┴────────┘                                │
│                                                              │
│   Wire 9: Button Leg 1  ────▶  D0 (GPIO0)                   │
│   Wire 10: Button Leg 2 ────▶  GND                          │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

**Note:** The button is simple — either leg can go to either connection.

---

### Step 7: Verify All Connections

Use this checklist:

```
CAMERA CONNECTIONS:
□ VCC  → 3V3 (Red wire)
□ GND  → GND (Black wire)
□ CS   → D3  (Orange wire)
□ MOSI → D10 (Yellow wire)
□ MISO → D9  (Green wire)
□ SCK  → D8  (Blue wire)
□ SDA  → D4  (White wire)
□ SCL  → D5  (Gray wire)

BUTTON CONNECTIONS:
□ Leg 1 → D0 (Any wire)
□ Leg 2 → GND (Any wire)

TOTAL: 10 wires
```

---

## 📷 Complete Wiring Diagram

```
┌─────────────────────────────────────────────────────────────────────────┐
│                         COMPLETE WIRING DIAGRAM                          │
├─────────────────────────────────────────────────────────────────────────┤
│                                                                          │
│                            ┌──────────────┐                              │
│                            │    BUTTON    │                              │
│                            │   ┌────┐     │                              │
│                            │   │    │     │                              │
│                            └───┴─┬──┴─────┘                              │
│                                  │  │                                    │
│                           Wire 9 │  │ Wire 10                            │
│                                  │  │                                    │
│   ┌──────────────────────────────┼──┼─────────────────────────────────┐  │
│   │         XIAO ESP32-C6        │  │                                 │  │
│   │                              │  │                                 │  │
│   │   D0 ●───────────────────────┘  │                                 │  │
│   │   D1 ●                          │                                 │  │
│   │   D2 ●                          │                                 │  │
│   │   D3 ●────Orange────────────────┼──────────────┐                  │  │
│   │   D4 ●────White─────────────────┼──────────────┼───┐              │  │
│   │   D5 ●────Gray──────────────────┼──────────────┼───┼──┐           │  │
│   │   D6 ●                          │              │   │  │           │  │
│   │   D7 ●                   5V  ●  │              │   │  │           │  │
│   │   D8 ●────Blue──────────────────┼──────────────┼───┼──┼──┐        │  │
│   │   D9 ●────Green─────────────────┼──────────────┼───┼──┼──┼──┐     │  │
│   │  D10 ●────Yellow────────────────┼──────────────┼───┼──┼──┼──┼──┐  │  │
│   │                         GND ●───┴───Black──┐   │   │  │  │  │  │  │  │
│   │                         3V3 ●───────Red────┼───┼───┼──┼──┼──┼──┼┐ │  │
│   │                                            │   │   │  │  │  │  ││ │  │
│   └────────────────────────────────────────────┼───┼───┼──┼──┼──┼──┼┼─┘  │
│                                                │   │   │  │  │  │  ││    │
│   ┌────────────────────────────────────────────┼───┼───┼──┼──┼──┼──┼┼────┤
│   │            ArduCAM OV5642                  │   │   │  │  │  │  ││    │
│   │                                            │   │   │  │  │  │  ││    │
│   │   GND ●────────────────────────────────────┘   │   │  │  │  │  ││    │
│   │   VCC ●────────────────────────────────────────┼───┼──┼──┼──┼──┼┘    │
│   │    CS ●────────────────────────────────────────┘   │  │  │  │  │     │
│   │  MOSI ●────────────────────────────────────────────┼──┼──┼──┼──┘     │
│   │  MISO ●────────────────────────────────────────────┼──┼──┼──┘        │
│   │   SCK ●────────────────────────────────────────────┼──┼──┘           │
│   │   SDA ●────────────────────────────────────────────┼──┘              │
│   │   SCL ●────────────────────────────────────────────┘                 │
│   │                                                                      │
│   │            ┌─────────┐                                               │
│   │            │  LENS   │                                               │
│   │            │    ◉    │                                               │
│   │            └─────────┘                                               │
│   └──────────────────────────────────────────────────────────────────────┘
│                                                                          │
└──────────────────────────────────────────────────────────────────────────┘
```

---

## ✅ Testing Your Connections

### Test 1: Power Test

1. Connect ESP32-C6 to computer via USB-C
2. Check that power LED on ESP32 lights up
3. Check that camera doesn't get hot (if it does, disconnect immediately!)

### Test 2: Upload Test Code

1. Upload the firmware (see [ESP32 Programming Guide](../06-setup-guides/esp32-programming.md))
2. Open Serial Monitor (115200 baud)
3. Watch for initialization messages

**Expected output if wiring is correct:**
```
=================================
Oral Cancer Detection Camera
=================================

Image buffer allocated successfully
Initializing button...
Button configured on GPIO0
...
I2C initialized
SPI initialized
SPI interface OK
OV5642 detected (VID: 0x56, PID: 0x42)
Camera initialized successfully!

--- System Ready ---
```

**If you see errors, see [Troubleshooting Hardware](troubleshooting-hardware.md).**

---

## ⚠️ Common Mistakes

### 1. Swapped MOSI/MISO

**Symptom:** "SPI interface error!"

**Solution:** MOSI goes to MOSI, MISO goes to MISO (same names connect).

### 2. Wrong Power Voltage

**Symptom:** Camera gets very hot, or nothing works.

**Solution:** Use 3V3, NOT 5V. The camera is 3.3V only.

### 3. Loose Connections

**Symptom:** Intermittent failures, random errors.

**Solution:** Push wires firmly into breadboard. Consider soldering for permanent use.

### 4. Wrong CS Pin

**Symptom:** "Camera not detected!"

**Solution:** Verify D3 (GPIO21) connects to CS.

---

## 📚 Next Steps

After wiring is complete:
→ **[Development Environment Setup](../06-setup-guides/development-environment.md)**
→ **[ESP32 Programming](../06-setup-guides/esp32-programming.md)**

