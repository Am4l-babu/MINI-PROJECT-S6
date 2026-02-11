"""
MQTT Publisher for sending control commands to actuators
"""

import json
import paho.mqtt.client as mqtt
from loguru import logger
import yaml

class MQTTPublisher:
    def __init__(self):
        # Load configuration
        with open('../config/mqtt_config.yaml', 'r') as f:
            config = yaml.safe_load(f)

        self.broker = config['broker']['host']
        self.port = config['broker']['port']
        self.username = config['broker'].get('username')
        self.password = config['broker'].get('password')

        # Create MQTT client
        self.client = mqtt.Client()

        if self.username and self.password:
            self.client.username_pw_set(self.username, self.password)

        self.client.connect(self.broker, self.port, 60)
        self.client.loop_start()

    def publish(self, topic, payload):
        """Publish message to MQTT topic"""
        try:
            json_payload = json.dumps(payload)
            result = self.client.publish(topic, json_payload, qos=1)

            if result.rc == mqtt.MQTT_ERR_SUCCESS:
                logger.info(f"Published to {topic}: {payload}")
                return True
            else:
                logger.error(f"Failed to publish to {topic}")
                return False

        except Exception as e:
            logger.error(f"Error publishing message: {e}")
            return False

    def activate_pump(self, duration_ms=0):
        """Activate water pump"""
        payload = {"pump": "on"}
        if duration_ms > 0:
            payload["duration"] = duration_ms
        return self.publish("actuators/control", payload)

    def deactivate_pump(self):
        """Deactivate water pump"""
        return self.publish("actuators/control", {"pump": "off"})

    def activate_fan(self):
        """Activate ventilation fan"""
        return self.publish("actuators/control", {"fan": "on"})

    def deactivate_fan(self):
        """Deactivate ventilation fan"""
        return self.publish("actuators/control", {"fan": "off"})

    def set_light(self, state, intensity=None):
        """Control grow lights"""
        payload = {"light": state}
        if intensity is not None:
            payload["light_intensity"] = intensity
        return self.publish("actuators/control", payload)

    def disconnect(self):
        """Disconnect from MQTT broker"""
        self.client.loop_stop()
        self.client.disconnect()
