#!/bin/bash

# Build and upload script for both firmware projects
# Usage: ./scripts/upload_firmware.sh [esp32|esp8266|all]

set -e

RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

print_status() {
    echo -e "${GREEN}[✓]${NC} $1"
}

print_error() {
    echo -e "${RED}[✗]${NC} $1"
}

print_info() {
    echo -e "${YELLOW}[i]${NC} $1"
}

# Check if PlatformIO is installed
if ! command -v pio &> /dev/null; then
    print_error "PlatformIO not found. Please install it first."
    echo "  pip install platformio"
    exit 1
fi

TARGET=${1:-all}

echo "========================================="
echo "  Firmware Upload Script"
echo "========================================="

upload_esp32() {
    print_info "Building and uploading ESP32 sensor node..."
    cd firmware/esp32-sensor-node

    # Build
    print_info "Building..."
    pio run

    # Upload
    print_info "Uploading..."
    pio run --target upload

    cd ../..
    print_status "ESP32 upload complete"
}

upload_esp8266() {
    print_info "Building and uploading ESP8266 controller..."
    cd firmware/esp8266-controller

    # Build
    print_info "Building..."
    pio run

    # Upload
    print_info "Uploading..."
    pio run --target upload

    cd ../..
    print_status "ESP8266 upload complete"
}

case $TARGET in
    esp32)
        upload_esp32
        ;;
    esp8266)
        upload_esp8266
        ;;
    all)
        upload_esp32
        echo ""
        upload_esp8266
        ;;
    *)
        print_error "Invalid target: $TARGET"
        echo "Usage: $0 [esp32|esp8266|all]"
        exit 1
        ;;
esac

echo ""
echo "========================================="
print_status "All uploads complete!"
echo "========================================="
echo ""
echo "Next steps:"
echo "1. Open serial monitor: pio device monitor"
echo "2. Check MQTT messages: mosquitto_sub -t 'sensors/#'"
echo ""
