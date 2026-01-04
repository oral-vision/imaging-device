# 📡 WiFi and Networking Basics

This guide explains how wireless networking works and how our camera device communicates with the Raspberry Pi server.

---

## 🌐 What Is WiFi?

**WiFi** is a technology that allows devices to communicate wirelessly using radio waves, typically in the 2.4 GHz or 5 GHz frequency bands.

```
┌─────────────────────────────────────────────────────────────┐
│                    HOW WIFI WORKS                            │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│   Device A                              Device B             │
│   ┌───────┐                             ┌───────┐           │
│   │ WiFi  │ ~~~~~~ radio waves ~~~~~~▶ │ WiFi  │           │
│   │ chip  │ ◀~~~~~ radio waves ~~~~~~~ │ chip  │           │
│   └───────┘                             └───────┘           │
│                                                              │
│   • Data is converted to radio signals                       │
│   • Signals travel through air (no wires needed)             │
│   • Range: typically 10-50 meters indoors                    │
│   • Speed: up to several hundred Mbps                        │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

### WiFi vs. Other Wireless Technologies

| Technology | Range | Speed | Use Case |
|------------|-------|-------|----------|
| **WiFi** | 10-100m | Fast (Mbps) | Internet, file transfer |
| Bluetooth | 1-10m | Slow (Kbps-Mbps) | Headphones, keyboards |
| Cellular (4G/5G) | Kilometers | Fast | Mobile phones |
| NFC | Centimeters | Slow | Contactless payment |

**Our project uses WiFi** because we need to transfer images (tens of KB) quickly over short distances.

---

## 🏠 Access Point vs. Station Mode

WiFi devices can operate in two modes:

### Station Mode (STA)

A device that **connects to** an existing network:

```
┌─────────────────────────────────────────────────────────────┐
│                    STATION MODE                              │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│                      ┌──────────────┐                        │
│                      │   Router /   │                        │
│                      │ Access Point │                        │
│                      └──────┬───────┘                        │
│                             │                                │
│              ┌──────────────┼──────────────┐                 │
│              │              │              │                 │
│              ▼              ▼              ▼                 │
│        ┌──────────┐   ┌──────────┐   ┌──────────┐           │
│        │  Phone   │   │  Laptop  │   │   ESP32  │           │
│        │  (STA)   │   │  (STA)   │   │  (STA)   │           │
│        └──────────┘   └──────────┘   └──────────┘           │
│                                                              │
│   All devices connect TO the access point                    │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

### Access Point Mode (AP)

A device that **creates** a network for others to join:

```
┌─────────────────────────────────────────────────────────────┐
│                  ACCESS POINT MODE                           │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│                    ┌────────────────┐                        │
│                    │  Raspberry Pi  │                        │
│                    │     (AP)       │                        │
│                    │  "OralVisionAP"│                        │
│                    └───────┬────────┘                        │
│                            │                                 │
│                    Creates network                           │
│                            │                                 │
│                            ▼                                 │
│                    ┌──────────────┐                          │
│                    │   ESP32-C6   │                          │
│                    │    (STA)     │                          │
│                    │  Connects    │                          │
│                    └──────────────┘                          │
│                                                              │
│   The Pi creates a network; ESP32 connects to it             │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

### Our Project's Setup

```
┌─────────────────────────────────────────────────────────────┐
│              OUR NETWORK CONFIGURATION                       │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│   Raspberry Pi 5                                             │
│   ┌────────────────────────────────────────────┐            │
│   │  Mode: Access Point (AP)                   │            │
│   │  Creates network: "OralVisionAP"           │            │
│   │  Password: "oralvision2026"                │            │
│   │  IP Address: 192.168.4.1 (fixed)           │            │
│   └────────────────────────────────────────────┘            │
│                          │                                   │
│                     WiFi Network                             │
│                          │                                   │
│   ESP32-C6                                                   │
│   ┌────────────────────────────────────────────┐            │
│   │  Mode: Station (STA)                       │            │
│   │  Connects to: "OralVisionAP"               │            │
│   │  IP Address: 192.168.4.x (assigned by Pi)  │            │
│   └────────────────────────────────────────────┘            │
│                                                              │
│   ✓ No external router needed                               │
│   ✓ No internet required                                    │
│   ✓ Works anywhere                                          │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

---

## 🔢 IP Addresses Explained

An **IP address** is a numerical identifier for a device on a network, like a street address for mail delivery.

### IPv4 Format

