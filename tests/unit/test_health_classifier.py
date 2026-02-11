"""
Unit Tests for Health Classifier
"""

import unittest
from models.state_model.health_classifier import HealthClassifier, HealthState


class TestHealthClassifier(unittest.TestCase):

    def setUp(self):
        """Set up test fixtures"""
        self.classifier = HealthClassifier()

    def test_optimal_conditions(self):
        """Test classification with optimal conditions"""
        sensor_data = {
            'temperature': 25.0,
            'humidity': 65.0,
            'soil_moisture': 55.0,
            'ph': 6.5,
            'ec': 1200
        }

        result = self.classifier.classify(sensor_data)

        self.assertIsNotNone(result)
        self.assertEqual(result['state'], HealthState.OPTIMAL.name)
        self.assertGreater(result['health_index'], 90)

    def test_warning_conditions(self):
        """Test classification with warning conditions"""
        sensor_data = {
            'temperature': 32.0,  # High but acceptable
            'humidity': 45.0,     # Low but acceptable
            'soil_moisture': 35.0, # Low
            'ph': 7.3,
            'ec': 1800
        }

        result = self.classifier.classify(sensor_data)

        self.assertIsNotNone(result)
        self.assertIn(result['state'], [HealthState.WARNING.name, HealthState.HEALTHY.name])

    def test_critical_conditions(self):
        """Test classification with critical conditions"""
        sensor_data = {
            'temperature': 40.0,  # Too hot
            'humidity': 20.0,     # Too dry
            'soil_moisture': 15.0, # Critical
            'ph': 8.5,
            'ec': 3000
        }

        result = self.classifier.classify(sensor_data)

        self.assertIsNotNone(result)
        self.assertEqual(result['state'], HealthState.CRITICAL.name)
        self.assertLess(result['health_index'], 50)

    def test_missing_data(self):
        """Test classification with missing sensor data"""
        sensor_data = {
            'temperature': 25.0,
            'humidity': 65.0
            # Missing other fields
        }

        result = self.classifier.classify(sensor_data)

        self.assertIsNotNone(result)
        self.assertIn('state', result)

    def test_recommendations_generated(self):
        """Test that recommendations are generated"""
        sensor_data = {
            'temperature': 18.0,  # Too cold
            'humidity': 85.0,     # Too humid
            'soil_moisture': 30.0, # Too dry
            'ph': 5.0,            # Too acidic
            'ec': 400
        }

        result = self.classifier.classify(sensor_data)

        self.assertIsNotNone(result)
        self.assertIn('recommendations', result)
        self.assertGreater(len(result['recommendations']), 0)

    def test_parameter_scores(self):
        """Test that parameter scores are included"""
        sensor_data = {
            'temperature': 25.0,
            'humidity': 65.0,
            'soil_moisture': 55.0,
            'ph': 6.5,
            'ec': 1200
        }

        result = self.classifier.classify(sensor_data)

        self.assertIn('parameter_scores', result)
        self.assertIsInstance(result['parameter_scores'], dict)


if __name__ == '__main__':
    unittest.main()
