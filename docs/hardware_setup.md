# Hardware Setup Guide

## Required Components

### Sensors

| Component | Model | Quantity | Purpose |
|-----------|-------|----------|---------|
| Temperature/Humidity Sensor | DHT22 or SHT31 | 1 | Air temperature and humidity |
| Light Sensor | BH1750 | 1 | Light intensity (lux) |
| Soil Moisture Sensor | Capacitive type | 1-3 | Soil water content |
| pH Sensor | Analog pH sensor | 1 | Nutrient solution pH |
| EC Sensor | TDS/EC sensor | 1 | Electrical conductivity |
| Water Level Sensor | Ultrasonic or float | 1 | Reservoir level |

### Microcontrollers

| Component | Model | Quantity | Purpose |
|-----------|-------|----------|---------|
| Sensor Node | ESP32 DevKit | 1 | Sensor data collection |
| Actuator Controller | ESP8266 NodeMCU | 1 | Control pump, fan, lights |
| Fog Node | Raspberry Pi 4 (4GB+) | 1 | Local processing |

### Actuators

| Component | Specification | Quantity | Purpose |
|-----------|---------------|----------|---------|
| Water Pump | 12V DC, 5W | 1 | Irrigation |
| Solenoid Valve | 12V DC | 1-2 | Water flow control |
| Grow Light | LED, 20-50W | 1 | Plant illumination |
| Ventilation Fan | 12V DC | 1 | Air circulation |
| Relay Module | 4-channel, 5V | 1 | Actuator switching |

### Power Supply

- 12V DC power adapter (3A minimum)
- 5V USB power supplies for microcontrollers
- Power distribution board (optional)

### Miscellaneous

- Jumper wires (male-to-male, male-to-female)
- Breadboard or PCB
- Resistors (10kΩ pull-up)
- Capacitors (100μF for power smoothing)
- Enclosure for electronics
- Waterproof connectors

## Assembly Instructions

### Step 1: Microcontroller Setup

#### ESP32 Sensor Node

1. **DHT22 Connection:**
   - VCC → 3.3V
   - GND → GND
   - DATA → GPIO 4

2. **BH1750 Connection (I2C):**
   - VCC → 3.3V
   - GND → GND
   - SDA → GPIO 21
   - SCL → GPIO 22

3. **Soil Moisture Sensor:**
   - VCC → 3.3V
   - GND → GND
   - AOUT → GPIO 34 (ADC1)

4. **pH Sensor:**
   - VCC → 3.3V
   - GND → GND
   - AOUT → GPIO 35 (ADC1)

5. **EC Sensor:**
   - VCC → 3.3V
   - GND → GND
   - AOUT → GPIO 32 (ADC1)

**Wiring Diagram:**
```
ESP32
├── GPIO 4  ──── DHT22 Data
├── GPIO 21 ──── BH1750 SDA
├── GPIO 22 ──── BH1750 SCL
├── GPIO 34 ──── Soil Moisture Analog
├── GPIO 35 ──── pH Sensor Analog
└── GPIO 32 ──── EC Sensor Analog
```

#### ESP8266 Actuator Controller

1. **Relay Module Connection:**
   - VCC → 5V (external power recommended)
   - GND → GND
   - IN1 → D1 (Pump relay)
   - IN2 → D2 (Fan relay)
   - IN3 → D3 (Light relay)
   - IN4 → D4 (Valve relay)

2. **PWM for Light Dimming:**
   - D5 → MOSFET gate (for PWM dimming)

**Wiring Diagram:**
```
ESP8266
├── D1 ──── Relay 1 (Pump)
├── D2 ──── Relay 2 (Fan)
├── D3 ──── Relay 3 (Light)
├── D4 ──── Relay 4 (Valve)
└── D5 ──── MOSFET (PWM dimming)
```

### Step 2: Power Distribution

1. **12V Power Rail:**
   - Connect to pump, lights, fan
   - Use relay module to switch

2. **5V Power Rail:**
   - ESP8266 (via USB or regulator)
   - Relay module logic (if needed)

3. **3.3V Power Rail:**
   - ESP32 provides 3.3V for sensors
   - External regulator if current exceeds 500mA

**Power Schematic:**
```
12V Adapter
├── Relay COM ──── Pump (+)
├── Relay COM ──── Fan (+)
└── Relay COM ──── Light (+)

5V Regulator
├── ESP8266 VIN
└── Relay Module VCC (optional)

3.3V (from ESP32)
├── DHT22
├── BH1750
├── Soil Moisture
├── pH Sensor
└── EC Sensor
```

### Step 3: Sensor Calibration

#### Soil Moisture Sensor

1. **Dry Calibration:**
   - Remove sensor from soil
   - Let it dry completely
   - Note ADC reading (e.g., 850)

2. **Wet Calibration:**
   - Submerge in water
   - Note ADC reading (e.g., 450)

3. **Update Configuration:**
   - Edit `firmware/esp32-sensor-node/config.h`
   - Set `SOIL_MOISTURE_DRY` and `SOIL_MOISTURE_WET`

#### pH Sensor

1. **Buffer Solution Calibration:**
   - Use pH 4.0, 7.0, and 10.0 buffers
   - Record voltage readings
   - Calculate linear regression
   - Update conversion formula in code

#### EC Sensor

1. **Standard Solution Calibration:**
   - Use 1413 μS/cm calibration solution
   - Adjust K value in configuration

### Step 4: Physical Installation

1. **Sensor Placement:**
   - DHT22: Above plant canopy
   - BH1750: At plant level
   - Soil moisture: In root zone (multiple sensors for better coverage)
   - pH/EC sensors: In nutrient reservoir

2. **Actuator Installation:**
   - Mount grow light 20-40cm above plants
   - Position fan for air circulation
   - Connect pump to irrigation tubing
   - Install solenoid valve in water line

3. **Wiring Management:**
   - Use cable ties
   - Label all connections
   - Waterproof outdoor connections
   - Keep electronics dry

### Step 5: Testing

1. **Power-On Test:**
   - Check all voltage rails
   - Verify LED indicators

2. **Sensor Test:**
   - Upload firmware
   - Monitor serial output
   - Verify sensor readings are reasonable

3. **Actuator Test:**
   - Send MQTT test commands
   - Verify relay clicking
   - Check pump operation
   - Test fan and lights

4. **System Integration Test:**
   - Run all layers together
   - Verify data flow to cloud
   - Test automated control logic

## Troubleshooting

### Sensors Not Reading

- Check power connections (3.3V and GND)
- Verify I2C pull-up resistors (4.7kΩ)
- Use I2C scanner to detect BH1750 address
- Check analog sensor wiring

### Relay Not Switching

- Verify relay module power (may need external 5V)
- Check logic level (5V relay with 3.3V ESP may need level shifter)
- Measure GPIO output voltage
- Test relay manually with jumper

### ESP32/ESP8266 Not Connecting to WiFi

- Verify SSID and password
- Ensure 2.4GHz network (not 5GHz)
- Check signal strength
- Disable MAC filtering on router

### Inaccurate Sensor Readings

- Recalibrate sensors
- Check for loose connections
- Replace faulty sensors
- Add filtering in software

## Safety Warnings

⚠️ **Electrical Safety:**
- Disconnect power before wiring
- Use proper insulation
- Keep water away from electronics
- Use GFCI outlet for water pump

⚠️ **Component Ratings:**
- Do not exceed voltage ratings
- Check current capacity of relays
- Use heat sinks for regulators if needed

⚠️ **Chemical Safety:**
- Handle pH calibration buffers carefully
- Store nutrient solutions properly
