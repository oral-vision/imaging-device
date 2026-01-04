# 📡 Access Point Setup Explained

This guide explains how the WiFi Access Point works and how to customize it.

---

## 🤔 What Is an Access Point?

An **Access Point (AP)** creates a WiFi network that other devices can connect to. In our system:

- **Raspberry Pi** creates the network (AP mode)
- **ESP32** connects to that network (Station mode)
- No external router or internet needed

```
┌─────────────────────────────────────────────────────────────┐
│                   NETWORK ARCHITECTURE                       │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│                ┌───────────────────┐                         │
│                │   Raspberry Pi    │                         │
│                │                   │                         │
│                │  Access Point     │                         │
│                │  "OralVisionAP"   │                         │
│                │  192.168.4.1      │                         │
│                └─────────┬─────────┘                         │
│                          │                                   │
│                    WiFi Network                              │
│                          │                                   │
│                ┌─────────┴─────────┐                         │
│                │     ESP32-C6     │                         │
│                │                   │                         │
│                │  Station Mode     │                         │
│                │  192.168.4.x      │                         │
│                └───────────────────┘                         │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

---

## 📜 The Setup Script Explained

The `setup_ap.sh` script configures everything. Let's break it down:

### Script Header

```bash
#!/bin/bash
set -e  # Exit on any error
```

- `#!/bin/bash` — Use bash shell
- `set -e` — Stop if any command fails

### Configuration Variables

```bash
AP_SSID="OralVisionAP"
AP_PASSWORD="oralvision2026"
AP_IP="192.168.4.1"
AP_SUBNET="192.168.4.0/24"
DHCP_RANGE_START="192.168.4.10"
DHCP_RANGE_END="192.168.4.50"
WIFI_INTERFACE="wlan0"
```

| Variable | Purpose | Default |
|----------|---------|---------|
| `AP_SSID` | Network name | OralVisionAP |
| `AP_PASSWORD` | Network password | oralvision2026 |
| `AP_IP` | Pi's IP address | 192.168.4.1 |
| `DHCP_RANGE_*` | IPs for connecting devices | 192.168.4.10-50 |
| `WIFI_INTERFACE` | WiFi hardware | wlan0 |

### Root Check

```bash
if [ "$EUID" -ne 0 ]; then
    echo "ERROR: Please run as root (sudo bash setup_ap.sh)"
    exit 1
fi
```

Network configuration requires administrator privileges.

### NetworkManager Check

```bash
if ! command -v nmcli &> /dev/null; then
    echo "ERROR: NetworkManager (nmcli) not found."
    exit 1
fi
```

The script uses NetworkManager (standard on Raspberry Pi OS Bookworm+).

### Remove Old Configuration

```bash
nmcli connection delete "$AP_SSID" 2>/dev/null || true
```

