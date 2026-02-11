// WiFi Configuration
#define WIFI_SSID "your_wifi_ssid"
#define WIFI_PASSWORD "your_wifi_password"

// MQTT Configuration
#define MQTT_BROKER "192.168.1.100"  // Replace with your MQTT broker IP
#define MQTT_PORT 1883
#define MQTT_USER "your_mqtt_username"
#define MQTT_PASSWORD "your_mqtt_password"

// MQTT Topics
#define MQTT_TOPIC_SENSORS "sensors/data"
#define MQTT_TOPIC_COMMAND "sensors/command"

// Device Identification
#define DEVICE_ID "ESP32-SENSOR-01"

// Sensor Calibration Values
// Adjust these based on your sensor calibration
#define SOIL_MOISTURE_DRY 850
#define SOIL_MOISTURE_WET 450
#define PH_OFFSET 0.0
#define EC_K_VALUE 1.0
