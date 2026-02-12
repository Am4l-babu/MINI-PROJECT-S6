/**
 * Configuration Header for ESP32 Sensor Node
 *
 * Edit this file to configure WiFi, MQTT, and sensor settings
 */

#ifndef CONFIG_H
#define CONFIG_H

// ===========================
// WiFi Configuration
// ===========================
#define WIFI_SSID "Keralavision@1994"
#define WIFI_PASSWORD "babu7362"

// ===========================
// MQTT Configuration
// ===========================
#define MQTT_BROKER "192.168.1.5"  // IP address of your MQTT broker
#define MQTT_PORT 1883
#define MQTT_USER ""                 // Leave empty if no authentication
#define MQTT_PASSWORD ""

// MQTT Topics
#define MQTT_TOPIC_SENSORS "sensors/data"
#define MQTT_TOPIC_COMMAND "sensors/command"
#define MQTT_TOPIC_STATUS "sensors/status"

// ===========================
// Device Configuration
// ===========================
#define DEVICE_ID "ESP32-SENSOR-01"  // Unique device identifier

// ===========================
// Sensor Pin Configuration
// ===========================
// DHT11 Temperature & Humidity (Range: 20-90% RH, 0-50°C)
#define DHT_PIN 4
#define DHT_TYPE DHT11

// BH1750 Light Sensor (I2C)
#define I2C_SDA 21
#define I2C_SCL 22

// Analog Sensors
#define SOIL_MOISTURE_PIN 34  // ADC1_CH6
#define PH_SENSOR_PIN 35      // ADC1_CH7
#define EC_SENSOR_PIN 32      // ADC1_CH4

// ===========================
// Actuator Pin Configuration (MVP - All-in-One)
// ===========================
#define PUMP_RELAY_PIN 25     // Water Pump Relay
#define FAN_RELAY_PIN 26      // Ventilation Fan Relay
#define LIGHT_RELAY_PIN 27    // Grow Light Relay
#define VALVE_RELAY_PIN 14    // Solenoid Valve Relay
#define LIGHT_PWM_PIN 33      // LED PWM for dimming

// ===========================
// Sensor Calibration
// ===========================
// Soil Moisture Calibration Values
#define DRY_VALUE 850   // ADC value when dry (calibrate this)
#define WET_VALUE 450   // ADC value when wet (calibrate this)

// pH Sensor Calibration
#define PH_OFFSET 0.0   // Calibration offset

// EC Sensor Calibration
#define EC_K_VALUE 1.0  // Cell constant (calibrate with standard solution)

// ===========================
// Timing Configuration (milliseconds)
// ===========================
#define SENSOR_READ_INTERVAL 2000      // Read sensors every 2 seconds
#define MQTT_PUBLISH_INTERVAL 5000     // Publish data every 5 seconds
#define MQTT_RECONNECT_INTERVAL 5000   // Retry MQTT connection every 5 seconds

// ===========================
// Filter Configuration
// ===========================
#define FILTER_SIZE 5  // Moving average filter window size

// ===========================
// Advanced Configuration
// ===========================
// Watchdog timer (milliseconds)
#define WDT_TIMEOUT 30000

// Enable/Disable features
#define ENABLE_OTA true        // Over-The-Air updates
#define ENABLE_DEEP_SLEEP false // Deep sleep mode (for battery operation)

// Deep sleep interval (seconds) - only if ENABLE_DEEP_SLEEP is true
#define SLEEP_DURATION 300

#endif // CONFIG_H
