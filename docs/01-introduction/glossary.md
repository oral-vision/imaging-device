# 📖 Glossary of Technical Terms

This glossary explains all the technical terms used in this documentation. Terms are organized by category for easy reference. If you encounter an unfamiliar word, look it up here!

---

## 🔌 Hardware Terms

### Microcontroller
A **tiny computer on a single chip**. Unlike your laptop or phone, a microcontroller is designed to do one specific task repeatedly. It has a processor, memory, and input/output pins all in one small package. The ESP32-C6 in this project is a microcontroller.

**Analogy:** If a laptop is like a Swiss Army knife (can do many things), a microcontroller is like a dedicated screwdriver (does one thing well).

---

### ESP32-C6
The specific **microcontroller** we use in this project, made by Espressif. The "ESP32" part means it's from the ESP32 family of chips. The "C6" indicates it uses the newer RISC-V processor architecture. Key features:
- Built-in WiFi capability
- Low power consumption
- Enough processing power to handle images

---

### XIAO ESP32-C6
A **development board** made by Seeed Studio that contains the ESP32-C6 chip plus supporting components (USB connector, voltage regulator, etc.). It's small (about 21mm × 17.5mm) and easy to use.

**Why we use it:** It's tiny, has good WiFi, and is easy to program.

---

### ArduCAM OV5642
The **camera module** used in this project. "ArduCAM" is the brand/company. "OV5642" is the specific image sensor chip inside, which can capture 5-megapixel images.

---

### GPIO (General Purpose Input/Output)
**Pins on a microcontroller** that can either:
- **Output:** Send electrical signals (turn things on/off)
- **Input:** Read electrical signals (detect button presses, sensor data)

Think of GPIO pins as the microcontroller's hands—they're how it interacts with the physical world.

**Example:** GPIO0 is used to detect when the button is pressed.

---

### Pin
A physical **metal connector** on a chip or board. Pins are how you connect wires to a component. Each pin typically has a specific function or number.

---

### Pull-up Resistor
An electrical component (or internal feature) that **keeps a pin at a "high" voltage by default**. When you connect a button, the button pulls it "low" when pressed. This prevents the pin from having an undefined "floating" state.

**In our project:** We use the ESP32-C6's internal pull-up resistor for the button, so no external resistor is needed.

---

### Breadboard
A **plastic board with holes** used for building temporary electronic circuits without soldering. Components and wires push into the holes, which are connected in rows underneath.

---

### Raspberry Pi 5
A **small, affordable computer** about the size of a credit card. Unlike a microcontroller, it runs a full operating system (Linux). In this project, it acts as the server that receives and stores images.

---

## 🔗 Communication Protocols

### SPI (Serial Peripheral Interface)
A **method for chips to communicate** using 4 wires:
1. **MOSI** (Master Out, Slave In) — Data from microcontroller to device
2. **MISO** (Master In, Slave Out) — Data from device to microcontroller
3. **SCK/SCLK** (Serial Clock) — Timing signal
4. **CS** (Chip Select) — Which device to talk to

**Used for:** Transferring image data quickly from the camera to the ESP32.

**Analogy:** Like a two-way walkie-talkie with a timer that keeps everyone synchronized.

---

### I2C (Inter-Integrated Circuit)
A **method for chips to communicate** using only 2 wires:
1. **SDA** (Serial Data) — Data goes both ways on this wire
2. **SCL** (Serial Clock) — Timing signal

**Used for:** Configuring camera settings (like resolution and format).

**Analogy:** Like a telephone conversation where you take turns speaking on the same line.

**Pronunciation:** "I-squared-C" or "I-two-C"

---

### WiFi
**Wireless networking technology** that allows devices to communicate without physical cables. Uses radio waves in the 2.4 GHz or 5 GHz frequency bands.

---

### HTTP (Hypertext Transfer Protocol)
The **language** that web browsers and servers use to communicate. When you visit a website, your browser sends HTTP requests, and the server sends HTTP responses.

