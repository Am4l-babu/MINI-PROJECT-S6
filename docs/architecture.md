# System Architecture

## Overview

The AI-Driven Micro-Farming Digital Twin follows a layered cyber-physical architecture that separates concerns and enables scalability.

## Architecture Layers

```
┌─────────────────────────────────────────────────────────┐
│                   Visualization Layer                    │
│          (Grafana, Web UI, 3D Digital Twin)             │
└─────────────────────────────────────────────────────────┘
                            ↑
┌─────────────────────────────────────────────────────────┐
│                      Cloud Layer                         │
│         (InfluxDB, Analytics, ML Models, API)           │
└─────────────────────────────────────────────────────────┘
                            ↑
┌─────────────────────────────────────────────────────────┐
│                       Fog Layer                          │
│      (Raspberry Pi: Data Processing, Local Control)     │
└─────────────────────────────────────────────────────────┘
                            ↑
┌─────────────────────────────────────────────────────────┐
│                      Edge Layer                          │
│              (ESP32/ESP8266: Sensors/Actuators)         │
└─────────────────────────────────────────────────────────┘
                            ↑
┌─────────────────────────────────────────────────────────┐
│                    Physical Layer                        │
│          (Plants, Sensors, Irrigation, Lighting)        │
└─────────────────────────────────────────────────────────┘
```

## Layer Responsibilities

### 1. Physical Layer

**Components:**
- Micro-farming tray/bed
- Plants
- Sensors (DHT22, BH1750, soil moisture, pH, EC)
- Actuators (water pump, fan, grow lights)
- Irrigation system

**Purpose:**
The actual physical environment where plants grow and are monitored.

### 2. Edge Layer

**Components:**
- ESP32 (sensor node)
- ESP8266 (actuator controller)

**Responsibilities:**
- Read sensor data at regular intervals
- Apply noise filtering (moving average)
- Publish data to MQTT broker
- Receive and execute control commands
- Local preprocessing to reduce data transmission

**Technology:**
- C/C++ firmware
- Arduino framework
- MQTT protocol

### 3. Fog Layer

**Components:**
- Raspberry Pi or local PC
- Python runtime

**Responsibilities:**
- Real-time data aggregation
- Threshold-based automation
- Local SQLite database (backup)
- Low-latency control decisions
- Bridge between edge and cloud

**Technology:**
- Python 3.8+
- MQTT client
- SQLite
- NumPy/Pandas

**Benefits:**
- Continues operation without internet
- Millisecond-level response time
- Reduces cloud bandwidth usage

### 4. Cloud Layer

**Components:**
- Time-series database (InfluxDB)
- REST API (Flask)
- ML models
- Analytics engine

**Responsibilities:**
- Long-term data storage
- Historical analytics
- Growth prediction models
- Remote monitoring API
- Advanced AI processing

**Technology:**
- InfluxDB
- Flask web framework
- Scikit-learn / TensorFlow
- Grafana integration

### 5. Visualization Layer

**Components:**
- Grafana dashboards
- Web UI
- NVIDIA Omniverse digital twin

**Responsibilities:**
- Real-time data visualization
- Historical trend analysis
- 3D plant simulation
- User interaction and control
- Alerts and notifications

**Technology:**
- Grafana
- HTML/CSS/JavaScript
- NVIDIA Omniverse
- USD (Universal Scene Description)

## Communication Flow

### Data Flow (Upward)

```
Sensors → ESP32 → MQTT → Fog Node → Cloud DB → Visualization
```

1. Sensors collect environmental data
2. ESP32 processes and publishes via MQTT
3. Fog node aggregates and forwards
4. Cloud stores in InfluxDB
5. Grafana queries and displays

### Control Flow (Downward)

```
User/AI → Cloud API → MQTT → Fog Node → ESP8266 → Actuators
```

1. Control decision made (manual or automated)
2. Command sent via API or fog logic
3. Published to MQTT control topic
4. ESP8266 receives command
5. Actuator activated

## Message Formats

### Sensor Data (MQTT Topic: `sensors/data`)

```json
{
  "device_id": "ESP32-SENSOR-01",
  "timestamp": 1234567890,
  "temperature": 25.5,
  "humidity": 60.2,
  "soil_moisture": 45.5,
  "light": 450.0,
  "ph": 6.8,
  "ec": 1200.5
}
```

### Control Commands (MQTT Topic: `actuators/control`)

```json
{
  "pump": "on",
  "duration": 30000,
  "fan": "on",
  "light": "on",
  "light_intensity": 80
}
```

### Actuator Status (MQTT Topic: `actuators/status`)

```json
{
  "device_id": "ESP8266-CONTROLLER-01",
  "timestamp": 1234567890,
  "pump": true,
  "fan": true,
  "light": true,
  "light_intensity": 80
}
```

## Digital Twin Engine

### Components

1. **State Model** - Mirrors real-time conditions
2. **Growth Model** - Predicts future plant development
3. **Control Model** - Optimizes actuator decisions

### Synchronization

- Real-time MQTT subscription
- USD scene updates every 5 seconds
- Health index color coding
- Growth animation based on predictions

## Scalability

### Horizontal Scaling

- Multiple edge devices per fog node
- Multiple fog nodes per cloud instance
- Cloud services can be containerized (Docker/Kubernetes)

### Vertical Scaling

- Upgrade edge devices (ESP32-S3 for camera)
- More powerful fog compute (Raspberry Pi 5)
- Cloud database clustering

## Security Considerations

- MQTT authentication (username/password)
- TLS encryption for cloud communication
- API key authentication
- Network isolation (VLAN for IoT devices)
- Regular firmware updates

## Fault Tolerance

- Fog layer operates independently if cloud is down
- Local SQLite backup of recent data
- Automatic MQTT reconnection
- Watchdog timers on edge devices
