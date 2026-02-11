#!/bin/bash

# Deployment Script for AI Micro-Farming Digital Twin
# Deploys all components to the target system

set -e  # Exit on error

echo "================================================"
echo "AI Micro-Farming Digital Twin - Deployment"
echo "================================================"

# Color codes
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Check if running as root (needed for some operations)
if [ "$EUID" -eq 0 ]; then
    echo -e "${YELLOW}Warning: Running as root${NC}"
fi

# Function to print status
print_status() {
    echo -e "${GREEN}[✓]${NC} $1"
}

print_error() {
    echo -e "${RED}[✗]${NC} $1"
}

print_info() {
    echo -e "${YELLOW}[i]${NC} $1"
}

# Detect platform
if [ -f /etc/os-release ]; then
    . /etc/os-release
    OS=$ID
else
    OS=$(uname -s)
fi

print_info "Detected OS: $OS"

# Update package lists
print_info "Updating package lists..."
if [ "$OS" = "ubuntu" ] || [ "$OS" = "debian" ] || [ "$OS" = "raspbian" ]; then
    sudo apt update
    print_status "Package lists updated"
else
    print_error "Unsupported OS for automatic package installation"
fi

# Install system dependencies
print_info "Installing system dependencies..."
sudo apt install -y python3 python3-pip git mosquitto mosquitto-clients
print_status "System dependencies installed"

# Install Python dependencies for fog layer
print_info "Installing fog layer dependencies..."
cd fog-layer
pip3 install -r requirements.txt
cd ..
print_status "Fog layer dependencies installed"

# Install Python dependencies for cloud layer
print_info "Installing cloud layer dependencies..."
cd cloud-layer
pip3 install -r requirements.txt
cd ..
print_status "Cloud layer dependencies installed"

# Configure MQTT broker
print_info "Configuring MQTT broker..."
sudo systemctl enable mosquitto
sudo systemctl start mosquitto
print_status "MQTT broker configured and started"

# Create systemd service for fog layer
print_info "Creating fog layer service..."
CURRENT_DIR=$(pwd)
sudo tee /etc/systemd/system/fog-layer.service > /dev/null <<EOF
[Unit]
Description=Micro-Farming Fog Layer
After=network.target mosquitto.service

[Service]
Type=simple
User=$USER
WorkingDirectory=$CURRENT_DIR/fog-layer
ExecStart=/usr/bin/python3 main.py
Restart=always
RestartSec=10

[Install]
WantedBy=multi-user.target
EOF
print_status "Fog layer service created"

# Create systemd service for cloud layer
print_info "Creating cloud layer service..."
sudo tee /etc/systemd/system/cloud-api.service > /dev/null <<EOF
[Unit]
Description=Micro-Farming Cloud API
After=network.target

[Service]
Type=simple
User=$USER
WorkingDirectory=$CURRENT_DIR/cloud-layer
ExecStart=/usr/bin/python3 app.py
Restart=always
RestartSec=10

[Install]
WantedBy=multi-user.target
EOF
print_status "Cloud API service created"

# Reload systemd
sudo systemctl daemon-reload

# Enable services
print_info "Enabling services..."
sudo systemctl enable fog-layer
sudo systemctl enable cloud-api
print_status "Services enabled"

# Start services
print_info "Starting services..."
sudo systemctl start fog-layer
sudo systemctl start cloud-api
print_status "Services started"

# Check service status
echo ""
print_info "Service Status:"
sudo systemctl status fog-layer --no-pager | head -5
echo ""
sudo systemctl status cloud-api --no-pager | head -5

echo ""
echo "================================================"
echo -e "${GREEN}Deployment Complete!${NC}"
echo "================================================"
echo ""
echo "Next steps:"
echo "1. Configure MQTT in config/mqtt_config.yaml"
echo "2. Configure database in config/db_config.yaml"
echo "3. Flash firmware to ESP32/ESP8266 devices"
echo "4. Test the system with: mosquitto_sub -t 'sensors/#'"
echo ""
echo "To view logs:"
echo "  Fog layer: sudo journalctl -u fog-layer -f"
echo "  Cloud API: sudo journalctl -u cloud-api -f"
echo ""
