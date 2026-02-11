#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <Wire.h>
#include <BH1750.h>
#include "config.h"

// DHT Sensor Configuration
#define DHTPIN 4
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// Light Sensor
BH1750 lightMeter;

// Soil Moisture Sensor
#define SOIL_MOISTURE_PIN 34

// pH Sensor
#define PH_SENSOR_PIN 35

// EC Sensor
#define EC_SENSOR_PIN 32

// WiFi and MQTT
WiFiClient espClient;
PubSubClient client(espClient);

// Timing
unsigned long lastMsg = 0;
const long interval = 5000; // 5 seconds

// Moving Average Filter
const int FILTER_SIZE = 5;
float soilMoistureReadings[FILTER_SIZE];
int readingIndex = 0;

void setup() {
  Serial.begin(115200);

  // Initialize sensors
  dht.begin();
  Wire.begin();
  lightMeter.begin();

  // Initialize arrays
  for (int i = 0; i < FILTER_SIZE; i++) {
    soilMoistureReadings[i] = 0;
  }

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

  unsigned long now = millis();
  if (now - lastMsg > interval) {
    lastMsg = now;

    // Read and publish sensor data
    publishSensorData();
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

    String clientId = "ESP32-Sensor-";
    clientId += String(random(0xffff), HEX);

    if (client.connect(clientId.c_str(), MQTT_USER, MQTT_PASSWORD)) {
      Serial.println("connected");
      client.subscribe(MQTT_TOPIC_COMMAND);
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

  String message;
  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }
  Serial.println(message);

  // Handle commands here
}

void publishSensorData() {
  // Temperature and Humidity
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  // Light Intensity
  float lux = lightMeter.readLightLevel();

  // Soil Moisture (with moving average filter)
  int rawSoilMoisture = analogRead(SOIL_MOISTURE_PIN);
  soilMoistureReadings[readingIndex] = rawSoilMoisture;
  readingIndex = (readingIndex + 1) % FILTER_SIZE;

  float avgSoilMoisture = 0;
  for (int i = 0; i < FILTER_SIZE; i++) {
    avgSoilMoisture += soilMoistureReadings[i];
  }
  avgSoilMoisture /= FILTER_SIZE;

  // Convert to percentage (calibrate these values)
  float soilMoisturePercent = map(avgSoilMoisture, 850, 450, 0, 100);
  soilMoisturePercent = constrain(soilMoisturePercent, 0, 100);

  // pH Value
  int rawPH = analogRead(PH_SENSOR_PIN);
  float voltage = rawPH * (3.3 / 4095.0);
  float phValue = 3.5 * voltage; // Calibrate this formula

  // EC Value
  int rawEC = analogRead(EC_SENSOR_PIN);
  float ecVoltage = rawEC * (3.3 / 4095.0);
  float ecValue = ecVoltage * 1000; // Convert to μS/cm (calibrate)

  // Check for valid readings
  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  // Create JSON payload
  String payload = "{";
  payload += "\"device_id\":\"" + String(DEVICE_ID) + "\",";
  payload += "\"timestamp\":" + String(millis()) + ",";
  payload += "\"temperature\":" + String(temperature, 2) + ",";
  payload += "\"humidity\":" + String(humidity, 2) + ",";
  payload += "\"light\":" + String(lux, 2) + ",";
  payload += "\"soil_moisture\":" + String(soilMoisturePercent, 2) + ",";
  payload += "\"ph\":" + String(phValue, 2) + ",";
  payload += "\"ec\":" + String(ecValue, 2);
  payload += "}";

  // Publish to MQTT
  client.publish(MQTT_TOPIC_SENSORS, payload.c_str());

  // Debug output
  Serial.println("Published:");
  Serial.println(payload);
}
