"""
Unit Tests for Growth Predictor
"""

import unittest
from cloud_layer.ml_models.growth_predictor import GrowthPredictor


class TestGrowthPredictor(unittest.TestCase):

    def setUp(self):
        """Set up test fixtures"""
        self.predictor = GrowthPredictor()

    def test_optimal_conditions(self):
        """Test growth prediction with optimal conditions"""
        prediction = self.predictor.predict(
            temperature=25.0,
            humidity=65.0,
            light=500.0,
            soil_moisture=55.0,
            days=7
        )

        self.assertIsNotNone(prediction)
        self.assertIn('health_index', prediction)
        self.assertGreater(prediction['health_index'], 90)
        self.assertEqual(len(prediction['daily_predictions']), 7)

    def test_poor_conditions(self):
        """Test growth prediction with poor conditions"""
        prediction = self.predictor.predict(
            temperature=15.0,  # Too cold
            humidity=30.0,     # Too dry
            light=100.0,       # Too dark
            soil_moisture=20.0, # Too dry
            days=7
        )

        self.assertIsNotNone(prediction)
        self.assertLess(prediction['health_index'], 50)

    def test_temperature_factor(self):
        """Test temperature factor calculation"""
        # Optimal temperature
        factor = self.predictor._calculate_temperature_factor(25.0)
        self.assertGreater(factor, 0.9)

        # Too cold
        factor = self.predictor._calculate_temperature_factor(10.0)
        self.assertLess(factor, 0.5)

        # Too hot
        factor = self.predictor._calculate_temperature_factor(40.0)
        self.assertLess(factor, 0.5)

    def test_humidity_factor(self):
        """Test humidity factor calculation"""
        # Optimal humidity
        factor = self.predictor._calculate_humidity_factor(65.0)
        self.assertGreater(factor, 0.9)

        # Too dry
        factor = self.predictor._calculate_humidity_factor(20.0)
        self.assertLess(factor, 0.5)

    def test_growth_rate_positive(self):
        """Test that growth rate is always positive"""
        prediction = self.predictor.predict(
            temperature=25.0,
            humidity=65.0,
            light=500.0,
            soil_moisture=55.0,
            days=7
        )

        self.assertGreater(prediction['growth_rate'], 0)
        self.assertGreater(prediction['total_predicted_growth'], 0)

    def test_evaluate_conditions(self):
        """Test condition evaluation"""
        # Good conditions
        result = self.predictor.evaluate_conditions(
            temperature=25.0,
            humidity=65.0,
            light=500.0,
            soil_moisture=55.0
        )

        self.assertIn('health_index', result)
        self.assertIn('recommendations', result)
        self.assertIsInstance(result['recommendations'], list)

        # Poor conditions should generate recommendations
        result = self.predictor.evaluate_conditions(
            temperature=35.0,  # Too hot
            humidity=30.0,     # Too dry
            light=100.0,       # Too dark
            soil_moisture=20.0  # Too dry
        )

        self.assertGreater(len(result['recommendations']), 1)


if __name__ == '__main__':
    unittest.main()
