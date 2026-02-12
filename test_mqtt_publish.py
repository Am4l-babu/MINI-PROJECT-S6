"""
Test MQTT Publisher - Send dummy sensor data to test the pipeline
"""
import paho.mqtt.client as mqtt
import json
import time

# MQTT Configuration
MQTT_BROKER = "192.168.1.5"
MQTT_PORT = 1883
MQTT_TOPIC = "sensors/data"

def on_connect(client, userdata, flags, rc):
    if rc == 0:
        print(" Connected to MQTT Broker!")
    else:
        print(f"✗ Failed to connect, return code {rc}")

# Create test sensor data (matching dashboard expectations)
sensor_data = {
    "device_id": "ESP32-TEST",
    "temperature": 25.5,
    "humidity": 60.0,
    "soil_moisture": 45.0,
    "light": 500,
    "ph": 6.5,
    "ec": 1.2,
    "rssi": -65
}

# Create MQTT client
client = mqtt.Client()
client.on_connect = on_connect

print("Connecting to MQTT Broker at", MQTT_BROKER)
try:
    client.connect(MQTT_BROKER, MQTT_PORT, 60)
    client.loop_start()
    time.sleep(1)  # Wait for connection
    
    # Publish test data
    message = json.dumps(sensor_data)
    result = client.publish(MQTT_TOPIC, message)
    
    if result.rc == mqtt.MQTT_ERR_SUCCESS:
        print(f"✓ Published test data to {MQTT_TOPIC}")
        print(f"  Data: {sensor_data}")
    else:
        print(f"✗ Failed to publish, error code: {result.rc}")
    
    time.sleep(1)
    client.loop_stop()
    client.disconnect()
    print("✓ Disconnected")
    
except Exception as e:
    print(f"✗ Error: {e}")
