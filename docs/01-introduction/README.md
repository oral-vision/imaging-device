# 📷 Oral Cancer Detection Camera System

## Welcome!

Welcome to the documentation for the **Oral Cancer Detection Camera System**. This guide will help you understand, set up, and use a medical imaging device designed to capture images of the oral cavity for cancer screening.

---

## 🎯 What Is This Project?

This project is a **do-it-yourself medical imaging system** that:

1. **Captures high-quality images** of the inside of a patient's mouth using a small camera
2. **Sends those images wirelessly** to a nearby computer (Raspberry Pi)
3. **Saves the images** for later review or analysis
4. **Can run machine learning models** to help detect signs of oral cancer

Think of it like a wireless dental camera that automatically saves photos to a computer for analysis.

---

## 🧩 The Two Main Parts

### Part 1: The Camera Device (ESP32-C6 + ArduCAM)

This is a small, handheld device containing:
- A **tiny computer** (ESP32-C6 microcontroller) about the size of a postage stamp
- A **5-megapixel camera** (ArduCAM OV5642) that takes the photos
- A **button** that the operator presses to capture images

When you hold the button down, it continuously takes pictures and sends them wirelessly.

### Part 2: The Server (Raspberry Pi 5)

This is a small computer (about the size of a credit card) that:
- Creates its own **WiFi network** (no internet or router needed!)
- **Receives images** from the camera device
- **Saves images** with timestamps to a folder
- Can **run AI models** to analyze the images for cancer indicators

---

## 👥 Who Is This Documentation For?

This documentation is designed for **beginners** who may have:

| Background | This guide will help you... |
|------------|----------------------------|
| **No programming experience** | Understand what each piece of code does |
| **No electronics experience** | Learn how to connect the hardware safely |
| **Some programming experience** | Understand the specific technologies used |
| **Medical/research background** | Get the system running for your research |

We explain everything from the ground up—no prior knowledge assumed!

---

## 📚 What You'll Learn

By reading this documentation, you will understand:

1. **How microcontrollers work** — What the ESP32-C6 is and how it runs code
2. **How digital cameras capture images** — The basics of image sensors
3. **How WiFi networking works** — How devices communicate wirelessly
4. **How web servers work** — How the Raspberry Pi receives and stores images
5. **How to wire electronics** — Connecting components safely
6. **How to program the system** — Uploading code to the devices
7. **How to use the system** — Daily operation and troubleshooting

---

## 📋 Prerequisites

Before starting, you should have:

### Required
- ✅ A computer (Windows, Mac, or Linux) for programming
- ✅ The hardware components (see [Components List](../03-hardware-guide/components-list.md))
- ✅ A USB cable to connect the ESP32-C6 to your computer
- ✅ Basic comfort using a computer and installing software

### Helpful but Not Required
- 💡 Basic understanding of what "code" or "programming" means
- 💡 Familiarity with the command line / terminal
- 💡 Experience with Python (for server modifications)

---

## 🗺️ How to Use This Documentation

We recommend reading in this order:

### Step 1: Understand the Concepts (2-3 hours)
Start with the foundational knowledge:
1. [Glossary](glossary.md) — Learn the vocabulary
2. [Architecture Overview](architecture-overview.md) — See the big picture
3. [Concepts Section](../02-concepts/) — Understand how things work

### Step 2: Set Up the Hardware (2-3 hours)
Build the physical device:
1. [Components List](../03-hardware-guide/components-list.md) — What to buy
2. [Wiring Tutorial](../03-hardware-guide/wiring-tutorial.md) — How to connect

### Step 3: Set Up the Software (2-3 hours)
Get the code running:
1. [Development Environment](../06-setup-guides/development-environment.md) — Prepare your computer
2. [Raspberry Pi Setup](../06-setup-guides/raspberry-pi-setup.md) — Set up the server
3. [ESP32 Programming](../06-setup-guides/esp32-programming.md) — Upload the firmware

### Step 4: Start Using the System
Begin capturing images:
1. [Quick Start](../07-using-the-system/quick-start.md) — Get running fast
2. [Daily Operation](../07-using-the-system/daily-operation.md) — Regular use

### Step 5: Go Deeper (Optional)
Understand the code in detail:
1. [Firmware Explained](../04-firmware-explained/) — ESP32 code walkthrough
2. [Server Explained](../05-server-explained/) — Python server walkthrough

---

## ⏱️ Time Estimates

| Task | Time Needed |
|------|-------------|
| Reading foundational concepts | 2-3 hours |
| Ordering and receiving parts | 1-2 weeks |
| Assembling hardware | 1-2 hours |
| Setting up software | 2-3 hours |
| First successful image capture | 30 minutes |
| Understanding all the code | 4-6 hours |

**Total time to a working system:** About 1-2 days of active work (after parts arrive)

---

## 🆘 Getting Help

If you get stuck:

1. **Check the [Troubleshooting Guide](../08-appendices/troubleshooting-guide.md)** — Common problems and solutions
2. **Read the [FAQ](../08-appendices/faq.md)** — Frequently asked questions
3. **Review the relevant section** — The answer might be in the docs
4. **Check your wiring** — 90% of hardware issues are loose connections

---

## 📁 Documentation Map

```
docs/
├── 01-introduction/          ← YOU ARE HERE
│   ├── README.md             ← Start here!
│   ├── glossary.md           ← Technical terms explained
│   └── architecture-overview.md
│
├── 02-concepts/              ← Background knowledge
│   ├── how-microcontrollers-work.md
│   ├── camera-and-image-basics.md
│   ├── wifi-and-networking-basics.md
│   └── client-server-communication.md
│
├── 03-hardware-guide/        ← Building the device
│   ├── components-list.md
│   ├── wiring-tutorial.md
│   └── troubleshooting-hardware.md
│
├── 04-firmware-explained/    ← ESP32 code explained
│   ├── overview.md
│   ├── config-h-explained.md
│   ├── main-cpp-walkthrough.md
│   └── memorysaver-explained.md
│
├── 05-server-explained/      ← Python server explained
│   ├── overview.md
│   ├── app-py-walkthrough.md
│   ├── api-endpoints.md
│   └── integrating-ml-models.md
│
├── 06-setup-guides/          ← Getting things running
│   ├── development-environment.md
│   ├── raspberry-pi-setup.md
│   ├── esp32-programming.md
│   └── access-point-setup.md
│
├── 07-using-the-system/      ← Daily operation
│   ├── quick-start.md
│   ├── daily-operation.md
│   └── viewing-captured-images.md
│
└── 08-appendices/            ← Reference material
    ├── faq.md
    ├── troubleshooting-guide.md
    └── further-learning.md
```

---

## ✨ Let's Get Started!

Ready to begin? Start with the **[Glossary](glossary.md)** to learn the vocabulary, then move on to the **[Architecture Overview](architecture-overview.md)** to see how everything fits together.

Happy building! 🔧📸

