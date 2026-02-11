/**
 * ESP32 Sensor Node - Enhanced with Calibration Mode
 *
 * Features:
 * - Multi-sensor data acquisition
 * - MQTT communication
 * - Calibration mode via dashboard commands
 * - Real-time raw value reporting
 * - Configuration update via MQTT
 */

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <Wire.h>
#include <BH1750.h>
#include <ArduinoJson.h>
#include <Preferences.h>
#include "config.h"
#include "sensors.h"

// WiFi and MQTT clients
WiFiClient espClient;
PubSubClient mqttClient(espClient);

// Sensor objects
DHT dht(DHT_PIN, DHT_TYPE);
BH1750 lightMeter;
SensorFilter soilMoistureFilter(FILTER_SIZE);

// Preferences for storing calibration
Preferences preferences;

// Calibration mode
bool calibrationMode = false;
String calibratingSensor = "";

// Calibration values (loaded from EEPROM)
struct CalibrationData {
    int soilDry = 2800;
    int soilWet = 1200;
    float phOffset = 0.0;
    float ecKValue = 1.0;
} calibration;

// Timing variables
unsigned long lastSensorRead = 0;
unsigned long lastMqttPublish = 0;
unsigned long lastReconnect = 0;
unsigned long lastHeartbeat = 0;

// Sensor data structure
struct SensorData {
    float temperature;
    float humidity;
    float light;
    float soilMoisture;
    int soilMoistureRaw;
    float ph;
    int phRaw;
    float ec;
    int ecRaw;
    unsigned long timestamp;
};

SensorData currentData;

// Function prototypes
void setupWiFi();
void setupMQTT();
void reconnectWiFi();
void reconnectMQTT();
void readSensors();
void publishSensorData();
void publishCalibrationData();
void mqttCallback(char* topic, byte* payload, unsigned int length);
void handleCalibrationCommand(JsonDocument& doc);
void handleConfigUpdate(JsonDocument& doc);
void loadCalibration();
void saveCalibration();
float readSoilMoisture();
float readpH();
float readEC();

void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println("\n\n╔════════════════════════════════════════╗");
    Serial.println("║  ESP32 Smart Farming Sensor Node      ║");
    Serial.println("║  With Calibration Support              ║");
    Serial.println("╚════════════════════════════════════════╝\n");

    // Initialize preferences
    preferences.begin("farming", false);
    loadCalibration();

    // Initialize I2C
    Wire.begin(I2C_SDA, I2C_SCL);

    // Initialize sensors
    Serial.println("🔧 Initializing sensors...");
    dht.begin();

    if (lightMeter.begin(BH1750::CONTINUOUS_HIGH_RES_MODE)) {
        Serial.println("✓ BH1750 Light Sensor");
    } else {
        Serial.println("✗ BH1750 initialization failed");
    }

    // Configure analog pins
    pinMode(SOIL_MOISTURE_PIN, INPUT);
    pinMode(PH_SENSOR_PIN, INPUT);
    pinMode(EC_SENSOR_PIN, INPUT);

    // Configure analog resolution
    analogReadResolution(12);
    analogSetAttenuation(ADC_11db);

    Serial.println("✓ DHT22 Temperature & Humidity");
    Serial.println("✓ Soil Moisture Sensor");
    Serial.println("✓ pH Sensor");
    Serial.println("✓ EC Sensor\n");

    // Connect to WiFi
    setupWiFi();

    // Setup MQTT
    setupMQTT();

    Serial.println("╔════════════════════════════════════════╗");
    Serial.println("║  System Ready - Starting Data Loop    ║");
    Serial.println("╚════════════════════════════════════════╝\n");
}