---

### HTTP POST
A type of HTTP request used to **send data to a server**. When our camera sends an image, it uses a POST request.

**Contrast:** HTTP GET is used to retrieve data (like loading a webpage).

---

## 🌐 Networking Terms

### IP Address
A **numerical address** that identifies a device on a network. Like a street address for your house, but for computers.

**Example:** `192.168.4.1` is the Raspberry Pi's IP address in our system.

**Format:** Four numbers (0-255) separated by dots.

---

### Access Point (AP)
A device that **creates a WiFi network** for other devices to connect to. Your home router is an access point. In our project, the Raspberry Pi acts as an access point.

**Why we use it:** We don't need an external router or internet connection. The Pi creates its own network just for our camera.

---

### Station (STA)
A device that **connects to** a WiFi network (the opposite of an access point). In our project, the ESP32-C6 operates in Station mode, connecting to the Pi's network.

---

### SSID (Service Set Identifier)
The **name of a WiFi network**. When you see "OralVisionAP" in your phone's WiFi list, that's the SSID.

---

### DHCP (Dynamic Host Configuration Protocol)
A system that **automatically assigns IP addresses** to devices when they connect to a network. The Raspberry Pi runs a DHCP server to give the ESP32 an IP address.

---

### Port
A **number that identifies a specific service** on a computer. Think of the IP address as the building address and the port as the apartment number.

**Example:** Our Flask server runs on port 5000, so the full address is `192.168.4.1:5000`.

**Common ports:** 80 (websites), 443 (secure websites), 5000 (common for development servers)

---

## 💻 Software & Programming Terms

### Firmware
**Software that runs on a microcontroller**. Unlike apps on your phone, firmware is typically loaded once and runs continuously. The code in `main.cpp` becomes firmware when uploaded to the ESP32.

---

### Arduino
An **open-source platform** for building electronics projects. It includes:
- Development boards (like Arduino Uno)
- Programming language (simplified C++)
- Software (Arduino IDE)

**In our project:** We use the Arduino programming framework, even though we're using an ESP32 (not an Arduino board).

---

### PlatformIO
A **professional development platform** for embedded systems (microcontrollers). It's an alternative to the Arduino IDE with more features. We use it as an extension in VS Code or Cursor.

---

### IDE (Integrated Development Environment)
A **software application** for writing code. It combines a text editor with tools for compiling and uploading code. Examples: VS Code, Cursor, Arduino IDE.

---

### Compile
The process of **translating code** you write (human-readable) into machine code (that the microcontroller can execute).

---

### Upload / Flash
**Sending compiled code** to a microcontroller. The code is stored in the microcontroller's memory and runs automatically when powered on.

---

### Library
**Pre-written code** that you can use in your project. Instead of writing code to talk to the camera from scratch, we use the ArduCAM library.

**Example:** `#include <ArduCAM.h>` adds the ArduCAM library to our code.

---

### Flask
A **Python web framework** for creating web servers. It's lightweight and easy to use. Our Raspberry Pi server uses Flask.

---

### API (Application Programming Interface)
A defined way for **programs to communicate** with each other. Our Flask server provides an API that the ESP32 uses to upload images.

---

### Endpoint
A specific **URL path** that an API responds to. 

**Example:** `/upload` is an endpoint on our server that accepts image uploads.

---

### JSON (JavaScript Object Notation)
A **format for structuring data** as text. It uses curly braces `{}` and is easy for both humans and computers to read.

**Example:**
```json
{
  "success": true,
  "filename": "capture_001.jpg",
  "message": "Image saved"
}
```

---

### Multipart Form Data
A **format for sending files** over HTTP. It allows you to send both text data and binary files (like images) in a single request.

---

## 📷 Camera & Image Terms

### Resolution
The **size of an image** measured in pixels (width × height). Higher resolution means more detail but larger file sizes.