```
192.168.4.1
 │   │   │ │
 │   │   │ └── Host number (specific device)
 │   │   └──── Subnet (group of devices)
 │   └──────── 
 └──────────── Network identifier
```

### Private vs. Public IP Addresses

| Type | Range | Use |
|------|-------|-----|
| Private | 192.168.x.x, 10.x.x.x, 172.16-31.x.x | Local networks |
| Public | Everything else | Internet-facing |

**Our network uses private addresses** (192.168.4.x) because it's a local network with no internet connection.

### Our IP Address Scheme

```
┌─────────────────────────────────────────────────────────────┐
│              IP ADDRESS ASSIGNMENT                           │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│   192.168.4.1   ← Raspberry Pi (Access Point)               │
│                   Always this address (static)               │
│                                                              │
│   192.168.4.10  ← First device that connects                │
│   192.168.4.11  ← Second device that connects               │
│   ...                                                        │
│   192.168.4.50  ← Last available address                    │
│                                                              │
│   The Pi assigns addresses automatically using DHCP          │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

### Ports: Apartment Numbers

If an IP address is a building address, a **port** is the apartment number:

```
192.168.4.1:5000
     │        │
     │        └── Port 5000 (Flask server)
     └─────────── IP Address (Raspberry Pi)
```

Common ports:
- 80: HTTP (web)
- 443: HTTPS (secure web)
- 22: SSH (remote terminal)
- 5000: Common for development servers (our Flask app)

---

## 🔐 SSID and Password

### SSID (Service Set Identifier)

The **name** of a WiFi network. When you look at available networks on your phone, you see SSIDs.

```
Our SSID: "OralVisionAP"
```

### Password (PSK)

The **Pre-Shared Key** that authenticates devices. Only devices with the correct password can join.

```
Our Password: "oralvision2026"
```

### In Our Code

```cpp
// ESP32 configuration (config.h)
#define WIFI_SSID "OralVisionAP"
#define WIFI_PASSWORD "oralvision2026"
```

```bash
# Raspberry Pi configuration (setup_ap.sh)
AP_SSID="OralVisionAP"
AP_PASSWORD="oralvision2026"
```

**Important:** These must match exactly (case-sensitive)!

---

## 🔄 DHCP: Automatic IP Assignment

**DHCP (Dynamic Host Configuration Protocol)** automatically assigns IP addresses to devices when they connect.

```
┌─────────────────────────────────────────────────────────────┐
│                    DHCP PROCESS                              │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│   1. ESP32 connects to "OralVisionAP"                        │
│                                                              │
│   2. ESP32: "I need an IP address!"                          │
│      │                                                       │
│      └──────────▶ Raspberry Pi (DHCP Server)                │
│                                                              │
│   3. Raspberry Pi: "Here's 192.168.4.10"                     │
│      │                                                       │
│      └──────────▶ ESP32                                     │
│                                                              │
│   4. ESP32 now has IP address 192.168.4.10                   │
│      Can communicate on the network!                         │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

The Raspberry Pi runs a DHCP server automatically when configured as an access point.

---

## 📬 How Data Travels: Packets

Data is sent in **packets** (small chunks):

