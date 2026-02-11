/**
 * ESP8266 Actuator Controller - Main Application
 *
 * Controls actuators for micro-farming digital twin
 * Receives commands via MQTT and controls relays
 *
 * Actuators:
 * - Water Pump (Relay 1)
 * - Ventilation Fan (Relay 2)
 * - Grow Lights (Relay 3)
 * - Solenoid Valve (Relay 4)
 * - Light PWM Dimming
 *
 * Author: AI Micro-Farming Project
 * License: MIT
 */

#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include "config.h"
#include "actuators.h"

// WiFi and MQTT clients
WiFiClient espClient;
PubSubClient mqttClient(espClient);

// Actuator controller
ActuatorController actuators;

// Timing variables
unsigned long lastStatusPublish = 0;
unsigned long lastReconnect = 0;
unsigned long pumpStartTime = 0;
unsigned long pumpDuration = 0;
bool pumpTimerActive = false;

// Function prototypes
void setupWiFi();
void setupMQTT();
void reconnectWiFi();
void reconnectMQTT();
void mqttCallback(char* topic, byte* payload, unsigned int length);
void publishStatus();
void handleCommand(JsonDocument& doc);
void checkPumpTimer();

void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println("\n\n===================================");
    Serial.println("ESP8266 Actuator Controller Starting...");
    Serial.println("===================================");

    // Initialize actuators
    Serial.println("Initializing actuators...");
    actuators.begin();

    // Test all relays on startup
    Serial.println("Testing relays...");
    actuators.testAll();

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

    // Check pump timer
    checkPumpTimer();

    // Publish status periodically
    unsigned long now = millis();
    if (now - lastStatusPublish >= STATUS_PUBLISH_INTERVAL) {
        lastStatusPublish = now;
        publishStatus();
    }

    // Small delay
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
    mqttClient.setBufferSize(512);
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

        // Subscribe to control topic
        mqttClient.subscribe(MQTT_TOPIC_CONTROL);
        Serial.print("Subscribed to: ");
        Serial.println(MQTT_TOPIC_CONTROL);

        // Publish online status
        StaticJsonDocument<128> doc;
        doc["device_id"] = DEVICE_ID;
        doc["status"] = "online";
        doc["ip"] = WiFi.localIP().toString();

        char buffer[128];
        serializeJson(doc, buffer);
        mqttClient.publish(MQTT_TOPIC_STATUS, buffer, true);

        // Publish current actuator states
        publishStatus();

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
    StaticJsonDocument<384> doc;
    DeserializationError error = deserializeJson(doc, payload, length);

    if (error) {
        Serial.println("JSON parsing failed");
        return;
    }

    // Print received command
    serializeJsonPretty(doc, Serial);
    Serial.println();

    // Handle the command
    handleCommand(doc);

    // Publish updated status
    publishStatus();
}

void handleCommand(JsonDocument& doc) {
    // Pump control
    if (doc.containsKey("pump")) {
        String pumpCmd = doc["pump"].as<String>();

        if (pumpCmd == "on") {
            int duration = doc.containsKey("duration") ? doc["duration"].as<int>() : 0;

            actuators.setPump(true);
            Serial.println("✓ Pump activated");

            if (duration > 0) {
                pumpTimerActive = true;
                pumpStartTime = millis();
                pumpDuration = duration;
                Serial.printf("  Duration: %d ms\n", duration);
            }
        } else if (pumpCmd == "off") {
            actuators.setPump(false);
            pumpTimerActive = false;
            Serial.println("✓ Pump deactivated");
        }
    }

    // Fan control
    if (doc.containsKey("fan")) {
        String fanCmd = doc["fan"].as<String>();
        bool state = (fanCmd == "on");
        actuators.setFan(state);
        Serial.printf("✓ Fan %s\n", state ? "activated" : "deactivated");
    }

    // Light control
    if (doc.containsKey("light")) {
        String lightCmd = doc["light"].as<String>();
        bool state = (lightCmd == "on");
        actuators.setLight(state);
        Serial.printf("✓ Light %s\n", state ? "activated" : "deactivated");
    }

    // Light intensity (PWM)
    if (doc.containsKey("light_intensity")) {
        int intensity = doc["light_intensity"].as<int>();
        actuators.setLightIntensity(intensity);
        Serial.printf("✓ Light intensity set to %d%%\n", intensity);
    }

    // Valve control
    if (doc.containsKey("valve")) {
        String valveCmd = doc["valve"].as<String>();
        bool state = (valveCmd == "on");
        actuators.setValve(state);
        Serial.printf("✓ Valve %s\n", state ? "activated" : "deactivated");
    }
}

void checkPumpTimer() {
    if (pumpTimerActive) {
        unsigned long elapsed = millis() - pumpStartTime;

        if (elapsed >= pumpDuration) {
            actuators.setPump(false);
            pumpTimerActive = false;
            Serial.println("✓ Pump timer expired, deactivating");
            publishStatus();
        }
    }
}

void publishStatus() {
    if (!mqttClient.connected()) {
        return;
    }

    // Get current states
    ActuatorState state = actuators.getState();

    // Create JSON document
    StaticJsonDocument<256> doc;
    doc["device_id"] = DEVICE_ID;
    doc["timestamp"] = millis();
    doc["pump"] = state.pump;
    doc["fan"] = state.fan;
    doc["light"] = state.light;
    doc["valve"] = state.valve;
    doc["light_intensity"] = state.lightIntensity;
    doc["rssi"] = WiFi.RSSI();

    // Serialize to string
    char buffer[256];
    size_t len = serializeJson(doc, buffer);

    // Publish
    if (mqttClient.publish(MQTT_TOPIC_STATUS, buffer, len)) {
        Serial.println("✓ Status published");
    } else {
        Serial.println("✗ Failed to publish status");
    }

    // Also print for debugging
    Serial.println("Current Status:");
    serializeJsonPretty(doc, Serial);
    Serial.println();
}
