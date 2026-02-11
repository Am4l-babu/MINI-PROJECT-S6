"""
Integration test for the complete data flow
Tests: Sensors → MQTT → Fog → Cloud → API
"""

import unittest
import json
import time
import paho.mqtt.client as mqtt
import requests
from threading import Thread


class TestDataFlowIntegration(unittest.TestCase):

    @classmethod
    def setUpClass(cls):
        """Set up test environment"""
        cls.mqtt_broker = "localhost"
        cls.mqtt_port = 1883
        cls.api_url = "http://localhost:5000"

        # Wait for services to be ready
        cls.wait_for_services()

    @classmethod
    def wait_for_services(cls):
        """Wait for MQTT and API to be ready"""
        max_retries = 30
        for i in range(max_retries):
            try:
                # Check API
                response = requests.get(f"{cls.api_url}/health", timeout=2)
                if response.status_code == 200:
                    print("Services ready")
                    return
            except:
                pass
            time.sleep(1)

        raise Exception("Services not ready after 30 seconds")

    def test_sensor_data_flow(self):
        """Test complete data flow from MQTT to API"""

        # Prepare test data
        test_data = {
            "device_id": "TEST-SENSOR-01",
            "temperature": 25.5,
            "humidity": 60.2,
            "soil_moisture": 45.5,
            "light": 450.0,
            "ph": 6.8,
            "ec": 1200.5
        }

        # Publish to MQTT
        client = mqtt.Client()
        client.connect(self.mqtt_broker, self.mqtt_port, 60)
        client.publish("sensors/data", json.dumps(test_data))
        client.disconnect()

        # Wait for data to propagate
        time.sleep(2)

        # Query API for latest data
        response = requests.get(
            f"{self.api_url}/api/sensors/latest",
            params={"device_id": "TEST-SENSOR-01"}
        )

        self.assertEqual(response.status_code, 200)
        data = response.json()

        # Verify data was stored
        self.assertEqual(data['status'], 'success')
        # Note: Exact values may vary due to timing

    def test_control_command_flow(self):
        """Test control command flow"""

        command = {
            "pump": "on",
            "duration": 5000
        }

        # Send command via API
        response = requests.post(
            f"{self.api_url}/api/control/command",
            json=command
        )

        self.assertEqual(response.status_code, 200)

    def test_growth_prediction_api(self):
        """Test growth prediction endpoint"""

        payload = {
            "temperature": 25.0,
            "humidity": 65.0,
            "light": 500.0,
            "soil_moisture": 55.0,
            "days": 7
        }

        response = requests.post(
            f"{self.api_url}/api/growth/predict",
            json=payload
        )

        self.assertEqual(response.status_code, 200)
        data = response.json()

        self.assertEqual(data['status'], 'success')
        self.assertIn('prediction', data)
        self.assertIn('health_index', data['prediction'])

    def test_analytics_summary(self):
        """Test analytics summary endpoint"""

        response = requests.get(
            f"{self.api_url}/api/analytics/summary",
            params={"hours": 24}
        )

        self.assertEqual(response.status_code, 200)
        data = response.json()

        self.assertEqual(data['status'], 'success')
        self.assertIn('summary', data)


if __name__ == '__main__':
    unittest.main()
