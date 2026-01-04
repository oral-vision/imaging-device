#!/bin/bash
# ============================================
# Raspberry Pi 5 WiFi Access Point Setup
# Oral Cancer Detection Camera System
# ============================================
#
# This script configures the Raspberry Pi 5 as a WiFi access point
# so the ESP32-C6 can connect directly without an external router.
#
# Usage: sudo bash setup_ap.sh
#
# Default AP Settings:
#   SSID: OralVisionAP
#   Password: oralvision2026
#   IP Address: 192.168.4.1
#
# ============================================

set -e

# Configuration
AP_SSID="OralVisionAP"
AP_PASSWORD="oralvision2026"
AP_IP="192.168.4.1"
AP_SUBNET="192.168.4.0/24"
DHCP_RANGE_START="192.168.4.10"
DHCP_RANGE_END="192.168.4.50"
WIFI_INTERFACE="wlan0"

echo "============================================"
echo "  Raspberry Pi 5 Access Point Setup"
echo "============================================"
echo ""
echo "AP Settings:"
echo "  SSID: $AP_SSID"
echo "  Password: $AP_PASSWORD"
echo "  IP Address: $AP_IP"
echo ""

# Check if running as root
if [ "$EUID" -ne 0 ]; then
    echo "ERROR: Please run as root (sudo bash setup_ap.sh)"
    exit 1
fi

# Check for Raspberry Pi OS with NetworkManager
if ! command -v nmcli &> /dev/null; then
    echo "ERROR: NetworkManager (nmcli) not found."
    echo "This script requires Raspberry Pi OS Bookworm or later."
    exit 1
fi

echo "[1/4] Stopping any existing AP configuration..."
nmcli connection delete "$AP_SSID" 2>/dev/null || true

echo "[2/4] Creating WiFi Access Point..."
nmcli connection add type wifi ifname "$WIFI_INTERFACE" con-name "$AP_SSID" \
    autoconnect yes ssid "$AP_SSID" \
    -- wifi.mode ap \
    wifi.band bg \
    wifi-sec.key-mgmt wpa-psk \
    wifi-sec.psk "$AP_PASSWORD" \
    ipv4.method shared \
    ipv4.addresses "$AP_IP/24"

echo "[3/4] Activating Access Point..."
nmcli connection up "$AP_SSID"

echo "[4/4] Verifying configuration..."
sleep 2

# Show status
echo ""
echo "============================================"
echo "  Access Point Setup Complete!"
echo "============================================"
echo ""
echo "Network Information:"
nmcli device show "$WIFI_INTERFACE" | grep -E "DEVICE|TYPE|STATE|IP4.ADDRESS"
echo ""
echo "Connected Clients:"
echo "(Devices will appear here once connected)"
echo ""
echo "============================================"
echo "  ESP32-C6 Configuration"
echo "============================================"
echo ""
echo "Update your src/config.h with:"
echo ""
echo "  #define WIFI_SSID \"$AP_SSID\""
echo "  #define WIFI_PASSWORD \"$AP_PASSWORD\""
echo "  #define SERVER_IP \"$AP_IP\""
echo ""
echo "============================================"
echo ""
echo "To check connected devices later, run:"
echo "  arp -a"
echo ""
echo "To stop the access point:"
echo "  sudo nmcli connection down $AP_SSID"
echo ""
echo "To restart the access point:"
echo "  sudo nmcli connection up $AP_SSID"
echo ""
echo "To remove the access point configuration:"
echo "  sudo nmcli connection delete $AP_SSID"
echo ""

