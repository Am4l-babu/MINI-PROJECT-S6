"""
Local Controller for threshold-based automation
"""

from loguru import logger
from mqtt_client.publisher import MQTTPublisher
import yaml
from datetime import datetime, timedelta

class LocalController:
    def __init__(self):
        self.publisher = MQTTPublisher()

        # Load sensor thresholds
        with open('../config/sensor_config.yaml', 'r') as f:
            config = yaml.safe_load(f)

        self.thresholds = config.get('thresholds', {})

        # Control state tracking
        self.last_pump_activation = None
        self.pump_cooldown = timedelta(minutes=30)  # Minimum time between pump activations

        logger.info(f"Controller initialized with thresholds: {self.thresholds}")

    def evaluate_conditions(self, sensor_data):
        """Evaluate sensor data against thresholds and take action"""
        try:
            # Soil moisture control
            soil_moisture = sensor_data.get('soil_moisture')
            if soil_moisture is not None:
                self.control_irrigation(soil_moisture)

            # Temperature control
            temperature = sensor_data.get('temperature')
            if temperature is not None:
                self.control_ventilation(temperature)

            # Light control (future implementation)
            # self.control_lighting(sensor_data)

        except Exception as e:
            logger.error(f"Error evaluating conditions: {e}")

    def control_irrigation(self, soil_moisture):
        """Control irrigation based on soil moisture"""
        min_moisture = self.thresholds.get('soil_moisture', {}).get('min', 40)
        max_moisture = self.thresholds.get('soil_moisture', {}).get('max', 70)

        # Check cooldown
        if self.last_pump_activation:
            time_since_last = datetime.now() - self.last_pump_activation
            if time_since_last < self.pump_cooldown:
                logger.debug("Pump in cooldown period")
                return

        # Activate pump if soil is too dry
        if soil_moisture < min_moisture:
            logger.info(f"Soil moisture ({soil_moisture}%) below threshold ({min_moisture}%), activating pump")
            self.publisher.activate_pump(duration_ms=30000)  # 30 seconds
            self.last_pump_activation = datetime.now()

        # Log if soil is too wet (drainage issue)
        elif soil_moisture > max_moisture:
            logger.warning(f"Soil moisture ({soil_moisture}%) above maximum ({max_moisture}%), check drainage")

    def control_ventilation(self, temperature):
        """Control ventilation fan based on temperature"""
        max_temp = self.thresholds.get('temperature', {}).get('max', 30)
        min_temp = self.thresholds.get('temperature', {}).get('min', 18)

        if temperature > max_temp:
            logger.info(f"Temperature ({temperature}°C) above threshold ({max_temp}°C), activating fan")
            self.publisher.activate_fan()
        elif temperature < min_temp:
            logger.info(f"Temperature ({temperature}°C) below threshold ({min_temp}°C), deactivating fan")
            self.publisher.deactivate_fan()

    def control_lighting(self, sensor_data):
        """Control grow lights based on schedule and light levels"""
        # Implement light scheduling logic
        # Example: Turn on lights during specific hours
        current_hour = datetime.now().hour

        if 6 <= current_hour < 22:  # Lights on from 6 AM to 10 PM
            self.publisher.set_light("on", intensity=80)
        else:
            self.publisher.set_light("off")

    def manual_control(self, device, action, **kwargs):
        """Manual override for actuator control"""
        logger.info(f"Manual control: {device} - {action}")

        if device == "pump":
            if action == "on":
                duration = kwargs.get('duration', 0)
                self.publisher.activate_pump(duration)
            else:
                self.publisher.deactivate_pump()

        elif device == "fan":
            if action == "on":
                self.publisher.activate_fan()
            else:
                self.publisher.deactivate_fan()

        elif device == "light":
            intensity = kwargs.get('intensity')
            self.publisher.set_light(action, intensity)
