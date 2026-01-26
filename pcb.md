# PCB & Enclosure Design Guide

This document describes the custom PCB and enclosure design for the Oral Vision imaging device.

---

## Product Design Overview

The Oral Vision device is a handheld imaging tool with an integrated power system, designed for portable oral cancer screening.

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                           EXPLODED VIEW                                      │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                              │
│        ┌──────────┐                           ┌─────────────────┐           │
│        │  IMAGE   │                           │    ARDUCAM      │           │
│        │ CAPTURE  │                           │    OV5642       │           │
│        │  BUTTON  │                           │  CAMERA SHIELD  │           │
│        └────┬─────┘                           └────────┬────────┘           │
│             │                                          │                     │
│             ▼                                          ▼                     │
│   ┌─────────────────────────────────────────────────────────────────────┐   │
│   │                         TOP ENCLOSURE                                │   │
│   │   ○ Button hole                              Camera housing slot ○   │   │
│   └─────────────────────────────────────────────────────────────────────┘   │
│                                                                              │
│   ┌─────────────────────────────────────────────────────────────────────┐   │
│   │                    XIAO ESP32-C6 MICROCONTROLLER                     │   │
│   │                         (mounted on PCB)                             │   │
│   └─────────────────────────────────────────────────────────────────────┘   │
│                                                                              │
│   ┌───────────────────┐  ┌──────────────────────────────────────────────┐   │
│   │   USB/DC/SOLAR    │  │           AA BATTERY HOLDER                   │   │
│   │   CHARGER WITH    │  │      (NiMH Batteries Included)                │   │
│   │   5V BOOST BOARD  │  │                                               │   │
│   └───────────────────┘  └──────────────────────────────────────────────┘   │
│                                                                              │
│   ┌─────────────────────────────────────────────────────────────────────┐   │
│   │                       BOTTOM ENCLOSURE                               │   │
│   │   USB-C Port ○                    Ridge for snap-fit closure         │   │
│   └─────────────────────────────────────────────────────────────────────┘   │
│                                                                              │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## Component Layout

### Main Components

| Component | Location | Purpose |
|-----------|----------|---------|
| **Image Capture Button** | Top surface, rear section | Trigger image capture |
| **ArduCAM OV5642 Camera Shield** | Front tip, open-faced housing | 5MP image sensor |
| **XIAO ESP32-C6 Microcontroller** | Center of main body | Processing & WiFi |
| **USB/DC/Solar Charger + 5V Boost Board** | Rear section, near USB-C port | Multi-source charging & voltage regulation |
| **AA Battery Holder** | Center/rear of enclosure | Power storage (NiMH batteries) |
| **USB-C Charging Port** | Rear face of enclosure | Charging & programming access |

### Physical Layout (Side View)

```
     BUTTON
        ↓
   ┌────●────────────────────────────────────────┐
   │    ┌─────────┐  ┌──────────┐                │◄── CAMERA
   │    │ CHARGER │  │ BATTERY  │   ┌──────────┐ │    HOUSING
   │    │  BOARD  │  │  HOLDER  │   │  ESP32   │ │
   │    └─────────┘  └──────────┘   └──────────┘ │
   └──●──────────────────────────────────────────┘
      ↑
   USB-C PORT
```

---

## Power System Design

### Power Architecture

```
                    ┌─────────────────────────────────────┐
                    │     USB/DC/SOLAR CHARGER BOARD      │
                    │          with 5V Boost              │
                    │                                     │
    USB-C ──────────┤►  Charge Controller                │
    DC Jack ────────┤►                      ├──► 5V Out ─┼──► XIAO ESP32-C6
    Solar Panel ────┤►                      │            │    (onboard 3.3V reg)
                    │                       │            │
                    │    ┌─────────────┐    │            │
                    │    │  AA NiMH    │◄───┘            │
                    │    │  Batteries  │────► 5V Boost ──┤
                    │    │  (2.4V nom) │                 │
                    │    └─────────────┘                 │
                    └─────────────────────────────────────┘
```

