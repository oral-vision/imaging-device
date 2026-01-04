#!/bin/bash
# ============================================
# Stop Raspberry Pi 5 WiFi Access Point
# ============================================

AP_SSID="OralVisionAP"

echo "Stopping Access Point: $AP_SSID"

if nmcli connection show --active | grep -q "$AP_SSID"; then
    sudo nmcli connection down "$AP_SSID"
    echo "Access Point stopped."
else
    echo "Access Point is not currently active."
fi

