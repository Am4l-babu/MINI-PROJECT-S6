# ✅ PlatformIO Edge Layer - Complete Setup Guide

## 📁 What Has Been Created

Your edge layer firmware is now fully configured for **PlatformIO** - a professional embedded development platform.

### Complete File Structure

```
firmware/
├── README.md                       # Complete PlatformIO guide
├── PLATFORMIO_SETUP.md            # Detailed setup documentation
├── .gitignore                     # Git ignore rules for build files
│
├── esp32-sensor-node/             # ESP32 Multi-Sensor Node
│   ├── platformio.ini             # ✅ PlatformIO configuration
│   ├── src/
│   │   └── main.cpp              # ✅ Complete sensor application
│   ├── include/
│   │   ├── config.h              # ✅ WiFi/MQTT/Sensor configuration
│   │   └── sensors.h             # ✅ Helper library (filters, calibration)
│   ├── lib/                      # Custom libraries directory
│   ├── test/                     # Unit tests directory
│   └── README.md                 # ESP32 specific guide
│
└── esp8266-controller/            # ESP8266 Actuator Controller
    ├── platformio.ini             # ✅ PlatformIO configuration
    ├── src/
    │   └── main.cpp              # ✅ Complete actuator control
    ├── include/
    │   ├── config.h              # ✅ Configuration header
    │   └── actuators.h           # ✅ Actuator control library
    ├── lib/                      # Custom libraries directory
    ├── test/                     # Unit tests directory
    └── README.md                 # ESP8266 specific guide
```

## 🎯 Quick Start (3 Steps)

### Step 1: Install PlatformIO

Choose one method:

**Option A - VS Code Extension (Recommended):**
1. Install [VS Code](https://code.visualstudio.com/)
2. Install "PlatformIO IDE" extension
3. Restart VS Code

**Option B - Command Line:**
```bash
pip install platformio
```

### Step 2: Configure WiFi/MQTT

Edit **both** config files with your credentials:

**File 1:** `firmware/esp32-sensor-node/include/config.h`
**File 2:** `firmware/esp8266-controller/include/config.h`

```cpp
// WiFi Configuration
#define WIFI_SSID "YourWiFiName"          // ← Change this
#define WIFI_PASSWORD "YourWiFiPassword"   // ← Change this

// MQTT Configuration
#define MQTT_BROKER "192.168.1.100"       // ← Your Raspberry Pi IP
#define MQTT_PORT 1883
#define MQTT_USER ""                      // Leave empty if no auth
#define MQTT_PASSWORD ""

// Device Configuration
#define DEVICE_ID "ESP32-SENSOR-01"       // ← Make unique per device
```

### Step 3: Build and Upload

**Using VS Code:**
1. Open `firmware/esp32-sensor-node` folder
2. Connect ESP32 via USB
3. Click **Upload** button (→) in bottom toolbar
4. Click **Serial Monitor** (🔌) to view output

**Using Command Line:**
```bash
cd firmware/esp32-sensor-node
pio run --target upload
pio device monitor
```

**For ESP8266:**
```bash
cd firmware/esp8266-controller
pio run --target upload
pio device monitor
```

## ✨ Key Features Implemented

### ESP32 Sensor Node Features

#### 1. Multi-Sensor Support
- **DHT22**: Temperature & Humidity
- **BH1750**: Light Intensity (I2C)
- **Capacitive Soil Moisture** (Analog with filtering)
- **pH Sensor** (Analog with calibration)
- **EC Sensor** (Analog with temperature compensation)

#### 2. Advanced Sensor Processing
```cpp
// Moving average filter (removes noise)
SensorFilter filter(5);
float smoothValue = filter.addValue(rawReading);

// Sensor calibration helper
SensorCalibration cal(850, 450, 0, 100);
float percentage = cal.scale(rawValue);

// Calculated metrics
float dewpoint = calculateDewpoint(temp, humidity);
float vpd = calculateVPD(temp, humidity);
```

#### 3. Robust Communication
- Auto-reconnect WiFi
- MQTT with QoS
- JSON payload format
- Signal strength monitoring (RSSI)
- Connection status reporting

#### 4. Data Publishing
```json
{
  "device_id": "ESP32-SENSOR-01",
  "timestamp": 12345,
  "temperature": 25.5,
  "humidity": 60.2,
  "light": 450.0,
  "soil_moisture": 45.5,
  "ph": 6.8,
  "ec": 1200.5,
  "rssi": -65
}
```

### ESP8266 Controller Features

#### 1. Actuator Control
- Water Pump with safety timeout
- Ventilation Fan
- LED Grow Lights with PWM dimming
- Solenoid Valves

#### 2. Safety Features
- Pump auto-shutoff after duration
- Minimum interval between activations
- Relay testing on startup
- Emergency all-off command

#### 3. MQTT Command Reception
```json
{
  "pump": "on",
  "duration": 30000,
  "fan": "on",
  "light": "on",
  "light_intensity": 80
}
```

## 📖 Essential PlatformIO Commands

### Build & Upload
```bash
# Build project
pio run

# Upload to device
pio run --target upload

# Build + Upload + Monitor (all-in-one)
pio run --target upload && pio device monitor

# Upload via WiFi (after first USB upload)
pio run -e esp32dev-ota --target upload
```

### Monitoring & Debugging
```bash
# Serial monitor
pio device monitor

# List available devices/ports
pio device list

# Monitor with exception decoder
pio device monitor --filter esp32_exception_decoder
```

### Project Management
```bash
# Clean build files
pio run --target clean

# Update libraries
pio pkg update

# Run unit tests
pio test
```

## 🔧 Configuration Files Explained

### platformio.ini

Main configuration file for each project:

```ini
[platformio]
default_envs = esp32dev          # Default environment

[env:esp32dev]                   # Main development environment
platform = espressif32           # ESP32 platform
board = esp32dev                 # Board type
framework = arduino              # Use Arduino framework

monitor_speed = 115200           # Serial baud rate
upload_speed = 921600            # Upload baud rate

lib_deps =                       # Auto-installed libraries
    knolleary/PubSubClient       # MQTT client
    adafruit/DHT sensor library  # DHT22 sensor
    claws/BH1750                 # Light sensor
    bblanchon/ArduinoJson        # JSON handling

[env:esp32dev-ota]              # OTA (wireless) upload
upload_protocol = espota
upload_port = 192.168.1.100     # ESP32 IP address
```

### config.h

Application-specific settings:

```cpp
// Network Settings
#define WIFI_SSID "..."
#define MQTT_BROKER "192.168.1.100"

// Pin Assignments
#define DHT_PIN 4
#define SOIL_MOISTURE_PIN 34

// Timing
#define SENSOR_READ_INTERVAL 2000  // ms
#define MQTT_PUBLISH_INTERVAL 5000 // ms

// Calibration
#define DRY_VALUE 850
#define WET_VALUE 450
#define PH_OFFSET 0.0
```

## 🎨 VS Code Integration

PlatformIO provides excellent VS Code integration:

### Toolbar Buttons (Bottom of VS Code)

| Icon | Function |
|------|----------|
| 🏠 | PlatformIO Home |
| ✓ | Build |
| → | Upload |
| 🗑️ | Clean |
| 🔍 | Test |
| 🔌 | Serial Monitor |

### Quick Access

- Press `Ctrl+Shift+P` → Type "PlatformIO"
- Access all commands from menu

## 🐛 Common Issues & Solutions

### Issue: "Upload Failed"

```bash
# Solution 1: Check port
pio device list

# Solution 2: Hold BOOT button during upload (ESP32)

# Solution 3: Lower upload speed
# In platformio.ini:
upload_speed = 115200
```

### Issue: "Library not found"

```bash
# Solution: Update libraries
pio pkg update

# Or reinstall specific library
pio pkg install --library "knolleary/PubSubClient"
```

### Issue: "Serial Monitor - Permission Denied" (Linux)

```bash
# Add user to dialout group
sudo usermod -a -G dialout $USER
# Logout and login
```

### Issue: "Port in use"

- Close Arduino IDE if open
- Close other serial monitors
- Disconnect and reconnect USB

## 📊 Expected Serial Output

### ESP32 Sensor Node
```
===================================
ESP32 Sensor Node Starting...
===================================
✓ DHT22 initialized
✓ BH1750 initialized
✓ Analog sensors configured

Connecting to WiFi...
SSID: YourWiFi
.....
✓ WiFi connected!
IP address: 192.168.1.150
Signal strength (RSSI): -52 dBm

Connecting to MQTT broker... ✓ Connected!
Subscribed to: sensors/command

--- Sensor Readings ---
Temperature: 25.50 °C
Humidity: 60.20 %
Light: 450.00 lux
Soil Moisture: 45.50 %
pH: 6.80
EC: 1200.50 μS/cm
----------------------

✓ Data published to MQTT
```

### ESP8266 Controller
```
===================================
ESP8266 Actuator Controller
===================================
✓ Relays initialized
✓ Testing relays... OK

Connecting to WiFi... ✓ Connected!
IP: 192.168.1.151

MQTT Connected!
Subscribed to: actuators/control

Waiting for commands...
```

## 🚀 Next Steps

### 1. Test Communication
```bash
# Terminal 1: Monitor sensor data
mosquitto_sub -h localhost -t "sensors/data" -v

# Terminal 2: Send actuator command
mosquitto_pub -h localhost -t "actuators/control" \
  -m '{"pump":"on","duration":5000}'
```

### 2. Calibrate Sensors

Follow calibration procedures in `firmware/esp32-sensor-node/README.md`

### 3. Configure Timing

Adjust intervals in `config.h`:
```cpp
#define SENSOR_READ_INTERVAL 2000   // Read every 2 seconds
#define MQTT_PUBLISH_INTERVAL 5000  // Publish every 5 seconds
```

### 4. Enable OTA Updates

After first USB upload, use wireless updates:
```bash
# Update OTA IP in platformio.ini
pio run -e esp32dev-ota --target upload
```

## 📚 Additional Documentation

- **`firmware/README.md`** - Complete PlatformIO guide
- **`firmware/PLATFORMIO_SETUP.md`** - Detailed setup instructions
- **`firmware/esp32-sensor-node/README.md`** - ESP32 specific guide
- **`firmware/esp8266-controller/README.md`** - ESP8266 specific guide
- **`docs/hardware_setup.md`** - Hardware wiring guide

## 💡 Tips & Best Practices

### 1. Use Config Template
```bash
# Don't commit WiFi credentials to Git
cp include/config.h include/config.h.example
# Edit config.h with real credentials
# Add config.h to .gitignore
```

### 2. Monitor in Separate Window
```bash
# Keep monitoring while developing
pio device monitor &
```

### 3. Quick Rebuild
```bash
# Clean and rebuild
pio run --target clean && pio run --target upload
```

### 4. Use OTA for Faster Development
After initial USB flash, OTA is much faster:
```bash
pio run -e esp32dev-ota --target upload
```

## 🆘 Getting Help

1. Check serial monitor output
2. Review `firmware/README.md`
3. Search [PlatformIO Community](https://community.platformio.org/)
4. Open GitHub issue with:
   - Error output
   - platformio.ini
   - Board/OS info

## ✅ Summary - You're All Set!

Your edge layer is **production-ready** with:

✅ Professional PlatformIO project structure
✅ Complete ESP32 sensor code with filtering
✅ Complete ESP8266 actuator control
✅ WiFi/MQTT communication
✅ JSON data serialization
✅ Automatic library management
✅ OTA update capability
✅ Serial monitoring & debugging
✅ Comprehensive documentation

**Start developing:** `pio run --target upload` 🚀

---

*Need help? Check `firmware/README.md` or open an issue on GitHub!*