### Power Specifications

| Parameter | Value | Notes |
|-----------|-------|-------|
| **Battery Type** | AA NiMH (Nickel Metal Hydride) | Rechargeable, included |
| **Battery Count** | 2× AA cells | 2.4V nominal (series) |
| **Boost Output** | 5V | Powers XIAO ESP32-C6 via 5V pin |
| **Charging Sources** | USB-C, DC barrel jack, Solar | Multi-source flexibility |
| **ESP32-C6 Supply** | 5V → 3.3V (onboard regulator) | XIAO has built-in regulation |

### Recommended Charger Board

A USB/DC/Solar charger with integrated 5V boost converter. Example specifications:
- Input: USB 5V, DC 5-6V, Solar 5-6V
- Battery: 1.2V NiMH cells (×2 in series = 2.4V)
- Output: 5V @ 1A (boost converter)
- Charging current: 500mA-1A configurable

---

## Enclosure Design

### Form Factor

| Dimension | Approximate Value |
|-----------|-------------------|
| **Length** | ~120-150mm |
| **Width** | ~40-50mm |
| **Height** | ~25-35mm |
| **Style** | Handheld wand/scanner |

### Key Design Features

1. **Snap-Fit Closure**
   - Ridge along enclosure edges for tool-less assembly
   - Allows battery access and maintenance

2. **Open-Faced Camera Housing**
   - Front section extends to hold camera module
   - Camera lens exposed for imaging
   - Protects camera electronics while allowing optical access

3. **Button Placement**
   - Top-mounted for ergonomic thumb access
   - Positioned in rear section for balanced grip

4. **USB-C Port Access**
   - Rear-facing port
   - Accessible for charging without opening enclosure
   - Also used for firmware updates/debugging

### Enclosure Material Recommendations

| Material | Pros | Cons |
|----------|------|------|
| **PLA** (3D Print) | Easy to print, biodegradable | Not heat resistant, brittle |
| **PETG** (3D Print) | Stronger, slight flex, chemical resistant | Harder to print, stringing |
| **ABS** (3D Print) | Durable, heat resistant | Warping, requires enclosure |
| **Injection Molded ABS** | Production quality, consistent | High tooling cost |

---

## PCB Design

### Carrier Board Approach

The design uses a **carrier PCB** that the XIAO ESP32-C6 plugs into, providing:
- Connections to camera module
- Button interface
- Power distribution from charger board

### Schematic Overview

```
                         ┌─────────────────────────────────┐
                         │        XIAO ESP32-C6            │
                         │                                 │
     Button ─────────────┤ GPIO0 (D0)                     │
                         │                                 │
     Camera CS ──────────┤ GPIO21 (D3)      5V ◄──────────┼──── From Boost Board
     Camera SDA ─────────┤ GPIO22 (D4)      GND ──────────┼──┬─ Common Ground
     Camera SCL ─────────┤ GPIO23 (D5)                    │  │
     Camera SCK ─────────┤ GPIO19 (D8)      3V3 ──────────┼──┼─► Camera VCC
     Camera MISO ────────┤ GPIO20 (D9)                    │  └─► Button Pull-up
     Camera MOSI ────────┤ GPIO18 (D10)                   │
                         └─────────────────────────────────┘
```

### PCB Specifications

| Parameter | Value | Notes |
|-----------|-------|-------|
| **Layers** | 2 | Top + Bottom with ground pour |
| **Dimensions** | ~60mm × 25mm | Fits within enclosure body |
| **Thickness** | 1.6mm | Standard |
| **Copper Weight** | 1oz | Adequate for signal + power |
| **Surface Finish** | ENIG | Best for castellated pad soldering |

### Component Footprints

