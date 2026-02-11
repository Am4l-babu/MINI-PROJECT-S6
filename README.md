# AI-Driven Micro-Farming Digital Twin for Smart Controlled Cultivation

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Python 3.8+](https://img.shields.io/badge/python-3.8+-blue.svg)](https://www.python.org/downloads/)

## 🌱 Project Overview

An intelligent Digital Twin system for micro-scale farming that integrates real-time sensor monitoring, predictive growth modeling, and automated environmental control within a layered cyber-physical architecture.

### Key Features

- **Real-time Monitoring**: Multi-sensor environmental data collection
- **Predictive Growth Simulation**: AI-driven plant growth forecasting
- **Resource Optimization**: Automated irrigation and climate control
- **Multi-Layer Architecture**: Edge-Fog-Cloud computing paradigm
- **3D Visualization**: Real-time digital twin synchronization
- **Historical Analytics**: Time-series data analysis and insights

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

### Sensors
- DHT22 / SHT31 (Temperature & Humidity)
- BH1750 (Light Intensity)
- Capacitive Soil Moisture Sensor
- pH Sensor
- EC (Electrical Conductivity) Sensor
- Water Level Sensor
- Optional: Camera Module (Raspberry Pi Camera / ESP32-CAM)

### Microcontrollers & Compute
- ESP32 / ESP8266 (Edge Device)
- Raspberry Pi 3B+ or higher (Fog Node)
- Cloud Server / VM (AWS, Azure, or local server)

### Actuators
- Water Pump (12V DC)
- Solenoid Valves
- LED Grow Lights
- Ventilation Fan
- Relay Modules

## 💻 Software Stack

### Edge Layer
- **Language**: C/C++
- **IDE**: Arduino IDE / PlatformIO
- **Protocol**: MQTT

### Fog Layer
- **Language**: Python 3.8+
- **Framework**: Flask/FastAPI
- **Database**: SQLite (local cache)

### Cloud Layer
- **Database**: InfluxDB (time-series)
- **Message Broker**: Mosquitto MQTT
- **Visualization**: Grafana
- **Backend**: Python (NumPy, Pandas, Scikit-learn)

### Digital Twin
- **3D Modeling**: Blender
- **Simulation**: NVIDIA Omniverse
- **Scripting**: Python USD API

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

### 1. Start MQTT Broker

```bash
mosquitto -c config/mosquitto.conf
```

### 2. Launch Fog Layer

```bash
cd fog-layer
python main.py
```

### 3. Start Cloud Services

```bash
cd cloud-layer
python app.py
```

### 4. Access Visualization

- **Grafana Dashboard**: http://localhost:3000
- **Web UI**: http://localhost:5000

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
