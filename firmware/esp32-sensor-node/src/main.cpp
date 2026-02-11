/**
 * ESP32 Sensor Node - Main Application
 *
 * Multi-sensor IoT node for micro-farming digital twin
 * Reads environmental data and publishes via MQTT
 *
 * Sensors:
 * - DHT22: Temperature & Humidity
 * - BH1750: Light Intensity
 * - Capacitive Soil Moisture
 * - pH Sensor (Analog)
 * - EC Sensor (Analog)
 *
 * Author: AI Micro-Farming Project
 * License: MIT
 */

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <Wire.h>
#include <BH1750.h>
#include <ArduinoJson.h>
#include "config.h"
#include "sensors.h"

// WiFi and MQTT clients
WiFiClient espClient;
PubSubClient mqttClient(espClient);

// Sensor objects
DHT dht(DHT_PIN, DHT_TYPE);
BH1750 lightMeter;
SensorFilter soilMoistureFilter(FILTER_SIZE);

// Timing variables
unsigned long lastSensorRead = 0;
unsigned long lastMqttPublish = 0;
unsigned long lastReconnect = 0;

// Sensor data structure
struct SensorData {
    float temperature;
    float humidity;
    float light;
    float soilMoisture;
    float ph;
    float ec;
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
void mqttCallback(char* topic, byte* payload, unsigned int length);
float readSoilMoisture();
float readpH();
float readEC();

void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println("\n\n===================================");
    Serial.println("ESP32 Sensor Node Starting...");
    Serial.println("===================================");

    // Initialize I2C
    Wire.begin(I2C_SDA, I2C_SCL);

    // Initialize sensors
    Serial.println("Initializing sensors...");
    dht.begin();

    if (lightMeter.begin(BH1750::CONTINUOUS_HIGH_RES_MODE)) {
        Serial.println("✓ BH1750 initialized");
    } else {
        Serial.println("✗ BH1750 initialization failed");
    }

    // Configure analog pins
    pinMode(SOIL_MOISTURE_PIN, INPUT);
    pinMode(PH_SENSOR_PIN, INPUT);
    pinMode(EC_SENSOR_PIN, INPUT);

    // Configure analog resolution (ESP32 default is 12-bit)
    analogReadResolution(12);
    analogSetAttenuation(ADC_11db); // For 0-3.3V range

    // Connect to WiFi
    setupWiFi();

    // Setup MQTT
    setupMQTT();

    Serial.println("Setup complete!");
    Serial.println("===================================\n");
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

    // Read sensors at specified interval
    unsigned long now = millis();
    if (now - lastSensorRead >= SENSOR_READ_INTERVAL) {
        lastSensorRead = now;
        readSensors();
    }

    // Publish data at specified interval
    if (now - lastMqttPublish >= MQTT_PUBLISH_INTERVAL) {
        lastMqttPublish = now;
        publishSensorData();
    }

    // Small delay to prevent WDT reset
    delay(10);
}

void setupWiFi() {
    Serial.println("\nConnecting to WiFi...");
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
        Serial.println("\n✓ WiFi connected");
        Serial.print("IP address: ");
        Serial.println(WiFi.localIP());
        Serial.print("Signal strength (RSSI): ");
        Serial.print(WiFi.RSSI());
        Serial.println(" dBm");
    } else {
        Serial.println("\n✗ WiFi connection failed!");
        Serial.println("Please check credentials and restart");
    }
}

void reconnectWiFi() {
    Serial.println("WiFi connection lost. Reconnecting...");
    WiFi.disconnect();
    delay(1000);
    setupWiFi();
}

void setupMQTT() {
    mqttClient.setServer(MQTT_BROKER, MQTT_PORT);
    mqttClient.setCallback(mqttCallback);
    mqttClient.setBufferSize(512); // Increase buffer for larger JSON payloads
    reconnectMQTT();
}

void reconnectMQTT() {
    if (WiFi.status() != WL_CONNECTED) {
        return;
    }

    Serial.print("Connecting to MQTT broker... ");

    String clientId = String(DEVICE_ID) + "-" + String(random(0xffff), HEX);

    bool connected = false;
    if (strlen(MQTT_USER) > 0 && strlen(MQTT_PASSWORD) > 0) {
        connected = mqttClient.connect(clientId.c_str(), MQTT_USER, MQTT_PASSWORD);
    } else {
        connected = mqttClient.connect(clientId.c_str());
    }

    if (connected) {
        Serial.println("✓ Connected");

        // Subscribe to command topic
        mqttClient.subscribe(MQTT_TOPIC_COMMAND);
        Serial.print("Subscribed to: ");
        Serial.println(MQTT_TOPIC_COMMAND);

        // Publish connection message
        StaticJsonDocument<128> doc;
        doc["device_id"] = DEVICE_ID;
        doc["status"] = "online";
        doc["ip"] = WiFi.localIP().toString();

        char buffer[128];
        serializeJson(doc, buffer);
        mqttClient.publish(MQTT_TOPIC_STATUS, buffer, true);

    } else {
        Serial.print("✗ Failed, rc=");
        Serial.println(mqttClient.state());
    }
}

