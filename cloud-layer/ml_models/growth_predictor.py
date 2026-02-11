"""
Growth Prediction Model
Simple empirical model for plant growth prediction
"""

import numpy as np
from loguru import logger

class GrowthPredictor:
    def __init__(self):
        # Growth model parameters (adjust based on plant type)
        self.k_growth = 0.05  # Base growth rate
        self.optimal_temp = 25.0  # Optimal temperature (°C)
        self.optimal_humidity = 65.0  # Optimal humidity (%)
        self.optimal_moisture = 55.0  # Optimal soil moisture (%)
        self.optimal_light = 500.0  # Optimal light intensity (lux)

        logger.info("Growth Predictor initialized")

    def predict(self, temperature, humidity, light, soil_moisture, days=7):
        """
        Predict plant growth over specified number of days

        Args:
            temperature: Current temperature (°C)
            humidity: Current humidity (%)
            light: Current light intensity (lux)
            soil_moisture: Current soil moisture (%)
            days: Number of days to predict

        Returns:
            Dictionary with growth predictions
        """
        try:
            # Calculate growth factors (0-1 scale)
            temp_factor = self._calculate_temperature_factor(temperature)
            humidity_factor = self._calculate_humidity_factor(humidity)
            moisture_factor = self._calculate_moisture_factor(soil_moisture)
            light_factor = self._calculate_light_factor(light)

            # Combined growth rate
            growth_rate = self.k_growth * temp_factor * humidity_factor * moisture_factor * light_factor

            # Predict growth over days
            daily_growth = []
            cumulative_growth = 0

            for day in range(1, days + 1):
                # Simple exponential growth model
                daily_increment = growth_rate * (1 + 0.01 * cumulative_growth)
                cumulative_growth += daily_increment

                daily_growth.append({
                    'day': day,
                    'growth_increment': round(daily_increment * 100, 2),  # cm
                    'cumulative_growth': round(cumulative_growth * 100, 2)  # cm
                })

            # Calculate health index (0-100)
            health_index = (temp_factor + humidity_factor + moisture_factor + light_factor) / 4 * 100

            prediction = {
                'current_conditions': {
                    'temperature': temperature,
                    'humidity': humidity,
                    'soil_moisture': soil_moisture,
                    'light': light
                },
                'growth_factors': {
                    'temperature_factor': round(temp_factor, 3),
                    'humidity_factor': round(humidity_factor, 3),
                    'moisture_factor': round(moisture_factor, 3),
                    'light_factor': round(light_factor, 3)
                },
                'growth_rate': round(growth_rate, 4),
                'health_index': round(health_index, 1),
                'daily_predictions': daily_growth,
                'total_predicted_growth': round(cumulative_growth * 100, 2)  # cm
            }

            logger.info(f"Growth prediction completed: {days} days, health index: {health_index:.1f}")
            return prediction

        except Exception as e:
            logger.error(f"Error in growth prediction: {e}")
            return None

    def _calculate_temperature_factor(self, temp):
        """Calculate temperature growth factor using normal distribution"""
        # Optimal range: 20-30°C
        if 20 <= temp <= 30:
            factor = np.exp(-0.5 * ((temp - self.optimal_temp) / 5) ** 2)
        else:
            factor = np.exp(-0.5 * ((temp - self.optimal_temp) / 10) ** 2)
        return max(0, min(1, factor))

    def _calculate_humidity_factor(self, humidity):
        """Calculate humidity growth factor"""
        # Optimal range: 50-80%
        if 50 <= humidity <= 80:
            factor = np.exp(-0.5 * ((humidity - self.optimal_humidity) / 15) ** 2)
        else:
            factor = np.exp(-0.5 * ((humidity - self.optimal_humidity) / 20) ** 2)
        return max(0, min(1, factor))

    def _calculate_moisture_factor(self, moisture):
        """Calculate soil moisture growth factor"""
        # Optimal range: 40-70%
        if 40 <= moisture <= 70:
            factor = np.exp(-0.5 * ((moisture - self.optimal_moisture) / 10) ** 2)
        else:
            factor = np.exp(-0.5 * ((moisture - self.optimal_moisture) / 15) ** 2)
        return max(0, min(1, factor))

    def _calculate_light_factor(self, light):
        """Calculate light intensity growth factor"""
        # Optimal range: 300-700 lux for indoor farming
        if light < 100:
            factor = 0.1
        elif 300 <= light <= 700:
            factor = 1.0
        elif light > 1000:
            factor = 0.8  # Too much light
        else:
            factor = light / self.optimal_light
        return max(0, min(1, factor))

    def evaluate_conditions(self, temperature, humidity, light, soil_moisture):
        """
        Evaluate current growing conditions and provide recommendations

        Returns:
            Dictionary with evaluation and recommendations
        """
        temp_factor = self._calculate_temperature_factor(temperature)
        humidity_factor = self._calculate_humidity_factor(humidity)
        moisture_factor = self._calculate_moisture_factor(soil_moisture)
        light_factor = self._calculate_light_factor(light)

        recommendations = []

        # Temperature recommendations
        if temp_factor < 0.7:
            if temperature < self.optimal_temp:
                recommendations.append("Increase temperature - current is below optimal range")
            else:
                recommendations.append("Decrease temperature - current is above optimal range")

        # Humidity recommendations
        if humidity_factor < 0.7:
            if humidity < self.optimal_humidity:
                recommendations.append("Increase humidity levels")
            else:
                recommendations.append("Decrease humidity levels")

        # Moisture recommendations
        if moisture_factor < 0.7:
            if soil_moisture < self.optimal_moisture:
                recommendations.append("Increase soil moisture - activate irrigation")
            else:
                recommendations.append("Reduce watering - soil is too wet")

        # Light recommendations
        if light_factor < 0.7:
            if light < self.optimal_light:
                recommendations.append("Increase light intensity or duration")
            else:
                recommendations.append("Reduce light intensity")

        if not recommendations:
            recommendations.append("Conditions are optimal - maintain current settings")

        return {
            'health_index': round((temp_factor + humidity_factor + moisture_factor + light_factor) / 4 * 100, 1),
            'recommendations': recommendations
        }