**Examples in our project:**
- 640×480 (VGA) — Good balance of quality and speed
- 2592×1944 (5MP) — Maximum quality, larger files

---

### Megapixel
**One million pixels**. A 5-megapixel camera captures images with approximately 5 million pixels (e.g., 2592 × 1944 = 5,038,848 pixels).

---

### JPEG
A **compressed image format**. JPEG makes image files smaller by removing some detail that humans typically don't notice. Most photos on the internet are JPEG.

**File extension:** `.jpg` or `.jpeg`

---

### FIFO (First In, First Out)
A **type of memory buffer** where data comes out in the same order it went in—like a queue at a store. The camera uses a FIFO buffer to temporarily store image data before the microcontroller reads it.

---

### Image Sensor
The **chip inside a camera** that converts light into electrical signals (which become digital image data). The OV5642 is our image sensor.

---

## 🔧 Programming Concepts

### Variable
A **named container** for storing data in a program. 

**Example:** `captureSequence` is a variable that counts how many images we've taken.

---

### Function
A **reusable block of code** that performs a specific task. Functions have names and can accept inputs (parameters) and return outputs.

**Example:** `captureImage()` is a function that takes a photo and returns true/false.

---

### Loop
Code that **runs repeatedly**. In Arduino programming, the `loop()` function runs over and over forever.

---

### Callback / Interrupt
A **function that runs automatically** when something happens (like a button press). Though we use polling (checking repeatedly) in our project instead.

---

### Debouncing
A technique to **handle button "bounce"**. When you press a physical button, the electrical contact actually bounces rapidly for a few milliseconds, potentially causing multiple triggers. Debouncing ignores these rapid changes.

---

### Serial Monitor
A **tool for seeing text output** from a microcontroller. It displays messages sent via USB, useful for debugging.

**Baud rate:** The speed of communication, measured in bits per second. We use 115200 baud.

---

### Debug / Debugging
The process of **finding and fixing errors** in code. Debug messages are text outputs that help you understand what the code is doing.

---

## 📡 System Terms

### Server
A **computer or program** that provides services to other programs (clients). Our Raspberry Pi runs a server that receives images.

---

### Client
A **computer or program** that requests services from a server. The ESP32 is a client that sends images to the server.

---

### Request
A **message from a client to a server** asking for something. 

**Example:** "Please save this image" (POST request to /upload)

---

### Response
A **message from a server to a client** answering a request.

**Example:** "Image saved successfully" (JSON response with success: true)

---

### Timeout
A **time limit** for an operation. If it takes too long, the operation fails instead of waiting forever.

**Example:** Our HTTP client has a 10-second timeout—if the server doesn't respond in 10 seconds, it gives up.

---

## 🔍 Quick Reference Table

| Term | One-Line Definition |
|------|---------------------|
| Microcontroller | Tiny single-purpose computer on a chip |
| GPIO | Programmable pins for input/output |
| SPI | Fast 4-wire communication protocol |
| I2C | Simple 2-wire communication protocol |
| WiFi | Wireless network technology |
| IP Address | Network address (like 192.168.4.1) |
| Access Point | Device that creates a WiFi network |
| SSID | Name of a WiFi network |
| HTTP | Protocol for web communication |
| POST | HTTP method for sending data |
| Flask | Python web server framework |
| API | Interface for programs to communicate |
| Endpoint | Specific URL that handles requests |
| JSON | Text format for structured data |
| JPEG | Compressed image format |
| FIFO | First-in-first-out buffer |
| Firmware | Software on a microcontroller |
| Library | Pre-written reusable code |
| Compile | Convert code to machine instructions |
| Upload/Flash | Send code to microcontroller |

---

## 📚 Still Confused?

If a term still doesn't make sense after reading this glossary:

1. Try reading it in context in the main documentation
2. Check the [Concepts Section](../02-concepts/) for deeper explanations
3. Search the term online with "for beginners" added
4. See [Further Learning](../08-appendices/further-learning.md) for educational resources

