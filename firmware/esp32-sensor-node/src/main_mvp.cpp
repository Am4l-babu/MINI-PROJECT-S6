/**
 * ESP32 All-in-One Smart Farming System - MVP
 *
 * Combines:
 * - 6 Sensors (Temperature, Humidity, Light, Soil Moisture, pH, EC)
 * - 4 Actuators (Water Pump, Fan, Grow Lights, Solenoid Valve)
 * - Calibration Mode
 * - MQTT Control
 * - Dashboard Integration
 *
 * Perfect for mini-project MVP!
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

// Preferences for calibration storage
Preferences preferences;

// Calibration mode
bool calibrationMode = false;
String calibratingSensor = "";

// Calibration values
struct CalibrationData {
    int soilDry = 2800;
    int soilWet = 1200;
    float phOffset = 0.0;
    float ecKValue = 1.0;
} calibration;

// Actuator states
struct ActuatorStates {
    bool pumpActive = false;
    bool fanActive = false;
    bool lightActive = false;
    bool valveActive = false;
    int lightIntensity = 0;
    unsigned long pumpStartTime = 0;
    unsigned long pumpDuration = 0;
} actuators;

// Timing
unsigned long lastSensorRead = 0;
unsigned long lastMqttPublish = 0;
unsigned long lastReconnect = 0;
unsigned long lastHeartbeat = 0;
unsigned long lastActuatorPublish = 0;

// Sensor data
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

//==============================================================================
// FUNCTION PROTOTYPES
//==============================================================================

// WiFi & MQTT
void setupWiFi();
void setupMQTT();
void reconnectWiFi();
void reconnectMQTT();
void mqttCallback(char* topic, byte* payload, unsigned int length);

// Sensors
void setupSensors();
void readSensors();
void publishSensorData();
void publishCalibrationData();
float readSoilMoisture();
float readpH();
float readEC();

// Actuators
void setupActuators();
void controlPump(bool state, unsigned long duration = 0);
void controlFan(bool state);
void controlLight(bool state, int intensity = 100);
void controlValve(bool state);
void checkPumpTimeout();
void publishActuatorStatus();

// Calibration
void handleCalibrationCommand(JsonDocument& doc);
void handleConfigUpdate(JsonDocument& doc);
void loadCalibration();
void saveCalibration();

// Commands
void handleControlCommand(JsonDocument& doc);

//==============================================================================
// SETUP
//==============================================================================

void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println("\n\n╔════════════════════════════════════════╗");
    Serial.println("║  ESP32 Smart Farming - All-in-One     ║");
    Serial.println("║  Sensors + Actuators + Calibration    ║");
    Serial.println("║  MVP Version 1.0                       ║");
    Serial.println("╚════════════════════════════════════════╝\n");

    // Initialize preferences
    preferences.begin("farming", false);
    loadCalibration();

    // Setup sensors
    setupSensors();

    // Setup actuators
    setupActuators();

    // Connect to WiFi
    setupWiFi();

    // Setup MQTT
    setupMQTT();

    Serial.println("╔════════════════════════════════════════╗");
    Serial.println("║  System Ready - MVP Mode Active       ║");
    Serial.println("╚════════════════════════════════════════╝\n");
}

//==============================================================================
// MAIN LOOP
//==============================================================================

void loop() {
    // Maintain WiFi
    if (WiFi.status() != WL_CONNECTED) {
        reconnectWiFi();
    }

    // Maintain MQTT
    if (!mqttClient.connected()) {
        unsigned long now = millis();
        if (now - lastReconnect > MQTT_RECONNECT_INTERVAL) {
            lastReconnect = now;
            reconnectMQTT();
        }
    }
    mqttClient.loop();

    unsigned long now = millis();

    // Read sensors
    if (now - lastSensorRead >= SENSOR_READ_INTERVAL) {
        lastSensorRead = now;
        readSensors();
    }

    // Publish sensor data
    if (now - lastMqttPublish >= MQTT_PUBLISH_INTERVAL) {
        lastMqttPublish = now;
        if (calibrationMode) {
            publishCalibrationData();
        } else {
            publishSensorData();
        }
    }

    // Publish actuator status
    if (now - lastActuatorPublish >= 5000) {
        lastActuatorPublish = now;
        publishActuatorStatus();
    }

    // Check pump auto-off timeout
    checkPumpTimeout();

    // Heartbeat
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

//==============================================================================
// SENSOR SETUP & FUNCTIONS
//==============================================================================

void setupSensors() {
    Serial.println("🔧 Initializing sensors...");

    Wire.begin(I2C_SDA, I2C_SCL);
    dht.begin();

    if (lightMeter.begin(BH1750::CONTINUOUS_HIGH_RES_MODE)) {
        Serial.println("✓ BH1750 Light Sensor");
    } else {
        Serial.println("✗ BH1750 failed");
    }

    pinMode(SOIL_MOISTURE_PIN, INPUT);
    pinMode(PH_SENSOR_PIN, INPUT);
    pinMode(EC_SENSOR_PIN, INPUT);

    analogReadResolution(12);
    analogSetAttenuation(ADC_11db);

    Serial.println("✓ DHT22 Temperature & Humidity");
    Serial.println("✓ Soil Moisture Sensor");
    Serial.println("✓ pH Sensor");
    Serial.println("✓ EC Sensor\n");
}

void readSensors() {
    currentData.temperature = dht.readTemperature();
    currentData.humidity = dht.readHumidity();
    currentData.light = lightMeter.readLightLevel();

    currentData.soilMoistureRaw = analogRead(SOIL_MOISTURE_PIN);
    currentData.soilMoisture = readSoilMoisture();

    currentData.phRaw = analogRead(PH_SENSOR_PIN);
    currentData.ph = readpH();

    currentData.ecRaw = analogRead(EC_SENSOR_PIN);
    currentData.ec = readEC();

    currentData.timestamp = millis();

    if (!calibrationMode) {
        Serial.println("┌─────────────────────────────────────┐");
        Serial.println("│      📊 Sensor Readings             │");
        Serial.println("├─────────────────────────────────────┤");
        Serial.printf("│ 🌡️  Temperature:  %6.2f °C       │\n", currentData.temperature);
        Serial.printf("│ 💧  Humidity:     %6.2f %%        │\n", currentData.humidity);
        Serial.printf("│ ☀️  Light:        %6.1f lux      │\n", currentData.light);
        Serial.printf("│ 🌱  Soil:         %6.2f %%        │\n", currentData.soilMoisture);
        Serial.printf("│ 🧪  pH:           %6.2f           │\n", currentData.ph);
        Serial.printf("│ ⚡  EC:           %6.1f μS/cm    │\n", currentData.ec);
        Serial.println("└─────────────────────────────────────┘");
        Serial.printf("🔌 Pump: %s | Fan: %s | Light: %s | Valve: %s\n\n",
                     actuators.pumpActive ? "ON " : "OFF",
                     actuators.fanActive ? "ON " : "OFF",
                     actuators.lightActive ? "ON " : "OFF",
                     actuators.valveActive ? "ON " : "OFF");
    }
}

float readSoilMoisture() {
    float filteredValue = soilMoistureFilter.addValue(currentData.soilMoistureRaw);
    float percentage = map(filteredValue, calibration.soilDry, calibration.soilWet, 0, 100);
    return constrain(percentage, 0, 100);
}

float readpH() {
    float voltage = currentData.phRaw * (3.3 / 4095.0);
    float ph = 7.0 + ((2.5 - voltage) / 0.18);
    ph += calibration.phOffset;
    return constrain(ph, 0, 14);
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
    if (!mqttClient.connected()) return;
    if (isnan(currentData.temperature) || isnan(currentData.humidity)) return;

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
    serializeJson(doc, buffer);

    if (mqttClient.publish(MQTT_TOPIC_SENSORS, buffer)) {
        Serial.println("✓ Sensor data published");
    }
}

void publishCalibrationData() {
    if (!mqttClient.connected()) return;

    StaticJsonDocument<512> doc;
    doc["device_id"] = DEVICE_ID;
    doc["calibration_mode"] = true;
    doc["calibrating_sensor"] = calibratingSensor;
    doc["timestamp"] = currentData.timestamp;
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
}

//==============================================================================
// ACTUATOR SETUP & CONTROL
//==============================================================================

void setupActuators() {
    Serial.println("🔌 Initializing actuators...");

    // Setup relay pins
    pinMode(PUMP_RELAY_PIN, OUTPUT);
    pinMode(FAN_RELAY_PIN, OUTPUT);
    pinMode(LIGHT_RELAY_PIN, OUTPUT);
    pinMode(VALVE_RELAY_PIN, OUTPUT);
    pinMode(LIGHT_PWM_PIN, OUTPUT);

    // Turn all off initially
    digitalWrite(PUMP_RELAY_PIN, LOW);
    digitalWrite(FAN_RELAY_PIN, LOW);
    digitalWrite(LIGHT_RELAY_PIN, LOW);
    digitalWrite(VALVE_RELAY_PIN, LOW);

    // Setup PWM for light dimming
    ledcSetup(0, 5000, 8);  // Channel 0, 5kHz, 8-bit resolution
    ledcAttachPin(LIGHT_PWM_PIN, 0);
    ledcWrite(0, 0);

    Serial.println("✓ Water Pump Relay (GPIO 25)");
    Serial.println("✓ Fan Relay (GPIO 26)");
    Serial.println("✓ Grow Light Relay (GPIO 27)");
    Serial.println("✓ Solenoid Valve (GPIO 14)");
    Serial.println("✓ LED PWM Dimming (GPIO 33)\n");
}

void controlPump(bool state, unsigned long duration) {
    actuators.pumpActive = state;
    digitalWrite(PUMP_RELAY_PIN, state ? HIGH : LOW);

    if (state && duration > 0) {
        actuators.pumpStartTime = millis();
        actuators.pumpDuration = duration;
        Serial.printf("💧 Pump ON for %lu seconds\n", duration / 1000);
    } else if (state) {
        actuators.pumpDuration = 0;
        Serial.println("💧 Pump ON (manual)");
    } else {
        Serial.println("💧 Pump OFF");
    }

    publishActuatorStatus();
}

void controlFan(bool state) {
    actuators.fanActive = state;
    digitalWrite(FAN_RELAY_PIN, state ? HIGH : LOW);
    Serial.printf("🌀 Fan %s\n", state ? "ON" : "OFF");
    publishActuatorStatus();
}

void controlLight(bool state, int intensity) {
    actuators.lightActive = state;
    actuators.lightIntensity = constrain(intensity, 0, 100);

    digitalWrite(LIGHT_RELAY_PIN, state ? HIGH : LOW);

    if (state) {
        int pwmValue = map(actuators.lightIntensity, 0, 100, 0, 255);
        ledcWrite(0, pwmValue);
        Serial.printf("💡 Light ON at %d%%\n", actuators.lightIntensity);
    } else {
        ledcWrite(0, 0);
        Serial.println("💡 Light OFF");
    }

    publishActuatorStatus();
}

void controlValve(bool state) {
    actuators.valveActive = state;
    digitalWrite(VALVE_RELAY_PIN, state ? HIGH : LOW);
    Serial.printf("🚰 Valve %s\n", state ? "OPEN" : "CLOSED");
    publishActuatorStatus();
}

void checkPumpTimeout() {
    if (actuators.pumpActive && actuators.pumpDuration > 0) {
        if (millis() - actuators.pumpStartTime >= actuators.pumpDuration) {
            controlPump(false);
            Serial.println("⏰ Pump auto-off (timeout)");
        }
    }
}

void publishActuatorStatus() {
    if (!mqttClient.connected()) return;

    StaticJsonDocument<256> doc;
    doc["device_id"] = DEVICE_ID;
    doc["pump"] = actuators.pumpActive;
    doc["fan"] = actuators.fanActive;
    doc["light"] = actuators.lightActive;
    doc["valve"] = actuators.valveActive;
    doc["light_intensity"] = actuators.lightIntensity;

    char buffer[256];
    serializeJson(doc, buffer);
    mqttClient.publish("actuators/status", buffer);
}

//==============================================================================
// WIFI & MQTT
//==============================================================================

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
        Serial.print("IP: ");
        Serial.println(WiFi.localIP());
        Serial.print("Signal: ");
        Serial.print(WiFi.RSSI());
        Serial.println(" dBm\n");
    } else {
        Serial.println("\n✗ WiFi failed!");
    }
}

void reconnectWiFi() {
    Serial.println("Reconnecting WiFi...");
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
    if (WiFi.status() != WL_CONNECTED) return;

    Serial.print("📨 Connecting to MQTT... ");

    String clientId = String(DEVICE_ID) + "-" + String(random(0xffff), HEX);

    bool connected = false;
    if (strlen(MQTT_USER) > 0) {
        connected = mqttClient.connect(clientId.c_str(), MQTT_USER, MQTT_PASSWORD);
    } else {
        connected = mqttClient.connect(clientId.c_str());
    }

    if (connected) {
        Serial.println("✓ Connected");

        mqttClient.subscribe(MQTT_TOPIC_COMMAND);
        mqttClient.subscribe("sensors/calibrate");
        mqttClient.subscribe("actuators/control");

        Serial.println("✓ Subscribed to topics\n");

        // Publish online status
        StaticJsonDocument<200> doc;
        doc["device_id"] = DEVICE_ID;
        doc["status"] = "online";
        doc["ip"] = WiFi.localIP().toString();

        char buffer[200];
        serializeJson(doc, buffer);
        mqttClient.publish(MQTT_TOPIC_STATUS, buffer, true);
    } else {
        Serial.print("✗ Failed, rc=");
        Serial.println(mqttClient.state());
    }
}

void mqttCallback(char* topic, byte* payload, unsigned int length) {
    Serial.print("📩 [");
    Serial.print(topic);
    Serial.print("]: ");

    StaticJsonDocument<512> doc;
    DeserializationError error = deserializeJson(doc, payload, length);

    if (error) {
        Serial.println("JSON error");
        return;
    }

    serializeJsonPretty(doc, Serial);
    Serial.println();

    if (strcmp(topic, "sensors/calibrate") == 0) {
        handleCalibrationCommand(doc);
    } else if (strcmp(topic, "actuators/control") == 0) {
        handleControlCommand(doc);
    } else if (strcmp(topic, MQTT_TOPIC_COMMAND) == 0) {
        if (doc.containsKey("restart") && doc["restart"] == true) {
            Serial.println("🔄 Restarting...");
            delay(1000);
            ESP.restart();
        }
    }
}

//==============================================================================
// COMMAND HANDLERS
//==============================================================================

void handleCalibrationCommand(JsonDocument& doc) {
    const char* mode = doc["mode"];
    const char* sensor = doc["sensor"];

    if (strcmp(mode, "start") == 0) {
        calibrationMode = true;
        calibratingSensor = String(sensor);
        Serial.println("🔧 Calibration START: " + calibratingSensor);
    } else if (strcmp(mode, "stop") == 0) {
        calibrationMode = false;
        Serial.println("🔧 Calibration STOP");
    } else if (strcmp(mode, "save") == 0) {
        if (strcmp(sensor, "soil") == 0) {
            if (doc.containsKey("dry")) calibration.soilDry = doc["dry"];
            if (doc.containsKey("wet")) calibration.soilWet = doc["wet"];
        } else if (strcmp(sensor, "ph") == 0) {
            if (doc.containsKey("offset")) calibration.phOffset = doc["offset"];
        } else if (strcmp(sensor, "ec") == 0) {
            if (doc.containsKey("k_value")) calibration.ecKValue = doc["k_value"];
        }
        saveCalibration();
        Serial.println("💾 Calibration saved!");
    }
}

void handleControlCommand(JsonDocument& doc) {
    Serial.println("🎮 Control command received");

    // Pump control
    if (doc.containsKey("pump")) {
        bool state = (strcmp(doc["pump"], "on") == 0);
        unsigned long duration = doc.containsKey("duration") ? doc["duration"].as<unsigned long>() : 0;
        controlPump(state, duration);
    }

    // Fan control
    if (doc.containsKey("fan")) {
        bool state = (strcmp(doc["fan"], "on") == 0);
        controlFan(state);
    }

    // Light control
    if (doc.containsKey("light")) {
        bool state = (strcmp(doc["light"], "on") == 0);
        int intensity = doc.containsKey("light_intensity") ? doc["light_intensity"].as<int>() : 100;
        controlLight(state, intensity);
    }

    // Valve control
    if (doc.containsKey("valve")) {
        bool state = (strcmp(doc["valve"], "on") == 0);
        controlValve(state);
    }

    // Emergency stop all
    if (doc.containsKey("emergency_stop") && doc["emergency_stop"] == true) {
        Serial.println("🚨 EMERGENCY STOP!");
        controlPump(false);
        controlFan(false);
        controlLight(false);
        controlValve(false);
    }
}

//==============================================================================
// CALIBRATION STORAGE
//==============================================================================

void loadCalibration() {
    calibration.soilDry = preferences.getInt("soil_dry", 2800);
    calibration.soilWet = preferences.getInt("soil_wet", 1200);
    calibration.phOffset = preferences.getFloat("ph_offset", 0.0);
    calibration.ecKValue = preferences.getFloat("ec_k", 1.0);

    Serial.println("📋 Loaded calibration:");
    Serial.printf("   Soil: Dry=%d, Wet=%d\n", calibration.soilDry, calibration.soilWet);
    Serial.printf("   pH Offset: %.2f\n", calibration.phOffset);
    Serial.printf("   EC K-value: %.2f\n\n", calibration.ecKValue);
}

void saveCalibration() {
    preferences.putInt("soil_dry", calibration.soilDry);
    preferences.putInt("soil_wet", calibration.soilWet);
    preferences.putFloat("ph_offset", calibration.phOffset);
    preferences.putFloat("ec_k", calibration.ecKValue);
}
