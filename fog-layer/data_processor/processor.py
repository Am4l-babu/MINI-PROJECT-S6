"""
Data Processor for real-time sensor data processing
"""

import numpy as np
from datetime import datetime
from loguru import logger
from collections import deque

class DataProcessor:
    def __init__(self, db):
        self.db = db

        # Sliding window for moving averages
        self.temperature_window = deque(maxlen=10)
        self.humidity_window = deque(maxlen=10)
        self.moisture_window = deque(maxlen=10)

    def process_sensor_data(self, data):
        """Process incoming sensor data"""
        try:
            # Extract values
            temperature = data.get('temperature')
            humidity = data.get('humidity')
            soil_moisture = data.get('soil_moisture')
            light = data.get('light')
            ph = data.get('ph')
            ec = data.get('ec')

            # Add to sliding windows
            if temperature is not None:
                self.temperature_window.append(temperature)
            if humidity is not None:
                self.humidity_window.append(humidity)
            if soil_moisture is not None:
                self.moisture_window.append(soil_moisture)

            # Calculate moving averages
            processed_data = {
                'timestamp': datetime.now().isoformat(),
                'device_id': data.get('device_id'),
                'temperature': temperature,
                'humidity': humidity,
                'soil_moisture': soil_moisture,
                'light': light,
                'ph': ph,
                'ec': ec,
                'temperature_avg': self.get_average(self.temperature_window),
                'humidity_avg': self.get_average(self.humidity_window),
                'moisture_avg': self.get_average(self.moisture_window)
            }

            # Store in local database
            self.db.insert_sensor_data(processed_data)

            # Forward to cloud (optional - implement cloud forwarding)
            # self.forward_to_cloud(processed_data)

            logger.debug(f"Processed sensor data: {processed_data}")

            return processed_data

        except Exception as e:
            logger.error(f"Error processing sensor data: {e}")
            return None

    def process_actuator_status(self, data):
        """Process actuator status updates"""
        try:
            status_data = {
                'timestamp': datetime.now().isoformat(),
                'device_id': data.get('device_id'),
                'pump': data.get('pump'),
                'fan': data.get('fan'),
                'light': data.get('light'),
                'valve': data.get('valve'),
                'light_intensity': data.get('light_intensity')
            }

            # Store in local database
            self.db.insert_actuator_status(status_data)

            logger.debug(f"Processed actuator status: {status_data}")

            return status_data

        except Exception as e:
            logger.error(f"Error processing actuator status: {e}")
            return None

    @staticmethod
    def get_average(window):
        """Calculate average from sliding window"""
        if len(window) == 0:
            return None
        return round(np.mean(window), 2)

    def get_current_conditions(self):
        """Get current averaged environmental conditions"""
        return {
            'temperature': self.get_average(self.temperature_window),
            'humidity': self.get_average(self.humidity_window),
            'soil_moisture': self.get_average(self.moisture_window)
        }
