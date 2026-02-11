# ESP8266 Actuator Controller

Relay-based actuator control system for micro-farming automation.

## Features

- **4-Channel Relay Control**
  - Water pump
  - Ventilation fan
  - Grow lights
  - Solenoid valve

- **PWM Light Dimming**
  - 0-100% intensity control
  - Smooth transitions

- **Safety Features**
  - Maximum pump run time limit
  - Minimum interval between pump activations
  - Automatic safety shutoff

- **MQTT Communication**
  - Command reception
  - Status reporting
  - Automatic reconnection

## Hardware Setup

### Pin Connections

| Actuator | Pin | GPIO | Function |
|----------|-----|------|----------|
| Water Pump | D1 | GPIO5 | Relay 1 |
| Fan | D2 | GPIO4 | Relay 2 |
| Grow Light | D3 | GPIO0 | Relay 3 |
| Solenoid Valve | D4 | GPIO2 | Relay 4 |
| Light PWM | D5 | GPIO14 | PWM Dimming |

### Wiring Diagram

```
ESP8266 (NodeMCU)    4-Channel Relay Module
-----------------    ----------------------
5V/VIN ------------- VCC (if relay needs 5V)
GND ---------------- GND
D1 (GPIO5) --------- IN1 (Pump)
D2 (GPIO4) --------- IN2 (Fan)
D3 (GPIO0) --------- IN3 (Light)
D4 (GPIO2) --------- IN4 (Valve)

Relay Module         12V Actuators
------------         -------------
COM1 --------------- 12V Supply +
NO1 ---------------- Pump +

COM2 --------------- 12V Supply +
NO2 ---------------- Fan +

COM3 --------------- 12V Supply +
NO3 ---------------- Light +

COM4 --------------- 12V Supply +
NO4 ---------------- Valve +
```

### Power Supply

- **ESP8266:** 5V via USB or VIN pin
- **Relay Module:** Usually powered by ESP8266
- **Actuators:** 12V DC adapter (3A minimum)

**Important:** Keep actuator power separate from ESP8266 power to prevent brownouts.

## Quick Start

### 1. Install PlatformIO

```bash
pip install platformio
```

### 2. Configure Settings

Edit `include/config.h`:

```cpp
#define WIFI_SSID "your_wifi_name"
#define WIFI_PASSWORD "your_password"
#define MQTT_BROKER "192.168.1.100"
#define DEVICE_ID "ESP8266-CONTROLLER-01"
```

### 3. Check Relay Logic

Some relays are active LOW, others active HIGH:

```cpp
// Set based on your relay module
#define RELAY_ON HIGH   // or LOW
#define RELAY_OFF LOW   // or HIGH
```

### 4. Build and Upload

```bash
cd firmware/esp8266-controller
pio run --target upload
pio device monitor
```

### 5. Test Relays

On startup, the controller will automatically test all relays in sequence.

## MQTT Control

### Command Topic

`actuators/control`

### Command Format

```json
{
  "pump": "on",
  "duration": 30000,
  "fan": "on",
  "light": "on",
  "light_intensity": 80,
  "valve": "on"
}
```

### Examples

**Activate pump for 30 seconds:**
```bash
mosquitto_pub -t "actuators/control" -m '{"pump":"on","duration":30000}'
```

**Turn on fan:**
```bash
mosquitto_pub -t "actuators/control" -m '{"fan":"on"}'
```

**Set light intensity to 50%:**
```bash
mosquitto_pub -t "actuators/control" -m '{"light":"on","light_intensity":50}'
```

**Turn everything off:**
```bash
mosquitto_pub -t "actuators/control" -m '{"pump":"off","fan":"off","light":"off","valve":"off"}'
```

## Status Reporting

### Status Topic

`actuators/status`

### Status Format

Published every 10 seconds:

```json
{
  "device_id": "ESP8266-CONTROLLER-01",
  "timestamp": 123456,
  "pump": false,
  "fan": true,
  "light": true,
  "valve": false,
  "light_intensity": 80,
  "rssi": -45
}
```

## Safety Configuration

### Pump Safety

```cpp
#define MAX_PUMP_DURATION 300000    // 5 minutes max run time
#define MIN_PUMP_INTERVAL 30000     // 30 seconds minimum between runs
```

The controller will automatically:
- Stop pump after MAX_PUMP_DURATION
- Reject new pump commands within MIN_PUMP_INTERVAL

### Emergency Stop

All actuators can be turned off via MQTT:

```bash
mosquitto_pub -t "actuators/control" -m '{"pump":"off","fan":"off","light":"off","valve":"off"}'
```

## Configuration Options

### Timing

```cpp
#define STATUS_PUBLISH_INTERVAL 10000   // Publish status every 10 seconds
#define MQTT_RECONNECT_INTERVAL 5000    // Reconnect attempt every 5 seconds
```

### PWM

```cpp
#define PWM_FREQUENCY 1000   // PWM frequency (Hz)
#define PWM_RANGE 1023       // 10-bit resolution
```

### Relay Test

```cpp
#define ENABLE_RELAY_TEST true       // Test relays on startup
#define RELAY_TEST_DURATION 200      // Test duration (ms)
```

## Troubleshooting

### Relays Not Clicking

- Check relay module power supply
- Verify GPIO pin assignments
- Try reversing `RELAY_ON` and `RELAY_OFF` logic
- Check for 5V relay with 3.3V logic (may need level shifter)

### ESP8266 Resets When Relay Activates

- **Brownout** - Relay module drawing too much current
- Solution: Power relay module separately
- Add capacitor (100-1000μF) across ESP8266 power

### WiFi Unstable

- Relay switching causes electrical noise
- Add ferrite beads on power lines
- Use shielded cables
- Keep WiFi antenna away from relays and high-current wires

### Pump Runs Continuously

- Software watchdog should stop it
- Check `MAX_PUMP_DURATION` setting
- Verify MQTT commands
- Add manual emergency stop switch

## Advanced Usage

### Custom Actuator

Add new actuators in `actuators.h`:

```cpp
// Add new pin definition in config.h
#define NEW_ACTUATOR_PIN D6

// Add control method in actuators.h
void setNewActuator(bool state) {
    digitalWrite(NEW_ACTUATOR_PIN, state ? RELAY_ON : RELAY_OFF);
}
```

### OTA Updates

```bash
# First upload via USB
pio run --target upload

# Subsequent updates via WiFi
pio run -e nodemcuv2-ota --target upload
```

### Scheduling

Integrate with fog layer for automated schedules:

```python
# Fog layer example
def schedule_irrigation():
    if current_hour in [6, 18]:  # Water at 6 AM and 6 PM
        mqtt_publish("actuators/control", '{"pump":"on","duration":60000}')
```

## Performance

- **Power Consumption:** ~80mA (idle), ~120mA (all relays on)
- **Response Time:** <50ms from MQTT command to relay activation
- **WiFi Range:** ~50m indoors
- **Max Relay Switching:** ~10Hz (not recommended for continuous use)

## Safety Warnings

⚠️ **Electrical Safety**
- Disconnect power before wiring
- Use proper insulation
- Keep water away from electronics
- Use GFCI/RCD protection for water pumps

⚠️ **Relay Ratings**
- Check relay current capacity (usually 10A)
- Don't exceed voltage rating
- Use heat sinks for high-current loads

## License

MIT License
