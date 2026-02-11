# ESP32 Sensor Node Firmware

## Overview

This firmware runs on ESP32 microcontrollers to collect environmental data from multiple sensors and transmit it via MQTT protocol.

## Sensors Supported

- DHT22: Temperature and Humidity
- BH1750: Light Intensity
- Capacitive Soil Moisture Sensor
- pH Sensor (analog)
- EC Sensor (analog)

## Features

- WiFi connectivity
- MQTT publish/subscribe
- Moving average filter for soil moisture
- JSON payload format
- Auto-reconnect functionality
- Sensor calibration support

## Hardware Connections

### ESP32 Pin Configuration

| Sensor | Pin | Type |
|--------|-----|------|
| DHT22 | GPIO 4 | Digital |
| BH1750 | SDA: GPIO 21, SCL: GPIO 22 | I2C |
| Soil Moisture | GPIO 34 | Analog |
| pH Sensor | GPIO 35 | Analog |
| EC Sensor | GPIO 32 | Analog |

## Dependencies

Install the following libraries via Arduino Library Manager:

- WiFi (built-in)
- PubSubClient by Nick O'Leary
- DHT sensor library by Adafruit
- Adafruit Unified Sensor
- BH1750 by Christopher Laws

## Configuration

1. Copy `config.h.example` to `config.h`
2. Edit `config.h` with your settings:
   - WiFi SSID and password
   - MQTT broker IP and credentials
   - Device ID
   - Sensor calibration values

## Installation

### Using Arduino IDE

1. Open `esp32-sensor-node.ino` in Arduino IDE
2. Install required libraries
3. Configure `config.h`
4. Select board: "ESP32 Dev Module"
5. Select correct COM port
6. Click Upload

### Using PlatformIO

```bash
cd firmware/esp32-sensor-node
pio run --target upload
pio device monitor
```

## Sensor Calibration

### Soil Moisture Sensor

1. Place sensor in dry soil, note the reading
2. Place sensor in saturated soil, note the reading
3. Update `SOIL_MOISTURE_DRY` and `SOIL_MOISTURE_WET` in `config.h`

### pH Sensor

1. Calibrate with pH 4.0, 7.0, and 10.0 buffer solutions
2. Adjust the conversion formula in `publishSensorData()`
3. Set `PH_OFFSET` if needed

### EC Sensor

1. Calibrate with standard EC solution (1413 μS/cm)
2. Adjust `EC_K_VALUE` based on calibration

## MQTT Topics

### Published Topics

- `sensors/data`: JSON payload with all sensor readings

Example payload:
```json
{
  "device_id": "ESP32-SENSOR-01",
  "timestamp": 123456,
  "temperature": 25.5,
  "humidity": 60.2,
  "light": 450.0,
  "soil_moisture": 45.5,
  "ph": 6.8,
  "ec": 1200.5
}
```

### Subscribed Topics

- `sensors/command`: Receive control commands

## Troubleshooting

### WiFi not connecting

- Check SSID and password
- Ensure 2.4GHz WiFi network
- Check signal strength

### MQTT connection fails

- Verify broker IP and port
- Check username and password
- Ensure broker is running

### Sensor readings incorrect

- Check wiring connections
- Verify sensor power supply
- Calibrate sensors
- Check analog reference voltage

## Power Consumption

- Active (WiFi + sensors): ~160mA
- Deep sleep (future implementation): ~10μA

## Future Enhancements

- [ ] Deep sleep mode for battery operation
- [ ] OTA (Over-The-Air) firmware updates
- [ ] SD card logging as backup
- [ ] Camera integration for plant imaging
- [ ] Local web server for configuration
