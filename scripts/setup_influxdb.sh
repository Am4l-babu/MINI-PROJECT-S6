#!/bin/bash

# InfluxDB Setup Script
# Sets up InfluxDB database for the micro-farming project

echo "======================================"
echo "InfluxDB Setup for Micro-Farming"
echo "======================================"

# Check if InfluxDB is running
if ! systemctl is-active --quiet influxdb; then
    echo "Error: InfluxDB service is not running"
    echo "Start it with: sudo systemctl start influxdb"
    exit 1
fi

# Configuration
INFLUX_URL="http://localhost:8086"
INFLUX_ORG="farming"
INFLUX_BUCKET="sensor_data"
INFLUX_USER="admin"
INFLUX_PASSWORD="adminpassword"
RETENTION_DAYS=90

echo ""
echo "Configuration:"
echo "  URL: $INFLUX_URL"
echo "  Organization: $INFLUX_ORG"
echo "  Bucket: $INFLUX_BUCKET"
echo "  Retention: $RETENTION_DAYS days"
echo ""

read -p "Continue with setup? (y/n) " -n 1 -r
echo
if [[ ! $REPLY =~ ^[Yy]$ ]]; then
    echo "Setup cancelled"
    exit 0
fi

# Check if influx CLI is installed
if ! command -v influx &> /dev/null; then
    echo "Error: influx CLI not found. Install InfluxDB first."
    exit 1
fi

# Create initial setup (this will be interactive if not already set up)
echo ""
echo "Setting up InfluxDB..."
influx setup \
    --org "$INFLUX_ORG" \
    --bucket "$INFLUX_BUCKET" \
    --username "$INFLUX_USER" \
    --password "$INFLUX_PASSWORD" \
    --retention "${RETENTION_DAYS}d" \
    --force

# Create API token
echo ""
echo "Creating API token..."
TOKEN=$(influx auth create \
    --org "$INFLUX_ORG" \
    --read-bucket "$INFLUX_BUCKET" \
    --write-bucket "$INFLUX_BUCKET" \
    --description "Micro-Farming API Token" \
    | grep -oP '(?<=\s)[A-Za-z0-9_-]+(?=\s)' | head -1)

if [ -z "$TOKEN" ]; then
    echo "Error: Failed to create token"
    exit 1
fi

echo ""
echo "======================================"
echo "Setup Complete!"
echo "======================================"
echo ""
echo "InfluxDB Configuration:"
echo "  URL: $INFLUX_URL"
echo "  Organization: $INFLUX_ORG"
echo "  Bucket: $INFLUX_BUCKET"
echo "  API Token: $TOKEN"
echo ""
echo "Update config/db_config.yaml with this token:"
echo ""
echo "influxdb:"
echo "  url: $INFLUX_URL"
echo "  token: $TOKEN"
echo "  org: $INFLUX_ORG"
echo "  bucket: $INFLUX_BUCKET"
echo ""
echo "Save this token in a secure location!"
