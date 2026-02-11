"""
MQTT Subscriber for receiving sensor data and actuator status
"""

import json
import paho.mqtt.client as mqtt
from loguru import logger
from typing import Callable
import yaml

class MQTTSubscriber:
    def __init__(self, data_processor, controller):
        self.data_processor = data_processor
        self.controller = controller

        # Load configuration
        with open('../config/mqtt_config.yaml', 'r') as f:
            config = yaml.safe_load(f)

        self.broker = config['broker']['host']
        self.port = config['broker']['port']
        self.username = config['broker'].get('username')
        self.password = config['broker'].get('password')
        self.topics = config['topics']

        # Create MQTT client
        self.client = mqtt.Client()
        self.client.on_connect = self.on_connect
        self.client.on_message = self.on_message
        self.client.on_disconnect = self.on_disconnect

        if self.username and self.password:
            self.client.username_pw_set(self.username, self.password)

    def on_connect(self, client, userdata, flags, rc):
        if rc == 0:
            logger.info("Connected to MQTT broker")
            # Subscribe to all sensor topics
            client.subscribe("sensors/#")
            client.subscribe("actuators/#")
        else:
            logger.error(f"Failed to connect to MQTT broker, code: {rc}")

    def on_disconnect(self, client, userdata, rc):
        if rc != 0:
            logger.warning(f"Unexpected disconnection from MQTT broker: {rc}")
        else:
            logger.info("Disconnected from MQTT broker")

    def on_message(self, client, userdata, msg):
        try:
            topic = msg.topic
            payload = json.loads(msg.payload.decode())

            logger.debug(f"Received message on {topic}: {payload}")

            # Route message to appropriate handler
            if topic.startswith("sensors/"):
                self.handle_sensor_data(topic, payload)
            elif topic.startswith("actuators/"):
                self.handle_actuator_status(topic, payload)

        except json.JSONDecodeError as e:
            logger.error(f"Failed to decode JSON: {e}")
        except Exception as e:
            logger.error(f"Error processing message: {e}")

    def handle_sensor_data(self, topic, data):
        """Process sensor data and trigger control logic"""
        # Store data
        self.data_processor.process_sensor_data(data)

        # Check thresholds and execute control logic
        self.controller.evaluate_conditions(data)

    def handle_actuator_status(self, topic, data):
        """Handle actuator status updates"""
        logger.info(f"Actuator status: {data}")
        self.data_processor.process_actuator_status(data)

    def connect(self):
        """Connect to MQTT broker"""
        try:
            self.client.connect(self.broker, self.port, 60)
            return True
        except Exception as e:
            logger.error(f"Failed to connect to MQTT broker: {e}")
            return False

    def disconnect(self):
        """Disconnect from MQTT broker"""
        self.client.disconnect()

    def start_loop(self):
        """Start the MQTT loop in background thread"""
        self.client.loop_start()

    def stop_loop(self):
        """Stop the MQTT loop"""
        self.client.loop_stop()