Deletes any existing configuration with the same name (won't error if none exists).

### Create Access Point

```bash
nmcli connection add type wifi ifname "$WIFI_INTERFACE" con-name "$AP_SSID" \
    autoconnect yes ssid "$AP_SSID" \
    -- wifi.mode ap \
    wifi.band bg \
    wifi-sec.key-mgmt wpa-psk \
    wifi-sec.psk "$AP_PASSWORD" \
    ipv4.method shared \
    ipv4.addresses "$AP_IP/24"
```

| Option | Meaning |
|--------|---------|
| `type wifi` | WiFi connection type |
| `ifname wlan0` | Use WiFi interface |
| `autoconnect yes` | Start on boot |
| `wifi.mode ap` | Access Point mode |
| `wifi.band bg` | 2.4 GHz band |
| `wifi-sec.key-mgmt wpa-psk` | WPA2 security |
| `wifi-sec.psk` | The password |
| `ipv4.method shared` | Enable NAT/DHCP |
| `ipv4.addresses` | Pi's IP address |

### Activate

```bash
nmcli connection up "$AP_SSID"
```

Starts the access point immediately.

---

## ⚙️ Customizing Settings

### Change Network Name (SSID)

1. Edit `server/setup_ap.sh`:
   ```bash
   AP_SSID="MyCustomNetwork"
   ```

2. Update ESP32 `config.h`:
   ```cpp
   #define WIFI_SSID "MyCustomNetwork"
   ```

3. Re-run setup on Pi:
   ```bash
   sudo bash setup_ap.sh
   ```

4. Re-upload firmware to ESP32

### Change Password

1. Edit `server/setup_ap.sh`:
   ```bash
   AP_PASSWORD="MySecurePassword123"
   ```

2. Update ESP32 `config.h`:
   ```cpp
   #define WIFI_PASSWORD "MySecurePassword123"
   ```

3. Re-run setup and re-upload firmware

**Requirements:**
- Minimum 8 characters
- WPA2 security

### Change IP Address

1. Edit `server/setup_ap.sh`:
   ```bash
   AP_IP="192.168.5.1"
   ```

2. Update ESP32 `config.h`:
   ```cpp
   #define SERVER_IP "192.168.5.1"
   ```

3. Re-run setup and re-upload firmware

**Note:** Keep the same subnet pattern (e.g., 192.168.X.1).

---

## 🔧 Managing the Access Point

### Check Status

```bash
# Is it active?
nmcli connection show --active | grep OralVisionAP

# Detailed info
nmcli connection show OralVisionAP

# Interface status
nmcli device show wlan0
```

### Start Access Point

```bash
sudo nmcli connection up OralVisionAP
```

### Stop Access Point

```bash
sudo nmcli connection down OralVisionAP
# or
bash ~/server/stop_ap.sh
```

### Delete Configuration

```bash
sudo nmcli connection delete OralVisionAP
```

### See Connected Devices

```bash
# ARP table shows connected devices
arp -a

# Example output:
# ? (192.168.4.10) at aa:bb:cc:dd:ee:ff [ether] on wlan0
```

---

## 🔒 Security Considerations

### Current Security Level

- ✅ WPA2 encryption
- ✅ Password required
- ✅ Isolated network (no internet)
- ⚠️ Default password (change for production)
- ⚠️ No client isolation

### For Production Use

**Change default password:**
```bash
AP_PASSWORD="$(openssl rand -base64 12)"  # Random password
```

**Consider WPA3 (if supported):**
```bash
wifi-sec.key-mgmt sae  # WPA3
```

**Physical security:**
- Control physical access to Pi
- Monitor for unauthorized devices

---

## ❌ Troubleshooting AP Issues

### "Connection not found"

The AP wasn't created. Re-run setup:
```bash
sudo bash setup_ap.sh
```

### "WiFi blocked"

```bash
# Check
rfkill list

# Unblock
sudo rfkill unblock wifi
```

### "Interface not found"

```bash
# Check interface name
nmcli device status

# If different from wlan0, update script:
WIFI_INTERFACE="wlan1"  # or whatever it shows
```

### "Another connection using wlan0"

```bash
# See what's using it
nmcli connection show --active

# Disconnect other connections
sudo nmcli connection down <other-connection-name>
```

### "Can't connect from ESP32"

1. Verify SSID matches exactly (case-sensitive)
2. Verify password matches exactly
3. Check ESP32 is within range (a few meters)
4. Restart both devices

---

## 📋 Quick Reference

| Command | Purpose |
|---------|---------|
| `sudo bash setup_ap.sh` | Create/recreate AP |
| `sudo nmcli connection up OralVisionAP` | Start AP |
| `sudo nmcli connection down OralVisionAP` | Stop AP |
| `nmcli connection show --active` | Check active connections |
| `arp -a` | Show connected devices |
| `nmcli device show wlan0` | Interface details |
| `sudo nmcli connection delete OralVisionAP` | Remove AP config |

---

## 📚 Related Documentation

- **[Raspberry Pi Setup](raspberry-pi-setup.md)** — Complete Pi setup
- **[WiFi and Networking Basics](../02-concepts/wifi-and-networking-basics.md)** — Concepts
- **[Troubleshooting](../08-appendices/troubleshooting-guide.md)** — Problem solving