void loop() {
    // Maintain WiFi connection
    if (WiFi.status() != WL_CONNECTED) {
        reconnectWiFi();
    }

    // Maintain MQTT connection
    if (!mqttClient.connected()) {
        unsigned long now = millis();
        if (now - lastReconnect > MQTT_RECONNECT_INTERVAL) {
            lastReconnect = now;
            reconnectMQTT();
        }
    }
    mqttClient.loop();

    unsigned long now = millis();

    // Read sensors at specified interval
    if (now - lastSensorRead >= SENSOR_READ_INTERVAL) {
        lastSensorRead = now;
        readSensors();
    }

    // Publish data at specified interval
    if (now - lastMqttPublish >= MQTT_PUBLISH_INTERVAL) {
        lastMqttPublish = now;

        if (calibrationMode) {
            publishCalibrationData();
        } else {
            publishSensorData();
        }
    }

    // Send heartbeat every 30 seconds
    if (now - lastHeartbeat >= 30000) {
        lastHeartbeat = now;
        StaticJsonDocument<128> doc;
        doc["device_id"] = DEVICE_ID;
        doc["status"] = "online";
        doc["uptime"] = millis() / 1000;
        doc["rssi"] = WiFi.RSSI();

        char buffer[128];
        serializeJson(doc, buffer);
        mqttClient.publish(MQTT_TOPIC_STATUS, buffer, true);
    }

    delay(10);
}

void setupWiFi() {
    Serial.println("📡 Connecting to WiFi...");
    Serial.print("SSID: ");
    Serial.println(WIFI_SSID);

    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 30) {
        delay(500);
        Serial.print(".");
        attempts++;
    }

    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\n✓ WiFi connected!");
        Serial.print("IP address: ");
        Serial.println(WiFi.localIP());
        Serial.print("Signal strength: ");
        Serial.print(WiFi.RSSI());
        Serial.println(" dBm\n");
    } else {
        Serial.println("\n✗ WiFi connection failed!");
    }
}

void reconnectWiFi() {
    Serial.println("WiFi disconnected. Reconnecting...");
    WiFi.disconnect();
    delay(1000);
    setupWiFi();
}

void setupMQTT() {
    mqttClient.setServer(MQTT_BROKER, MQTT_PORT);
    mqttClient.setCallback(mqttCallback);
    mqttClient.setBufferSize(1024);
    reconnectMQTT();
}

void reconnectMQTT() {
    if (WiFi.status() != WL_CONNECTED) {
        return;
    }

    Serial.print("📨 Connecting to MQTT broker... ");

    String clientId = String(DEVICE_ID) + "-" + String(random(0xffff), HEX);

    bool connected = false;
    if (strlen(MQTT_USER) > 0 && strlen(MQTT_PASSWORD) > 0) {
        connected = mqttClient.connect(clientId.c_str(), MQTT_USER, MQTT_PASSWORD);
    } else {
        connected = mqttClient.connect(clientId.c_str());
    }

    if (connected) {
        Serial.println("✓ Connected");

        // Subscribe to command topics
        mqttClient.subscribe(MQTT_TOPIC_COMMAND);
        mqttClient.subscribe("sensors/calibrate");
        mqttClient.subscribe("sensors/config");

        Serial.println("✓ Subscribed to command topics\n");

        // Publish connection message
        StaticJsonDocument<200> doc;
        doc["device_id"] = DEVICE_ID;
        doc["status"] = "online";
        doc["ip"] = WiFi.localIP().toString();
        doc["calibration"]["soil_dry"] = calibration.soilDry;
        doc["calibration"]["soil_wet"] = calibration.soilWet;
        doc["calibration"]["ph_offset"] = calibration.phOffset;
        doc["calibration"]["ec_k"] = calibration.ecKValue;

        char buffer[200];
        serializeJson(doc, buffer);
        mqttClient.publish(MQTT_TOPIC_STATUS, buffer, true);

    } else {
        Serial.print("✗ Failed, rc=");
        Serial.println(mqttClient.state());
    }
}

