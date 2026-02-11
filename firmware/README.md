# Edge Layer Firmware

PlatformIO-based firmware for ESP32 and ESP8266 microcontrollers.

## Project Structure

```
firmware/
├── esp32-sensor-node/          # ESP32 sensor data acquisition
│   ├── platformio.ini         # PlatformIO configuration
│   ├── src/
│   │   └── main.cpp           # Main application code
│   ├── include/
│   │   ├── config.h           # WiFi & MQTT configuration
│   │   └── sensors.h          # Sensor helper functions
│   └── test/                  # Unit tests
│
└── esp8266-controller/        # ESP8266 actuator control
    ├── platformio.ini         # PlatformIO configuration
    ├── src/
    │   └── main.cpp           # Main application code
    ├── include/
    │   ├── config.h           # WiFi & MQTT configuration
    │   └── actuators.h        # Actuator control library
    └── test/                  # Unit tests
```

## Prerequisites

### Install PlatformIO

**Using VS Code:**
1. Install [Visual Studio Code](https://code.visualstudio.com/)
2. Install PlatformIO IDE extension from Extensions marketplace

**Using CLI:**
```bash
# Python 3.6+ required
pip install platformio

# Or using Homebrew (macOS)
brew install platformio
```

### Hardware Requirements

**ESP32 Sensor Node:**
- ESP32 DevKit V1 or similar
- DHT22 temperature/humidity sensor
- BH1750 light sensor
- Capacitive soil moisture sensor
- pH sensor (analog)
- EC sensor (analog)

**ESP8266 Controller:**
- NodeMCU v2 (ESP8266)
- 4-channel relay module (5V)
- 12V power supply for actuators
- Water pump, fan, grow lights

## Quick Start

### 1. Configure WiFi and MQTT

Edit configuration files for each project:

**ESP32:** `esp32-sensor-node/include/config.h`
```cpp
#define WIFI_SSID "your_wifi_ssid"
#define WIFI_PASSWORD "your_password"
#define MQTT_BROKER "192.168.1.100"
```

**ESP8266:** `esp8266-controller/include/config.h`
```cpp
#define WIFI_SSID "your_wifi_ssid"
#define WIFI_PASSWORD "your_password"
#define MQTT_BROKER "192.168.1.100"
```

### 2. Build and Upload

**Using PlatformIO CLI:**

```bash
# ESP32 Sensor Node
cd firmware/esp32-sensor-node
pio run --target upload
pio device monitor

# ESP8266 Controller
cd firmware/esp8266-controller
pio run --target upload
pio device monitor
```

**Using VS Code:**
1. Open project folder in VS Code
2. PlatformIO will auto-detect platformio.ini
3. Click "Upload" button in status bar
4. Click "Serial Monitor" to view output

### 3. Verify Communication

```bash
# Subscribe to sensor data
mosquitto_sub -h localhost -t "sensors/data" -v

# Send test command to actuators
mosquitto_pub -h localhost -t "actuators/control" -m '{"pump":"on","duration":5000}'
```

## PlatformIO Commands

### Building

```bash
# Build project
pio run

# Build specific environment
pio run -e esp32dev

# Clean build files
pio run --target clean
```

### Uploading

```bash
# Upload to device
pio run --target upload

# Upload via OTA (Over-The-Air)
pio run -e esp32dev-ota --target upload

# Specify upload port
pio run --target upload --upload-port COM3
```

### Monitoring

```bash
# Serial monitor
pio device monitor

# Monitor with baud rate
pio device monitor -b 115200

# Monitor with filters
pio device monitor --filter esp32_exception_decoder
```

### Testing

```bash
# Run tests
pio test

# Run specific test
pio test -e esp32dev
```

## Sensor Calibration

### Soil Moisture Sensor

1. Remove sensor from soil (dry reading):
   ```bash
   pio device monitor
   # Note the raw ADC value (e.g., 850)
   ```

2. Place in water (wet reading):
   ```bash
   # Note the raw ADC value (e.g., 450)
   ```

3. Update `config.h`:
   ```cpp
   #define DRY_VALUE 850
   #define WET_VALUE 450
   ```

### pH Sensor

1. Use pH buffer solutions (4.0, 7.0, 10.0)
2. Record voltage readings for each
3. Calculate calibration formula
4. Update conversion in `main.cpp`

### EC Sensor

1. Use standard EC solution (1413 μS/cm)
2. Adjust `EC_K_VALUE` in `config.h`

## Troubleshooting

### Upload Failed

```bash
# Check available ports
pio device list

# Try different upload speed
# In platformio.ini:
upload_speed = 115200
```

### Compilation Errors

```bash
# Update platform
pio platform update

# Clean and rebuild
pio run --target clean
pio run
```

### Library Issues

```bash
# Update libraries
pio lib update

# Install specific library
pio lib install "bblanchon/ArduinoJson@^6.21.3"
```

### Serial Monitor Not Working

```bash
# Check permissions (Linux/Mac)
sudo usermod -a -G dialout $USER
# Logout and login again

# Windows: Check COM port in Device Manager
```

## OTA (Over-The-Air) Updates

### Enable OTA

1. First upload via USB
2. Device will advertise OTA service
3. Subsequent uploads can use OTA:

```bash
pio run -e esp32dev-ota --target upload
```

### Configure OTA

In `platformio.ini`:
```ini
[env:esp32dev-ota]
upload_protocol = espota
upload_port = 192.168.1.100  # Device IP
upload_flags =
    --port=3232
    --auth=yourpassword
```

## Development Workflow

### 1. Create Feature Branch
```bash
git checkout -b feature/new-sensor
```

### 2. Make Changes
- Edit source files
- Update configuration
- Add tests

### 3. Build and Test
```bash
pio run
pio test
pio run --target upload
```

### 4. Commit and Push
```bash
git add .
git commit -m "Add: New sensor support"
git push origin feature/new-sensor
```

## Pin Mapping Reference

### ESP32 DevKit V1

| Pin | Function | Sensor/Actuator |
|-----|----------|-----------------|
| GPIO4 | DHT22 Data | Temperature/Humidity |
| GPIO21 | I2C SDA | BH1750 Light Sensor |
| GPIO22 | I2C SCL | BH1750 Light Sensor |
| GPIO34 | ADC | Soil Moisture |
| GPIO35 | ADC | pH Sensor |
| GPIO32 | ADC | EC Sensor |

### ESP8266 NodeMCU

| Pin | GPIO | Function | Actuator |
|-----|------|----------|----------|
| D1 | GPIO5 | Relay 1 | Water Pump |
| D2 | GPIO4 | Relay 2 | Fan |
| D3 | GPIO0 | Relay 3 | Grow Light |
| D4 | GPIO2 | Relay 4 | Solenoid Valve |
| D5 | GPIO14 | PWM | Light Dimming |

## Advanced Features

### Deep Sleep (ESP32)

For battery-powered operation:

```cpp
#define ENABLE_DEEP_SLEEP true
#define SLEEP_DURATION 300  // seconds

// In setup():
esp_sleep_enable_timer_wakeup(SLEEP_DURATION * 1000000ULL);
// Read sensors, publish data
esp_deep_sleep_start();
```

### Watchdog Timer

Automatically resets if system hangs:

```cpp
#include <esp_task_wdt.h>

void setup() {
    esp_task_wdt_init(30, true);  // 30 second timeout
    esp_task_wdt_add(NULL);
}

void loop() {
    esp_task_wdt_reset();  // Feed the watchdog
    // Your code
}
```

## Additional Resources

- [PlatformIO Documentation](https://docs.platformio.org/)
- [ESP32 Arduino Core](https://github.com/espressif/arduino-esp32)
- [ESP8266 Arduino Core](https://github.com/esp8266/Arduino)
- [MQTT PubSubClient](https://github.com/knolleary/pubsubclient)