```
┌─────────────────────────────────────────────────────────────┐
│                    DATA PACKET                               │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│   ┌─────────────────────────────────────────────────────┐   │
│   │ HEADER                                              │   │
│   │ • Source IP: 192.168.4.10                          │   │
│   │ • Destination IP: 192.168.4.1                      │   │
│   │ • Source Port: 54321                               │   │
│   │ • Destination Port: 5000                           │   │
│   │ • Packet sequence number                           │   │
│   │ • Checksum (error detection)                       │   │
│   └─────────────────────────────────────────────────────┘   │
│   ┌─────────────────────────────────────────────────────┐   │
│   │ PAYLOAD                                             │   │
│   │                                                     │   │
│   │ [Actual data - part of image, HTTP request, etc.]  │   │
│   │                                                     │   │
│   └─────────────────────────────────────────────────────┘   │
│                                                              │
│   Large files are split into many packets, sent             │
│   separately, and reassembled at the destination.            │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

---

## 📶 WiFi Signal Strength

Signal strength affects reliability:

| Strength (dBm) | Quality | What to Expect |
|----------------|---------|----------------|
| -30 to -50 | Excellent | Fast, reliable |
| -50 to -60 | Good | Works well |
| -60 to -70 | Fair | May have occasional issues |
| -70 to -80 | Weak | Slow, may disconnect |
| Below -80 | Very weak | Unreliable |

### In Our Code

```cpp
// Check signal strength
debugPrintf("Signal Strength: %d dBm", WiFi.RSSI());
```

**Tip:** Keep the ESP32 within a few meters of the Raspberry Pi for reliable operation.

---

## 🔧 WiFi Connection Process

Here's what happens when the ESP32 connects:

```
┌─────────────────────────────────────────────────────────────┐
│               WIFI CONNECTION SEQUENCE                       │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│   ESP32 Code:                                                │
│   ──────────                                                │
│   WiFi.mode(WIFI_STA);                                      │
│   WiFi.begin("OralVisionAP", "oralvision2026");             │
│                                                              │
│   What Happens:                                              │
│   ─────────────                                             │
│                                                              │
│   1. SCAN                                                    │
│      ESP32 scans for networks, finds "OralVisionAP"         │
│                                                              │
│   2. AUTHENTICATE                                            │
│      ESP32 sends password to Raspberry Pi                    │
│      Pi verifies password is correct                         │
│                                                              │
│   3. ASSOCIATE                                               │
│      Pi accepts ESP32 into the network                       │
│                                                              │
│   4. DHCP                                                    │
│      Pi assigns IP address to ESP32                          │
│                                                              │
│   5. CONNECTED!                                              │
│      WiFi.status() returns WL_CONNECTED                      │
│      WiFi.localIP() returns assigned IP                      │
│                                                              │
│   Time: Typically 2-5 seconds                                │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

### Connection Code Explained

```cpp
void setupWiFi() {
    // Set ESP32 to Station mode (client, not access point)
    WiFi.mode(WIFI_STA);
    
    // Start connection attempt
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    
    // Wait for connection (up to 15 seconds)
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 30) {
        delay(500);  // Wait half a second
        attempts++;
    }
    
    // Check if connected
    if (WiFi.status() == WL_CONNECTED) {
        // Success! Print our IP address
        Serial.println(WiFi.localIP());
    } else {
        // Failed to connect
        Serial.println("Connection failed!");
    }
}
```

---

## 🌍 Why No Internet Is Needed

Our system is **completely self-contained**:

```
┌─────────────────────────────────────────────────────────────┐
│           SELF-CONTAINED NETWORK                             │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│   Traditional Setup (requires internet):                     │
│                                                              │
│   [ESP32] ──▶ [Router] ──▶ [Internet] ──▶ [Cloud Server]   │
│                                                              │
│   Problems:                                                  │
│   • Needs working internet                                   │
│   • Depends on external services                             │
│   • Security concerns (data leaves building)                 │
│   • Latency from round-trip to cloud                        │
│                                                              │
│   ─────────────────────────────────────────────────────────  │
│                                                              │
│   Our Setup (no internet):                                   │
│                                                              │
│   [ESP32] ──▶ [Raspberry Pi]                                │
│                   │                                          │
│                   └──▶ [Saved Images]                       │
│                                                              │
│   Benefits:                                                  │
│   ✓ Works anywhere (clinic, remote location)                │
│   ✓ No internet bills or dependencies                       │
│   ✓ Data stays local (privacy)                              │
│   ✓ Fast (no internet latency)                              │
│   ✓ Reliable (no internet outages)                          │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

---

## 🛡️ Security Considerations

Our network is reasonably secure because:

1. **Isolated network** — Not connected to internet, can't be attacked remotely
2. **Password protected** — Only devices with password can join
3. **Short range** — Must be physically close to access
4. **No sensitive data transmitted** — Images are medical but not personal identifiers

**For production medical use**, consider:
- Stronger passwords
- WPA3 encryption (if hardware supports it)
- Physical security of the Raspberry Pi
- Encrypted storage for saved images

---

## 🎯 Key Takeaways

1. **WiFi uses radio waves** — No physical cables needed

2. **Access Point creates a network; Station connects to one** — Pi is AP, ESP32 is STA

3. **IP addresses identify devices** — Like street addresses for computers

4. **DHCP assigns IP addresses automatically** — ESP32 gets an address when it connects

5. **Our network is self-contained** — No router or internet needed

6. **Signal strength matters** — Keep devices within a few meters

---

## 📚 Continue Learning

- **[Client-Server Communication](client-server-communication.md)** — How HTTP requests work
- **[Access Point Setup](../06-setup-guides/access-point-setup.md)** — Configure the Raspberry Pi
- **[Troubleshooting](../08-appendices/troubleshooting-guide.md)** — WiFi connection problems