void mqttCallback(char* topic, byte* payload, unsigned int length) {
    Serial.print("📩 Message [");
    Serial.print(topic);
    Serial.print("]: ");

    StaticJsonDocument<512> doc;
    DeserializationError error = deserializeJson(doc, payload, length);

    if (error) {
        Serial.println("JSON parsing failed");
        return;
    }

    serializeJsonPretty(doc, Serial);
    Serial.println();

    // Handle calibration commands
    if (strcmp(topic, "sensors/calibrate") == 0) {
        handleCalibrationCommand(doc);
    }
    // Handle configuration updates
    else if (strcmp(topic, "sensors/config") == 0) {
        handleConfigUpdate(doc);
    }
    // Handle general commands
    else if (strcmp(topic, MQTT_TOPIC_COMMAND) == 0) {
        if (doc.containsKey("restart") && doc["restart"] == true) {
            Serial.println("🔄 Restarting in 3 seconds...");
            delay(3000);
            ESP.restart();
        }
    }
}

void handleCalibrationCommand(JsonDocument& doc) {
    const char* mode = doc["mode"];
    const char* sensor = doc["sensor"];

    if (strcmp(mode, "start") == 0) {
        calibrationMode = true;
        calibratingSensor = String(sensor);
        Serial.println("🔧 Calibration mode STARTED for: " + calibratingSensor);
    }
    else if (strcmp(mode, "stop") == 0) {
        calibrationMode = false;
        Serial.println("🔧 Calibration mode STOPPED");
    }
    else if (strcmp(mode, "save") == 0) {
        if (strcmp(sensor, "soil") == 0) {
            if (doc.containsKey("dry")) calibration.soilDry = doc["dry"];
            if (doc.containsKey("wet")) calibration.soilWet = doc["wet"];
        }
        else if (strcmp(sensor, "ph") == 0) {
            if (doc.containsKey("offset")) calibration.phOffset = doc["offset"];
        }
        else if (strcmp(sensor, "ec") == 0) {
            if (doc.containsKey("k_value")) calibration.ecKValue = doc["k_value"];
        }

        saveCalibration();
        Serial.println("💾 Calibration saved!");
    }
}

void handleConfigUpdate(JsonDocument& doc) {
    Serial.println("⚙️  Configuration update received");
    // Handle configuration updates here
}

void loadCalibration() {
    calibration.soilDry = preferences.getInt("soil_dry", 2800);
    calibration.soilWet = preferences.getInt("soil_wet", 1200);
    calibration.phOffset = preferences.getFloat("ph_offset", 0.0);
    calibration.ecKValue = preferences.getFloat("ec_k", 1.0);

    Serial.println("📋 Loaded calibration:");
    Serial.printf("   Soil Dry: %d, Wet: %d\n", calibration.soilDry, calibration.soilWet);
    Serial.printf("   pH Offset: %.2f\n", calibration.phOffset);
    Serial.printf("   EC K-value: %.2f\n\n", calibration.ecKValue);
}

void saveCalibration() {
    preferences.putInt("soil_dry", calibration.soilDry);
    preferences.putInt("soil_wet", calibration.soilWet);
    preferences.putFloat("ph_offset", calibration.phOffset);
    preferences.putFloat("ec_k", calibration.ecKValue);
}

void readSensors() {
    // Read temperature and humidity
    currentData.temperature = dht.readTemperature();
    currentData.humidity = dht.readHumidity();

    // Read light intensity
    currentData.light = lightMeter.readLightLevel();

    // Read soil moisture with raw value
    currentData.soilMoistureRaw = analogRead(SOIL_MOISTURE_PIN);
    currentData.soilMoisture = readSoilMoisture();

    // Read pH with raw value
    currentData.phRaw = analogRead(PH_SENSOR_PIN);
    currentData.ph = readpH();

    // Read EC with raw value
    currentData.ecRaw = analogRead(EC_SENSOR_PIN);
    currentData.ec = readEC();

    currentData.timestamp = millis();

    // Print to serial in normal mode
    if (!calibrationMode) {
        Serial.println("┌─────────────────────────────────┐");
        Serial.println("│      Sensor Readings            │");
        Serial.println("├─────────────────────────────────┤");
        Serial.printf("│ Temperature:  %6.2f °C       │\n", currentData.temperature);
        Serial.printf("│ Humidity:     %6.2f %%        │\n", currentData.humidity);
        Serial.printf("│ Light:        %6.1f lux      │\n", currentData.light);
        Serial.printf("│ Soil:         %6.2f %%        │\n", currentData.soilMoisture);
        Serial.printf("│ pH:           %6.2f           │\n", currentData.ph);
        Serial.printf("│ EC:           %6.1f μS/cm    │\n", currentData.ec);
        Serial.println("└─────────────────────────────────┘\n");
    }
}

