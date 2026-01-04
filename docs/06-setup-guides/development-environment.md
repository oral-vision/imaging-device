# 💻 Development Environment Setup

This guide helps you set up your computer to work on this project.

---

## 🎯 What You'll Install

1. **VS Code or Cursor** — Code editor (IDE)
2. **PlatformIO** — Extension for programming ESP32
3. **Python** — For running the server (on Pi)
4. **USB Driver** — To communicate with ESP32

---

## 📥 Step 1: Install Code Editor

### Option A: VS Code (Recommended)

**Download:** https://code.visualstudio.com/

1. Go to the website
2. Click "Download for Windows" (or Mac/Linux)
3. Run the installer
4. Accept default options

### Option B: Cursor

**Download:** https://cursor.com/

1. Go to the website
2. Download and install
3. Works the same as VS Code

---

## 📥 Step 2: Install PlatformIO Extension

PlatformIO is how we compile and upload code to the ESP32.

### Installation Steps

1. Open VS Code / Cursor
2. Click the **Extensions** icon (or press `Ctrl+Shift+X`)
3. Search for "**PlatformIO IDE**"
4. Click **Install**
5. Wait for installation (may take a few minutes)
6. **Restart** VS Code when prompted

```
┌─────────────────────────────────────────────────────────────┐
│                    VS CODE                                   │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│  ┌───────────────────────────────────────────┐              │
│  │     🔍 Search Extensions                  │              │
│  │                                            │              │
│  │     [ platformio                    ]     │              │
│  │                                            │              │
│  │  ┌─────────────────────────────────────┐  │              │
│  │  │ 🏠 PlatformIO IDE                   │  │              │
│  │  │    PlatformIO                       │  │              │
│  │  │    ★★★★★ (1.2M downloads)          │  │              │
│  │  │    [Install]                        │  │◀── Click    │
│  │  └─────────────────────────────────────┘  │              │
│  │                                            │              │
│  └───────────────────────────────────────────┘              │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

### Verify Installation

After restart, you should see:
- PlatformIO icon in the left sidebar (ant/alien head icon)
- "PlatformIO: Home" option in the bottom status bar

---

## 📥 Step 3: Install USB Driver (Windows Only)

The ESP32-C6 usually works without extra drivers, but if your computer doesn't recognize it:

### Check if Needed

1. Connect ESP32-C6 via USB
2. Open **Device Manager** (search in Start menu)
3. Look under "Ports (COM & LPT)"
4. If you see "USB Serial Device (COM#)" — you're good!
5. If you see "Unknown Device" — install driver below

### Install CH340 Driver (if needed)

Some boards use the CH340 USB chip:
1. Download from: https://www.wch-ic.com/downloads/CH341SER_ZIP.html
2. Extract and run the installer
3. Reconnect the ESP32

### Install CP210x Driver (if needed)

Other boards use the CP210x chip:
1. Download from: https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers
2. Run the installer
3. Reconnect the ESP32

---

## 📥 Step 4: Install Python (For Server Development)

Python runs the Flask server on the Raspberry Pi, but you may want it on your development machine too.

### Windows

1. Download from: https://www.python.org/downloads/
2. **CHECK** "Add Python to PATH" during installation
3. Run installer

### Mac

Python 3 is often pre-installed. Check:
```bash
python3 --version
```

If not installed:
```bash
brew install python3
```

### Linux

```bash
sudo apt update
sudo apt install python3 python3-pip
```

### Verify Installation

Open terminal/command prompt:
```bash
python --version
# or
python3 --version
```

Should show Python 3.8 or higher.

---

## 📂 Step 5: Open the Project

### Clone or Download

**Option A: Git Clone**
```bash
git clone https://github.com/your-username/oral-vision-instrument.git
cd oral-vision-instrument
```

**Option B: Download ZIP**
1. Download the project ZIP
2. Extract to a folder

### Open in VS Code

1. Open VS Code
2. File → Open Folder
3. Select the `oral-vision-instrument` folder
4. Click "Select Folder"

### Wait for PlatformIO

The first time you open the project, PlatformIO will:
- Detect the `platformio.ini` file
- Download required tools and libraries
- This may take several minutes

Watch the bottom status bar for progress.

---

## 🖥️ Understanding the Interface

### PlatformIO Toolbar

At the bottom of VS Code, you'll see:

```
┌─────────────────────────────────────────────────────────────────┐
│                      STATUS BAR                                  │
├─────────────────────────────────────────────────────────────────┤
│                                                                  │
│  🏠  ✓  ➡️  🔌  📺                                              │
│  │   │   │   │   │                                               │
│  │   │   │   │   └── Serial Monitor                             │
│  │   │   │   └────── Upload                                     │
│  │   │   └────────── Build                                      │
│  │   └────────────── Problems/Errors                            │
│  └────────────────── PlatformIO Home                            │
│                                                                  │
└─────────────────────────────────────────────────────────────────┘
```

### Key Buttons

| Icon | Action | Keyboard |
|------|--------|----------|
| ✓ (Checkmark) | Build/Compile | `Ctrl+Alt+B` |
| → (Arrow) | Upload | `Ctrl+Alt+U` |
| 🔌 (Plug) | Serial Monitor | `Ctrl+Alt+S` |
| 🏠 (Home) | PlatformIO Home | - |

---

## ✅ Verification Checklist

Make sure everything works:

```
□ VS Code / Cursor installed and opens
□ PlatformIO extension installed (icon in sidebar)
□ Project folder opens without errors
□ platformio.ini is recognized (no red underlines)
□ ESP32-C6 shows up as COM port when connected
□ Python installed and accessible from terminal
```

---

## 🔧 Common Setup Issues

### "PlatformIO: command not found"

PlatformIO didn't install correctly:
1. Uninstall the extension
2. Restart VS Code
3. Reinstall PlatformIO

### "COM port not found"

ESP32 not recognized:
1. Try a different USB cable (must be data cable)
2. Try a different USB port
3. Install drivers (see Step 3)
4. Restart computer

### Build takes forever first time

Normal! First build downloads:
- ESP32 toolchain
- Arduino framework
- Libraries

Can take 5-15 minutes on first run.

### "No such file: ArduCAM.h"

Libraries not installed:
1. Click PlatformIO icon
2. Click "Libraries"
3. Search "ArduCAM"
4. Click "Add to Project"

---

## 📚 Next Steps

Your development environment is ready! Continue to:
→ **[ESP32 Programming](esp32-programming.md)** — Upload firmware
→ **[Raspberry Pi Setup](raspberry-pi-setup.md)** — Set up the server

