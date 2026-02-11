# Deployment Guide

## Deployment Overview

This guide covers deploying the AI Micro-Farming Digital Twin system across all layers.

## Prerequisites

- Edge devices: ESP32, ESP8266
- Fog node: Raspberry Pi 4 (4GB+) or local PC
- Cloud server: VM or physical server with Ubuntu 20.04+
- Network: WiFi router with DHCP

## Deployment Steps

### 1. Edge Layer Deployment

#### Flash ESP32 Sensor Node

**Using Arduino IDE:**

1. Install Arduino IDE
2. Add ESP32 board support:
   - File → Preferences
   - Add: `https://dl.espressif.com/dl/package_esp32_index.json`
   - Tools → Board Manager → Install "ESP32"

3. Install libraries:
   - Sketch → Include Library → Manage Libraries
   - Install: PubSubClient, DHT sensor library, Adafruit Unified Sensor, BH1750

4. Configure:
   - Open `firmware/esp32-sensor-node/esp32-sensor-node.ino`
   - Edit `config.h` with WiFi and MQTT credentials

5. Upload:
   - Tools → Board → ESP32 Dev Module
   - Tools → Port → Select COM port
   - Click Upload

**Using PlatformIO:**

```bash
cd firmware/esp32-sensor-node
pio run --target upload
pio device monitor  # View serial output
```

#### Flash ESP8266 Controller

```bash
cd firmware/esp8266-controller
pio run --target upload
```

---

### 2. Fog Layer Deployment (Raspberry Pi)

#### Prepare Raspberry Pi

```bash
# Update system
sudo apt update && sudo apt upgrade -y

# Install Python 3 and pip
sudo apt install python3 python3-pip -y

# Install Git
sudo apt install git -y
```

#### Clone Repository

```bash
cd ~
git clone https://github.com/yourusername/ai-microfarming-digital-twin.git
cd ai-microfarming-digital-twin
```

#### Install Mosquitto MQTT Broker

```bash
sudo apt install mosquitto mosquitto-clients -y
sudo systemctl enable mosquitto
sudo systemctl start mosquitto
```

#### Configure MQTT

```bash
sudo nano /etc/mosquitto/mosquitto.conf
```

Add:
```
listener 1883
allow_anonymous true
```

Restart:
```bash
sudo systemctl restart mosquitto
```

#### Install Fog Layer Dependencies

```bash
cd fog-layer
pip3 install -r requirements.txt
```

#### Configure Fog Layer

```bash
cp ../config/mqtt_config.yaml.example ../config/mqtt_config.yaml
nano ../config/mqtt_config.yaml
```

Update broker IP, credentials.

#### Run Fog Layer as Service

Create systemd service:

```bash
sudo nano /etc/systemd/system/fog-layer.service
```

Add:
```ini
[Unit]
Description=Micro-Farming Fog Layer
After=network.target mosquitto.service

[Service]
Type=simple
User=pi
WorkingDirectory=/home/pi/ai-microfarming-digital-twin/fog-layer
ExecStart=/usr/bin/python3 main.py
Restart=always
RestartSec=10

[Install]
WantedBy=multi-user.target
```

Enable and start:
```bash
sudo systemctl daemon-reload
sudo systemctl enable fog-layer
sudo systemctl start fog-layer
sudo systemctl status fog-layer
```

---

### 3. Cloud Layer Deployment

#### Option A: Local Server

**Install InfluxDB:**

```bash
wget -q https://repos.influxdata.com/influxdata-archive_compat.key
echo '393e8779c89ac8d958f81f942f9ad7fb82a25e133faddaf92e15b16e6ac9ce4c influxdata-archive_compat.key' | sha256sum -c && cat influxdata-archive_compat.key | gpg --dearmor | sudo tee /etc/apt/trusted.gpg.d/influxdata-archive_compat.gpg > /dev/null
echo 'deb [signed-by=/etc/apt/trusted.gpg.d/influxdata-archive_compat.gpg] https://repos.influxdata.com/debian stable main' | sudo tee /etc/apt/sources.list.d/influxdata.list

sudo apt update && sudo apt install influxdb2 -y
sudo systemctl enable influxdb
sudo systemctl start influxdb
```

**Configure InfluxDB:**

Visit `http://localhost:8086` and complete setup:
- Create organization: `farming`
- Create bucket: `sensor_data`
- Create API token (save it)

