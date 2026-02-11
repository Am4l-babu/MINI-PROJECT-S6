/**
 * Configuration Header for ESP8266 Controller
 *
 * Edit this file to configure WiFi, MQTT, and actuator settings
 */

#ifndef CONFIG_H
#define CONFIG_H

// ===========================
// WiFi Configuration
// ===========================
#define WIFI_SSID "your_wifi_ssid"
#define WIFI_PASSWORD "your_wifi_password"

// ===========================
// MQTT Configuration
// ===========================
#define MQTT_BROKER "192.168.1.100"  // IP address of your MQTT broker
#define MQTT_PORT 1883
#define MQTT_USER ""                 // Leave empty if no authentication
#define MQTT_PASSWORD ""

// MQTT Topics
#define MQTT_TOPIC_CONTROL "actuators/control"
#define MQTT_TOPIC_STATUS "actuators/status"

// ===========================
// Device Configuration
// ===========================
#define DEVICE_ID "ESP8266-CONTROLLER-01"  // Unique device identifier

// ===========================
// Relay Pin Configuration (NodeMCU)
// ===========================
#define PUMP_RELAY_PIN D1    // GPIO5
#define FAN_RELAY_PIN D2     // GPIO4
#define LIGHT_RELAY_PIN D3   // GPIO0
#define VALVE_RELAY_PIN D4   // GPIO2

// PWM Pin for Light Dimming
#define LIGHT_PWM_PIN D5     // GPIO14

// ===========================
// Relay Configuration
// ===========================
// Relay logic level (some relays are active LOW, others active HIGH)
#define RELAY_ON HIGH
#define RELAY_OFF LOW

// ===========================
// PWM Configuration
// ===========================
#define PWM_FREQUENCY 1000   // Hz
#define PWM_RANGE 1023       // 10-bit PWM (0-1023)

// ===========================
// Safety Limits
// ===========================
#define MAX_PUMP_DURATION 300000   // Maximum pump run time (5 minutes)
#define MIN_PUMP_INTERVAL 30000    // Minimum time between pump activations (30 seconds)

// ===========================
// Timing Configuration (milliseconds)
// ===========================
#define STATUS_PUBLISH_INTERVAL 10000    // Publish status every 10 seconds
#define MQTT_RECONNECT_INTERVAL 5000     // Retry MQTT connection every 5 seconds

// ===========================
// Advanced Configuration
// ===========================
// Relay test mode (blink all relays on startup)
#define ENABLE_RELAY_TEST true
#define RELAY_TEST_DURATION 200  // milliseconds

// Enable/Disable features
#define ENABLE_OTA true              // Over-The-Air updates
#define ENABLE_WATCHDOG true         // Software watchdog timer

#endif // CONFIG_H