| Component | Footprint |
|-----------|-----------|
| XIAO ESP32-C6 | Castellated pads (14-pin × 2 sides) |
| ArduCAM connector | 8-pin 2.54mm female header |
| Capture button | Panel-mount momentary switch (wired) |
| Power input | 2-pin JST or screw terminal |
| Decoupling caps | 0805 SMD (100nF) |

---

## Wiring Connections

### Camera to ESP32-C6 (8 wires)

| ArduCAM Pin | ESP32-C6 Pin | Function |
|-------------|--------------|----------|
| CS | GPIO21 (D3) | SPI Chip Select |
| MOSI | GPIO18 (D10) | SPI Data Out |
| MISO | GPIO20 (D9) | SPI Data In |
| SCK | GPIO19 (D8) | SPI Clock |
| SDA | GPIO22 (D4) | I2C Data |
| SCL | GPIO23 (D5) | I2C Clock |
| VCC | 3V3 | Power (3.3V) |
| GND | GND | Ground |

### Button (2 wires)

| Button Terminal | Connection |
|-----------------|------------|
| Leg 1 | GPIO0 (D0) |
| Leg 2 | GND |

### Power (2 wires)

| Source | Destination |
|--------|-------------|
| Boost Board 5V | XIAO 5V Pin |
| Boost Board GND | XIAO GND |

---

## Assembly Order

```
1. Solder XIAO ESP32-C6 to carrier PCB (castellated pads)
   ↓
2. Connect camera module via header/ribbon cable
   ↓
3. Wire button to GPIO0 and GND
   ↓
4. Install AA NiMH batteries into holder
   ↓
5. Connect charger board output to carrier PCB power input
   ↓
6. Mount camera in open-faced housing (front section)
   ↓
7. Place PCB assembly and battery holder in bottom enclosure
   ↓
8. Route button wires, mount button in top enclosure hole
   ↓
9. Snap-fit top and bottom enclosure together
   ↓
10. Test: Charge via USB-C, verify camera captures work
```

---

## Bill of Materials (BOM)

| Item | Qty | Est. Cost | Notes |
|------|-----|-----------|-------|
| XIAO ESP32-C6 | 1 | $7 | Microcontroller |
| ArduCAM OV5642 Mini 5MP | 1 | $30 | Camera module |
| USB/DC/Solar Charger + 5V Boost | 1 | $8-15 | Power management board |
| AA NiMH Batteries | 2 | $5 | Rechargeable cells |
| AA Battery Holder (2-cell) | 1 | $2 | With leads |
| Momentary Push Button | 1 | $2 | Panel mount style |
| Custom Carrier PCB | 1 | $2-5 | From JLCPCB/PCBWay |
| 3D Printed Enclosure | 1 set | $5-15 | Top + Bottom + Camera housing |
| Jumper Wires / Connectors | — | $3 | JST, headers, etc. |
| **Total** | | **~$65-85** | |

---

## Manufacturing Resources

### PCB Fabrication

| Service | Lead Time | Cost (5 boards) |
|---------|-----------|-----------------|
| JLCPCB | 3-5 days | ~$2-5 + shipping |
| PCBWay | 3-5 days | ~$5-10 + shipping |
| Seeed Fusion | 5-7 days | ~$5-10 + shipping |

### 3D Printing

| Option | Best For |
|--------|----------|
| **Home FDM printer** | Prototyping, PETG/PLA |
| **JLCPCB 3D Printing** | Production quality, various materials |
| **Shapeways / Craftcloud** | Professional finish, small batches |

---

## Design Files

> **TODO:** Add links to design files once created
> - KiCad/EasyEDA schematic and PCB files
> - STL files for 3D printed enclosure
> - STEP files for mechanical assembly

---

## Next Steps

1. **[Wiring Tutorial](docs/03-hardware-guide/wiring-tutorial.md)** — Detailed connection guide
2. **[ESP32 Programming](docs/06-setup-guides/esp32-programming.md)** — Flash the firmware
3. **[Quick Start](docs/07-using-the-system/quick-start.md)** — Get the system running
