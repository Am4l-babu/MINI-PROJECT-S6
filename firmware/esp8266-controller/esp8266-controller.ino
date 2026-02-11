#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include "config.h"

// Relay Pins
#define PUMP_RELAY_PIN D1
#define FAN_RELAY_PIN D2
#define LIGHT_RELAY_PIN D3
#define VALVE_RELAY_PIN D4

// PWM Pin for light dimming
#define LIGHT_PWM_PIN D5

WiFiClient espClient;
PubSubClient client(espClient);

// Actuator States
bool pumpActive = false;
bool fanActive = false;
bool lightActive = false;
bool valveActive = false;
int lightIntensity = 0;

// Pump timer
unsigned long pumpStartTime = 0;
unsigned long pumpDuration = 0;

void setup() {
  Serial.begin(115200);

  // Initialize relay pins
  pinMode(PUMP_RELAY_PIN, OUTPUT);
  pinMode(FAN_RELAY_PIN, OUTPUT);
  pinMode(LIGHT_RELAY_PIN, OUTPUT);
  pinMode(VALVE_RELAY_PIN, OUTPUT);
  pinMode(LIGHT_PWM_PIN, OUTPUT);

  // Set all relays to OFF initially
  digitalWrite(PUMP_RELAY_PIN, LOW);
  digitalWrite(FAN_RELAY_PIN, LOW);
  digitalWrite(LIGHT_RELAY_PIN, LOW);
  digitalWrite(VALVE_RELAY_PIN, LOW);

  // Connect to WiFi
  setupWiFi();

  // Configure MQTT
  client.setServer(MQTT_BROKER, MQTT_PORT);
  client.setCallback(mqttCallback);
}

void loop() {
  if (!client.connected()) {
    reconnectMQTT();
  }
  client.loop();

  // Handle pump timer
  if (pumpActive && pumpDuration > 0) {
    if (millis() - pumpStartTime >= pumpDuration) {
      deactivatePump();
    }
  }

  // Publish status periodically
  static unsigned long lastStatusUpdate = 0;
  if (millis() - lastStatusUpdate >= 10000) {
    publishStatus();
    lastStatusUpdate = millis();
  }
}

void setupWiFi() {
  delay(10);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(WIFI_SSID);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}

void reconnectMQTT() {
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");

    String clientId = "ESP8266-Controller-";
    clientId += String(random(0xffff), HEX);

    if (client.connect(clientId.c_str(), MQTT_USER, MQTT_PASSWORD)) {
      Serial.println("connected");
      client.subscribe(MQTT_TOPIC_CONTROL);
      publishStatus();
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" retrying in 5 seconds");
      delay(5000);
    }
  }
}

void mqttCallback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Message arrived [");
  Serial.print(topic);
  Serial.print("] ");

  // Parse JSON payload
  StaticJsonDocument<256> doc;
  DeserializationError error = deserializeJson(doc, payload, length);

  if (error) {
    Serial.print("JSON parsing failed: ");
    Serial.println(error.c_str());
    return;
  }

  // Process commands
  if (doc.containsKey("pump")) {
    if (doc["pump"] == "on") {
      int duration = doc.containsKey("duration") ? doc["duration"] : 0;
      activatePump(duration);
    } else if (doc["pump"] == "off") {
      deactivatePump();
    }
  }

  if (doc.containsKey("fan")) {
    if (doc["fan"] == "on") {
      activateFan();
    } else if (doc["fan"] == "off") {
      deactivateFan();
    }
  }

  if (doc.containsKey("light")) {
    if (doc["light"] == "on") {
      activateLight();
    } else if (doc["light"] == "off") {
      deactivateLight();
    }
  }

  if (doc.containsKey("light_intensity")) {
    setLightIntensity(doc["light_intensity"]);
  }

  if (doc.containsKey("valve")) {
    if (doc["valve"] == "on") {
      activateValve();
    } else if (doc["valve"] == "off") {
      deactivateValve();
    }
  }

  publishStatus();
}

void activatePump(int duration) {
  digitalWrite(PUMP_RELAY_PIN, HIGH);
  pumpActive = true;
  pumpStartTime = millis();
  pumpDuration = duration;
  Serial.print("Pump activated");
  if (duration > 0) {
    Serial.print(" for ");
    Serial.print(duration);
    Serial.println(" ms");
  } else {
    Serial.println();
  }
}

void deactivatePump() {
  digitalWrite(PUMP_RELAY_PIN, LOW);
  pumpActive = false;
  pumpDuration = 0;
  Serial.println("Pump deactivated");
}

void activateFan() {
  digitalWrite(FAN_RELAY_PIN, HIGH);
  fanActive = true;
  Serial.println("Fan activated");
}

void deactivateFan() {
  digitalWrite(FAN_RELAY_PIN, LOW);
  fanActive = false;
  Serial.println("Fan deactivated");
}

void activateLight() {
  digitalWrite(LIGHT_RELAY_PIN, HIGH);
  lightActive = true;
  Serial.println("Light activated");
}

void deactivateLight() {
  digitalWrite(LIGHT_RELAY_PIN, LOW);
  lightActive = false;
  Serial.println("Light deactivated");
}

void setLightIntensity(int intensity) {
  lightIntensity = constrain(intensity, 0, 100);
  int pwmValue = map(lightIntensity, 0, 100, 0, 1023);
  analogWrite(LIGHT_PWM_PIN, pwmValue);
  Serial.print("Light intensity set to ");
  Serial.print(lightIntensity);
  Serial.println("%");
}

void activateValve() {
  digitalWrite(VALVE_RELAY_PIN, HIGH);
  valveActive = true;
  Serial.println("Valve activated");
}

void deactivateValve() {
  digitalWrite(VALVE_RELAY_PIN, LOW);
  valveActive = false;
  Serial.println("Valve deactivated");
}

void publishStatus() {
  StaticJsonDocument<256> doc;
  doc["device_id"] = DEVICE_ID;
  doc["timestamp"] = millis();
  doc["pump"] = pumpActive;
  doc["fan"] = fanActive;
  doc["light"] = lightActive;
  doc["valve"] = valveActive;
  doc["light_intensity"] = lightIntensity;

  char buffer[256];
  serializeJson(doc, buffer);

  client.publish(MQTT_TOPIC_STATUS, buffer);
  Serial.print("Status published: ");
  Serial.println(buffer);
}