void mqttCallback(char* topic, byte* payload, unsigned int length) {
    Serial.print("Message received [");
    Serial.print(topic);
    Serial.print("]: ");

    // Parse JSON command
    StaticJsonDocument<256> doc;
    DeserializationError error = deserializeJson(doc, payload, length);

    if (error) {
        Serial.println("JSON parsing failed");
        return;
    }

    // Print received command
    serializeJsonPretty(doc, Serial);
    Serial.println();

    // Handle configuration commands
    if (doc.containsKey("interval")) {
        // Update sensor read interval (future feature)
        Serial.println("Interval update requested");
    }

    if (doc.containsKey("calibrate")) {
        // Trigger calibration mode (future feature)
        Serial.println("Calibration requested");
    }
}

void readSensors() {
    // Read temperature and humidity from DHT22
    currentData.temperature = dht.readTemperature();
    currentData.humidity = dht.readHumidity();

    // Read light intensity
    currentData.light = lightMeter.readLightLevel();

    // Read soil moisture with filtering
    currentData.soilMoisture = readSoilMoisture();

    // Read pH
    currentData.ph = readpH();

    // Read EC
    currentData.ec = readEC();

    // Timestamp
    currentData.timestamp = millis();

    // Debug output
    Serial.println("\n--- Sensor Readings ---");
    Serial.printf("Temperature: %.2f °C\n", currentData.temperature);
    Serial.printf("Humidity: %.2f %%\n", currentData.humidity);
    Serial.printf("Light: %.2f lux\n", currentData.light);
    Serial.printf("Soil Moisture: %.2f %%\n", currentData.soilMoisture);
    Serial.printf("pH: %.2f\n", currentData.ph);
    Serial.printf("EC: %.2f μS/cm\n", currentData.ec);
    Serial.println("----------------------\n");
}

float readSoilMoisture() {
    int rawValue = analogRead(SOIL_MOISTURE_PIN);

    // Apply moving average filter
    float filteredValue = soilMoistureFilter.addValue(rawValue);

    // Convert to percentage (calibrate DRY_VALUE and WET_VALUE)
    float percentage = map(filteredValue, DRY_VALUE, WET_VALUE, 0, 100);
    percentage = constrain(percentage, 0, 100);

    return percentage;
}

float readpH() {
    int rawValue = analogRead(PH_SENSOR_PIN);
    float voltage = rawValue * (3.3 / 4095.0);

    // Convert voltage to pH (calibrate this formula based on your sensor)
    // Standard formula: pH = 7 + ((2.5 - voltage) / 0.18)
    float ph = 7.0 + ((2.5 - voltage) / 0.18);
    ph += PH_OFFSET; // Apply calibration offset

    // Constrain to valid pH range
    ph = constrain(ph, 0, 14);

    return ph;
}

float readEC() {
    int rawValue = analogRead(EC_SENSOR_PIN);
    float voltage = rawValue * (3.3 / 4095.0);

    // Convert voltage to EC (μS/cm)
    // This formula depends on your specific EC sensor
    // Needs calibration with standard solutions
    float ec = voltage * EC_K_VALUE * 1000;

    // Temperature compensation (if temperature is valid)
    if (!isnan(currentData.temperature)) {
        // Standard temperature compensation: EC25 = EC / (1 + 0.02 * (T - 25))
        ec = ec / (1.0 + 0.02 * (currentData.temperature - 25.0));
    }

    return ec;
}

void publishSensorData() {
    if (!mqttClient.connected()) {
        Serial.println("MQTT not connected, skipping publish");
        return;
    }

    // Check for invalid DHT readings
    if (isnan(currentData.temperature) || isnan(currentData.humidity)) {
        Serial.println("Invalid DHT reading, skipping publish");
        return;
    }

    // Create JSON document
    StaticJsonDocument<384> doc;
    doc["device_id"] = DEVICE_ID;
    doc["timestamp"] = currentData.timestamp;
    doc["temperature"] = serialized(String(currentData.temperature, 2));
    doc["humidity"] = serialized(String(currentData.humidity, 2));
    doc["light"] = serialized(String(currentData.light, 2));
    doc["soil_moisture"] = serialized(String(currentData.soilMoisture, 2));
    doc["ph"] = serialized(String(currentData.ph, 2));
    doc["ec"] = serialized(String(currentData.ec, 2));

    // Add WiFi signal strength
    doc["rssi"] = WiFi.RSSI();

    // Serialize to string
    char buffer[384];
    size_t len = serializeJson(doc, buffer);

    // Publish to MQTT
    if (mqttClient.publish(MQTT_TOPIC_SENSORS, buffer, len)) {
        Serial.println("✓ Data published to MQTT");
    } else {
        Serial.println("✗ Failed to publish data");
    }

    // Also print to serial for debugging
    Serial.println("Published JSON:");
    serializeJsonPretty(doc, Serial);
    Serial.println("\n");
}