float readSoilMoisture() {
    float filteredValue = soilMoistureFilter.addValue(currentData.soilMoistureRaw);
    float percentage = map(filteredValue, calibration.soilDry, calibration.soilWet, 0, 100);
    percentage = constrain(percentage, 0, 100);
    return percentage;
}

float readpH() {
    float voltage = currentData.phRaw * (3.3 / 4095.0);
    float ph = 7.0 + ((2.5 - voltage) / 0.18);
    ph += calibration.phOffset;
    ph = constrain(ph, 0, 14);
    return ph;
}

float readEC() {
    float voltage = currentData.ecRaw * (3.3 / 4095.0);
    float ec = voltage * calibration.ecKValue * 1000;

    if (!isnan(currentData.temperature)) {
        ec = ec / (1.0 + 0.02 * (currentData.temperature - 25.0));
    }

    return ec;
}

void publishSensorData() {
    if (!mqttClient.connected()) {
        return;
    }

    if (isnan(currentData.temperature) || isnan(currentData.humidity)) {
        Serial.println("⚠️  Invalid DHT reading, skipping publish");
        return;
    }

    StaticJsonDocument<512> doc;
    doc["device_id"] = DEVICE_ID;
    doc["timestamp"] = currentData.timestamp;
    doc["temperature"] = serialized(String(currentData.temperature, 2));
    doc["humidity"] = serialized(String(currentData.humidity, 2));
    doc["light"] = serialized(String(currentData.light, 2));
    doc["soil_moisture"] = serialized(String(currentData.soilMoisture, 2));
    doc["ph"] = serialized(String(currentData.ph, 2));
    doc["ec"] = serialized(String(currentData.ec, 2));
    doc["rssi"] = WiFi.RSSI();

    char buffer[512];
    size_t len = serializeJson(doc, buffer);

    if (mqttClient.publish(MQTT_TOPIC_SENSORS, buffer, len)) {
        Serial.println("✓ Data published to MQTT");
    } else {
        Serial.println("✗ Failed to publish data");
    }
}

void publishCalibrationData() {
    if (!mqttClient.connected()) {
        return;
    }

    StaticJsonDocument<512> doc;
    doc["device_id"] = DEVICE_ID;
    doc["calibration_mode"] = true;
    doc["calibrating_sensor"] = calibratingSensor;
    doc["timestamp"] = currentData.timestamp;

    // Send raw values for calibration
    doc["soil_moisture_raw"] = currentData.soilMoistureRaw;
    doc["soil_moisture_percent"] = currentData.soilMoisture;
    doc["ph_raw"] = currentData.phRaw;
    doc["ph_value"] = currentData.ph;
    doc["ec_raw"] = currentData.ecRaw;
    doc["ec_value"] = currentData.ec;
    doc["temperature"] = currentData.temperature;

    char buffer[512];
    serializeJson(doc, buffer);

    mqttClient.publish("sensors/calibration", buffer);

    Serial.println("🔧 Calibration data published");
    Serial.printf("   Sensor: %s\n", calibratingSensor.c_str());
    Serial.printf("   Soil Raw: %d (%.1f%%)\n", currentData.soilMoistureRaw, currentData.soilMoisture);
    Serial.printf("   pH Raw: %d (%.2f)\n", currentData.phRaw, currentData.ph);
    Serial.printf("   EC Raw: %d (%.1f)\n\n", currentData.ecRaw, currentData.ec);
}