**Install Grafana:**

```bash
sudo apt-get install -y software-properties-common
sudo add-apt-repository "deb https://packages.grafana.com/oss/deb stable main"
wget -q -O - https://packages.grafana.com/gpg.key | sudo apt-key add -
sudo apt update
sudo apt install grafana -y
sudo systemctl enable grafana-server
sudo systemctl start grafana-server
```

Access at `http://localhost:3000` (admin/admin)

**Deploy Cloud API:**

```bash
cd cloud-layer
pip3 install -r requirements.txt

# Configure database
cp ../config/db_config.yaml.example ../config/db_config.yaml
nano ../config/db_config.yaml
# Add InfluxDB token and settings

# Run as service
sudo nano /etc/systemd/system/cloud-api.service
```

Service file:
```ini
[Unit]
Description=Micro-Farming Cloud API
After=network.target influxdb.service

[Service]
Type=simple
User=youruser
WorkingDirectory=/path/to/ai-microfarming-digital-twin/cloud-layer
ExecStart=/usr/bin/python3 app.py
Restart=always

[Install]
WantedBy=multi-user.target
```

```bash
sudo systemctl daemon-reload
sudo systemctl enable cloud-api
sudo systemctl start cloud-api
```

#### Option B: Docker Deployment

```bash
# Build Docker images
docker-compose build

# Start services
docker-compose up -d

# View logs
docker-compose logs -f
```

---

### 4. Digital Twin Deployment

**Install NVIDIA Omniverse** (if available):

1. Download from https://www.nvidia.com/en-us/omniverse/
2. Install Omniverse Launcher
3. Install Create or Code application

**Install USD Python:**

```bash
pip3 install usd-core
```

**Run Digital Twin Sync:**

```bash
cd digital-twin/simulation
python3 digital_twin_sync.py
```

---

## Configuration Files

### MQTT Configuration (`config/mqtt_config.yaml`)

```yaml
broker:
  host: 192.168.1.100  # Raspberry Pi IP
  port: 1883
  username: null
  password: null

topics:
  temperature: sensors/temperature
  humidity: sensors/humidity
  soil_moisture: sensors/soil_moisture
  light: sensors/light
  ph: sensors/ph
  ec: sensors/ec
```

### Database Configuration (`config/db_config.yaml`)

```yaml
influxdb:
  url: http://localhost:8086
  token: your-influxdb-token
  org: farming
  bucket: sensor_data
```

### Sensor Configuration (`config/sensor_config.yaml`)

```yaml
sensors:
  soil_moisture:
    dry_value: 850
    wet_value: 450
  ph:
    offset: 0.0
  ec:
    k_value: 1.0

thresholds:
  temperature:
    min: 18
    max: 30
  humidity:
    min: 50
    max: 80
  soil_moisture:
    min: 40
    max: 70
```

---

## Verification

### Test MQTT

```bash
# Subscribe to sensor data
mosquitto_sub -h localhost -t "sensors/#" -v

# Publish test message
mosquitto_pub -h localhost -t "sensors/data" -m '{"temperature": 25}'
```

### Test Cloud API

```bash
curl http://localhost:5000/health
```

### View Logs

```bash
# Fog layer
sudo journalctl -u fog-layer -f

# Cloud API
sudo journalctl -u cloud-api -f
```

---

## Backup and Recovery

### Backup InfluxDB

```bash
influx backup /path/to/backup
```

### Backup Configuration

```bash
tar -czf config-backup.tar.gz config/
```

---

## Troubleshooting

### MQTT Connection Issues

- Check broker is running: `sudo systemctl status mosquitto`
- Test with mosquitto_pub/sub
- Verify firewall rules
- Check credentials

### Database Connection Issues

- Verify InfluxDB is running
- Check token validity
- Test connection with influx CLI

### Service Not Starting

- Check logs: `sudo journalctl -u service-name`
- Verify file permissions
- Check Python dependencies

---

## Monitoring

### System Health

```bash
# Check all services
sudo systemctl status mosquitto
sudo systemctl status fog-layer
sudo systemctl status cloud-api
sudo systemctl status influxdb
sudo systemctl status grafana-server
```

### Resource Usage

```bash
# CPU and memory
htop

# Disk space
df -h

# Network
netstat -tulpn
```
