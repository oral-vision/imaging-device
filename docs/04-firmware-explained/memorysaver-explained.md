# 📋 memorysaver.h Explained

This short file tells the ArduCAM library which camera module you're using. It's simple but important.

---

## 📍 File Location

```
src/
├── main.cpp
├── config.h
└── memorysaver.h     ← This file
```

---

## 📄 File Contents

```cpp
/**
 * ArduCAM Memory Saver Configuration
 * 
 * This file configures which camera module is being used.
 * Only enable ONE camera type at a time.
 */

#ifndef MEMORYSAVER_H
#define MEMORYSAVER_H

// ============================================
// Camera Module Selection
// Only uncomment ONE camera module
// ============================================

// OV5642 - 5MP Camera (Our selected module)
#define OV5642_CAM
#define OV5642_MINI_5MP
//#define OV5642_MINI_5MP_BIT_ROTATION_FIXED

// Other camera options (keep commented)
//#define OV2640_CAM
//#define OV3640_CAM
//#define OV5640_CAM
//#define OV7660_CAM
//#define OV7670_CAM
//#define OV7675_CAM
//#define OV7725_CAM
//#define MT9D111_CAM
//#define MT9D111A_CAM
//#define MT9M112_CAM
//#define MT9V111_CAM
//#define MT9M001_CAM
//#define MT9T112_CAM
//#define MT9V034_CAM

#endif // MEMORYSAVER_H
```

---

## 🎯 Purpose

The ArduCAM library supports **many different camera modules**. Each camera has different:
- Initialization sequences
- Register addresses
- Capabilities and resolutions
- Communication protocols

By defining which camera we're using, the library only includes code for **that specific camera**, saving memory (hence "memory saver").

---

## 📷 Our Configuration

We're using the **OV5642** camera, so these two lines are uncommented:

```cpp
#define OV5642_CAM
#define OV5642_MINI_5MP
```

### What These Mean

| Define | Purpose |
|--------|---------|
| `OV5642_CAM` | Enable OV5642 sensor support |
| `OV5642_MINI_5MP` | Specifically the ArduCAM Mini 5MP module |

---

## ⚠️ Important Rules

### Rule 1: Only ONE Camera Type

You can only have ONE camera family enabled at a time. This is WRONG:

```cpp
// ❌ BAD - Multiple cameras enabled
#define OV5642_CAM
#define OV2640_CAM   // Don't enable two!
```

### Rule 2: Must Match Your Hardware

The defines **must match** the physical camera you have connected. If you have an OV2640 but define OV5642, it won't work.

---

## 🔄 Changing Cameras

If you're using a **different camera module**, edit this file:

### Example: Using OV2640 (2MP) Instead

```cpp
// Comment out OV5642
//#define OV5642_CAM
//#define OV5642_MINI_5MP

// Uncomment OV2640
#define OV2640_CAM
```

### Available Options

| Camera | Resolution | Define |
|--------|------------|--------|
| OV2640 | 2 MP | `OV2640_CAM` |
| OV3640 | 3 MP | `OV3640_CAM` |
| OV5640 | 5 MP | `OV5640_CAM` |
| **OV5642** | **5 MP** | **`OV5642_CAM`** (ours) |
| OV7660 | VGA | `OV7660_CAM` |
| OV7670 | VGA | `OV7670_CAM` |

---

## 🔧 After Changing

If you change this file:

1. **Save the file**
2. **Clean build** — Delete old compiled files
3. **Rebuild** — Recompile everything
4. **Upload** — Flash to ESP32

In PlatformIO:
```
Terminal → Run Task → PlatformIO: Clean
Terminal → Run Task → PlatformIO: Build
Terminal → Run Task → PlatformIO: Upload
```

---

## ❓ When to Edit This File

| Situation | Action |
|-----------|--------|
| Using OV5642 (default) | No changes needed |
| Using different ArduCAM module | Uncomment correct camera |
| Getting "camera not detected" errors | Verify this matches your hardware |
| Trying to reduce code size | This is already optimized |

---

## 📖 Technical Note: Header Guards

The `#ifndef` / `#define` / `#endif` pattern is called a **header guard**:

```cpp
#ifndef MEMORYSAVER_H    // If MEMORYSAVER_H is not defined...
#define MEMORYSAVER_H    // Define it...

// ... file contents ...

#endif                   // End the if
```

This prevents the file from being included multiple times, which would cause errors.

---

## 📚 Continue Reading

- **[main.cpp Walkthrough](main-cpp-walkthrough.md)** — How the camera code uses these defines
- **[config.h Explained](config-h-explained.md)** — More configuration options

