# AI-Driven Micro-Farming Digital Twin for Smart Controlled Cultivation

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Python 3.8+](https://img.shields.io/badge/python-3.8+-blue.svg)](https://www.python.org/downloads/)
[![Status: MVP Ready](https://img.shields.io/badge/status-MVP%20Ready-brightgreen.svg)](https://github.com/Am4l-babu/S6-MINI-PROJECT)

## 🚀 MVP Status - READY TO RUN!

**The dashboard is live and working!** You can now:
- ✅ View beautiful web dashboards (Admin + User interfaces)
- ✅ Monitor sensor data in real-time
- ✅ Calibrate sensors through admin panel
- ✅ Control actuators (pump, fan, lights, valve)
- ✅ View historical data charts
- ✅ Run in demo mode without hardware

**Quick Access**: http://localhost:5000 (after setup)
- Admin: `admin` / `admin123`
- User: `user` / `user123`

## 🌱 Project Overview

An intelligent Digital Twin system for micro-scale farming that integrates real-time sensor monitoring, predictive growth modeling, and automated environmental control within a layered cyber-physical architecture.

### Key Features

- **Real-time Monitoring**: Multi-sensor environmental data collection (6 sensors)
- **Beautiful Web Dashboard**: Modern responsive UI with Chart.js visualizations
- **Sensor Calibration**: Admin panel for precise sensor calibration
- **Actuator Control**: Manual control of pump, fan, lights, and valve
- **Role-Based Access**: Admin and User dashboards with different permissions
- **Real-time Updates**: WebSocket-based live data streaming
- **Historical Analytics**: Time-series data visualization with multiple time ranges
- **Alert System**: Automatic threshold-based notifications
- **Demo Mode**: Run without hardware for testing and development

## 📟 MVP Implementation Details

### Current MVP Features (v1.0)
- ✅ **Single ESP32 System**: All sensors + actuators on one ESP32 (simplified architecture)
- ✅ **6 Environmental Sensors**: Temperature, Humidity, Light, Soil Moisture, pH, EC
- ✅ **4 Actuators**: Water Pump, Ventilation Fan, LED Grow Lights, Solenoid Valve
- ✅ **MQTT Communication**: Real-time data transmission
- ✅ **Sensor Calibration**: EEPROM-based persistent calibration storage
- ✅ **Beautiful Dashboards**: Admin (full control) + User (monitoring)
- ✅ **SQLite Database**: Local data storage and historical tracking
- ✅ **PlatformIO Integration**: Professional firmware development workflow

### Future Enhancements (Post-MVP)
- 🔄 Distributed ESP32 + ESP8266 architecture for scalability
- 🔄 AI-based predictive growth modeling
- 🔄 NVIDIA Omniverse digital twin visualization
- 🔄 InfluxDB time-series database
- 🔄 Grafana advanced analytics
- 🔄 Automated control algorithms

## 🏗️ System Architecture

```
Physical Layer (Sensors + Actuators)
         ↓
Edge Layer (ESP32/ESP8266)
         ↓
Fog Layer (Raspberry Pi)
         ↓
Cloud Layer (InfluxDB + Analytics)
         ↓
Digital Twin Engine (NVIDIA Omniverse)
         ↓
Visualization & Control Layer (Grafana + Web UI)
```

## 📋 Table of Contents

- [Hardware Requirements](#hardware-requirements)
- [Software Stack](#software-stack)
- [Installation](#installation)
- [Quick Start](#quick-start)
- [Project Structure](#project-structure)
- [Configuration](#configuration)
- [Usage](#usage)
- [Documentation](#documentation)
- [Contributing](#contributing)
- [License](#license)

## 🔧 Hardware Requirements

### MVP Hardware (Currently Implemented)

#### Sensors (Connected to ESP32)
- **DHT22** (Temperature & Humidity) - GPIO 15
- **BH1750** (Light Intensity) - I2C (SDA: GPIO 21, SCL: GPIO 22)
- **Capacitive Soil Moisture Sensor** - Analog GPIO 34
- **pH Sensor** - Analog GPIO 35
- **EC Sensor** (Electrical Conductivity) - Analog GPIO 32

#### Microcontroller
- **ESP32 DevKit** - Single board handling all sensors + actuators

#### Actuators (Connected to ESP32 via Relay Modules)
- **Water Pump** (12V DC) - GPIO 25
- **Ventilation Fan** (12V DC) - GPIO 26
- **LED Grow Lights** - GPIO 27 (On/Off) + GPIO 33 (PWM Dimming)
- **Solenoid Valve** - GPIO 14

#### Additional Components
- 4-Channel Relay Module (5V)
- 12V DC Power Supply
- DC-DC Buck Converter (12V to 5V for ESP32)
- Breadboard & Jumper Wires

### Future Hardware Additions
- Raspberry Pi 3B+ (Fog Node)
- ESP8266 (Dedicated Actuator Controller)
- ESP32-CAM (Computer Vision)
- Water Level Sensor
- Cloud Server / VM

## 💻 Software Stack

### Edge Layer (ESP32)
- **Language**: C/C++
- **IDE**: PlatformIO (VS Code Extension)
- **Protocol**: MQTT (paho-mqtt)
- **Libraries**: DHT, BH1750, EEPROM, WiFi, PubSubClient

### Backend/Web Dashboard
- **Framework**: Flask + Flask-SocketIO
- **Language**: Python 3.8+
- **Database**: SQLite (local storage)
- **Real-time Communication**: WebSocket (Socket.IO)
- **MQTT Client**: paho-mqtt

### Frontend
- **HTML5 + CSS3**: Modern responsive design
- **JavaScript**: Vanilla JS with Chart.js
- **Charting**: Chart.js (real-time graphs)
- **Icons**: Font Awesome 6
- **Fonts**: Google Fonts (Inter)

### Future Stack Components
- **Cloud Database**: InfluxDB (time-series)
- **Message Broker**: Mosquitto MQTT (separate server)
- **Visualization**: Grafana
- **ML/Analytics**: NumPy, Pandas, Scikit-learn
- **Digital Twin**: NVIDIA Omniverse + Blender

## 📦 Installation

### 1. Clone the Repository

```bash
git clone https://github.com/yourusername/ai-microfarming-digital-twin.git
cd ai-microfarming-digital-twin
```

### 2. Install Dependencies

#### Fog Layer (Raspberry Pi / Local PC)

```bash
cd fog-layer
pip install -r requirements.txt
```

#### Cloud Layer

```bash
cd cloud-layer
pip install -r requirements.txt
```

### 3. Flash Firmware to ESP32

```bash
cd firmware/esp32-sensor-node
# Open in Arduino IDE or use PlatformIO
pio run --target upload
```

### 4. Configure MQTT Broker

```bash
cd config
# Edit mqtt_config.yaml with your broker details
```

### 5. Set Up Databases

```bash
# InfluxDB setup
cd scripts
./setup_influxdb.sh
```

## 🚀 Quick Start

### Option 1: Run Dashboard Only (Demo Mode - No Hardware Needed)

```bash
# 1. Navigate to dashboard directory
cd visualization/web_ui

# 2. Install Python dependencies
pip install Flask Flask-SocketIO Flask-CORS paho-mqtt python-socketio python-engineio eventlet Werkzeug python-dotenv

# 3. Start the dashboard server
python app.py

# 4. Open browser and visit
# http://localhost:5000
```

**Login Credentials:**
- Admin: `admin` / `admin123` (Full control + calibration)
- User: `user` / `user123` (Monitoring only)

### Option 2: Full System with ESP32 Hardware

#### Step 1: Flash ESP32 Firmware (PlatformIO)

```bash
cd firmware/esp32-sensor-node

# 1. Edit WiFi credentials in include/config.h
# 2. Upload firmware
pio run --target upload
```

#### Step 2: Start MQTT Broker

```bash
# Install Mosquitto (Windows)
# Download from: https://mosquitto.org/download/
# Or use: choco install mosquitto

# Start broker
mosquitto -v
```

#### Step 3: Launch Dashboard

```bash
cd visualization/web_ui
python app.py
```

#### Step 4: Access Dashboard
- **Web UI**: http://localhost:5000
- Login with admin credentials for full control

## 📁 Project Structure

```
ai-microfarming-digital-twin/
├── firmware/                    # Edge device firmware
│   ├── esp32-sensor-node/      # ESP32 sensor node code
│   └── esp8266-controller/     # ESP8266 actuator controller
├── fog-layer/                   # Fog computing layer
│   ├── data_processor/         # Real-time data processing
│   ├── local_control/          # Local automation logic
│   └── mqtt_client/            # MQTT communication
├── cloud-layer/                 # Cloud services
│   ├── api/                    # REST API endpoints
│   ├── database/               # Database schemas & migrations
│   ├── analytics/              # Data analytics modules
│   └── ml_models/              # Machine learning models
├── digital-twin/                # Digital twin engine
│   ├── 3d_models/              # Blender/USD models
│   ├── simulation/             # Growth simulation scripts
│   └── omniverse/              # NVIDIA Omniverse integration
├── models/                      # Predictive models
│   ├── growth_model/           # Plant growth prediction
│   ├── control_model/          # Control algorithms
│   └── state_model/            # State estimation
├── visualization/               # Dashboards & UI
│   ├── grafana/                # Grafana dashboard configs
│   └── web_ui/                 # Web interface
├── config/                      # Configuration files
│   ├── mqtt_config.yaml        # MQTT broker settings
│   ├── db_config.yaml          # Database configuration
│   └── sensor_config.yaml      # Sensor calibration
├── docs/                        # Documentation
│   ├── architecture.md         # System architecture
│   ├── api_reference.md        # API documentation
│   ├── hardware_setup.md       # Hardware assembly guide
│   └── deployment.md           # Deployment guide
├── tests/                       # Test suites
│   ├── unit/                   # Unit tests
│   └── integration/            # Integration tests
├── scripts/                     # Utility scripts
│   ├── setup_influxdb.sh       # Database setup
│   ├── deploy.sh               # Deployment script
│   └── data_migration.py       # Data migration utilities
├── data/                        # Sample data & schemas
│   ├── sample_sensor_data/     # Sample datasets
│   └── schemas/                # Data schemas
├── .gitignore
├── LICENSE
├── README.md
└── requirements.txt             # Root dependencies
```

## ⚙️ Configuration

### MQTT Broker Configuration

Edit `config/mqtt_config.yaml`:

```yaml
broker:
  host: localhost
  port: 1883
  username: your_username
  password: your_password

topics:
  temperature: sensors/temperature
  humidity: sensors/humidity
  soil_moisture: sensors/soil_moisture
  light: sensors/light
  ph: sensors/ph
  ec: sensors/ec
```

### Sensor Calibration

Edit `config/sensor_config.yaml`:

```yaml
sensors:
  soil_moisture:
    dry_value: 850
    wet_value: 450
  ph:
    offset: 0.0
  ec:
    k_value: 1.0
```

## 📖 Usage

### Monitor Real-Time Data

```python
from fog_layer.mqtt_client import SensorMonitor

monitor = SensorMonitor()
monitor.start()
```

### Run Growth Prediction

```python
from models.growth_model import GrowthPredictor

predictor = GrowthPredictor()
prediction = predictor.predict(days=7, current_conditions={
    'temperature': 25,
    'humidity': 60,
    'light_hours': 14
})
```

### Control Actuators

```python
from fog_layer.local_control import ActuatorController

controller = ActuatorController()
controller.activate_pump(duration=30)  # seconds
controller.set_light_intensity(80)     # percentage
```

## 📚 Documentation

- [System Architecture](docs/architecture.md)
- [Hardware Setup Guide](docs/hardware_setup.md)
- [API Reference](docs/api_reference.md)
- [Deployment Guide](docs/deployment.md)
- [Growth Model Documentation](docs/growth_model.md)

## 🤝 Contributing

Contributions are welcome! Please read our [Contributing Guidelines](CONTRIBUTING.md) before submitting pull requests.

1. Fork the repository
2. Create your feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## 🙏 Acknowledgments

- NVIDIA Omniverse for digital twin simulation
- InfluxDB for time-series data management
- Grafana for visualization capabilities
- The open-source IoT community

## 📧 Contact

Project Link: [https://github.com/yourusername/ai-microfarming-digital-twin](https://github.com/yourusername/ai-microfarming-digital-twin)

---

Built with ❤️ for sustainable agriculture
