"""
Health State Classifier
Classifies plant health based on sensor readings
"""

import numpy as np
from loguru import logger
from enum import Enum


class HealthState(Enum):
    CRITICAL = 0
    WARNING = 1
    HEALTHY = 2
    OPTIMAL = 3


class HealthClassifier:
    def __init__(self):
        # Define optimal ranges
        self.ranges = {
            'temperature': {'optimal': (22, 28), 'acceptable': (18, 32)},
            'humidity': {'optimal': (55, 75), 'acceptable': (40, 85)},
            'soil_moisture': {'optimal': (45, 65), 'acceptable': (30, 80)},
            'ph': {'optimal': (6.0, 7.0), 'acceptable': (5.5, 7.5)},
            'ec': {'optimal': (800, 1500), 'acceptable': (500, 2000)}
        }

        logger.info("Health Classifier initialized")

    def classify(self, sensor_data):
        """
        Classify plant health state

        Args:
            sensor_data: Dictionary with sensor readings

        Returns:
            Dictionary with health state and details
        """
        try:
            scores = {}
            issues = []

            # Evaluate each parameter
            for param, ranges in self.ranges.items():
                value = sensor_data.get(param)

                if value is None:
                    continue

                optimal_min, optimal_max = ranges['optimal']
                acceptable_min, acceptable_max = ranges['acceptable']

                if optimal_min <= value <= optimal_max:
                    scores[param] = 3  # Optimal
                elif acceptable_min <= value <= acceptable_max:
                    scores[param] = 2  # Healthy but not optimal
                    issues.append(f"{param} outside optimal range: {value}")
                elif acceptable_min - 5 <= value <= acceptable_max + 5:
                    scores[param] = 1  # Warning
                    issues.append(f"{param} in warning zone: {value}")
                else:
                    scores[param] = 0  # Critical
                    issues.append(f"{param} critical: {value}")

            # Calculate overall health
            if len(scores) == 0:
                return None

            avg_score = np.mean(list(scores.values()))

            if avg_score >= 2.5:
                state = HealthState.OPTIMAL
            elif avg_score >= 2.0:
                state = HealthState.HEALTHY
            elif avg_score >= 1.0:
                state = HealthState.WARNING
            else:
                state = HealthState.CRITICAL

            result = {
                'state': state.name,
                'score': round(avg_score, 2),
                'health_index': round(avg_score / 3.0 * 100, 1),
                'parameter_scores': scores,
                'issues': issues,
                'recommendations': self.generate_recommendations(sensor_data, state)
            }

            logger.info(f"Health classification: {state.name} (score: {avg_score:.2f})")
            return result

        except Exception as e:
            logger.error(f"Error in health classification: {e}")
            return None

    def generate_recommendations(self, sensor_data, state):
        """Generate actionable recommendations"""
        recommendations = []

        if state == HealthState.OPTIMAL:
            return ["All parameters optimal - maintain current conditions"]

        # Check individual parameters
        temp = sensor_data.get('temperature')
        if temp:
            optimal_min, optimal_max = self.ranges['temperature']['optimal']
            if temp < optimal_min:
                recommendations.append(f"Increase temperature (+{optimal_min - temp:.1f}°C)")
            elif temp > optimal_max:
                recommendations.append(f"Decrease temperature (-{temp - optimal_max:.1f}°C)")

        humidity = sensor_data.get('humidity')
        if humidity:
            optimal_min, optimal_max = self.ranges['humidity']['optimal']
            if humidity < optimal_min:
                recommendations.append("Increase humidity")
            elif humidity > optimal_max:
                recommendations.append("Decrease humidity")

        moisture = sensor_data.get('soil_moisture')
        if moisture:
            optimal_min, optimal_max = self.ranges['soil_moisture']['optimal']
            if moisture < optimal_min:
                recommendations.append("Increase soil moisture - activate irrigation")
            elif moisture > optimal_max:
                recommendations.append("Reduce watering frequency")

        ph = sensor_data.get('ph')
        if ph:
            optimal_min, optimal_max = self.ranges['ph']['optimal']
            if ph < optimal_min:
                recommendations.append(f"Increase pH (target: {optimal_min}-{optimal_max})")
            elif ph > optimal_max:
                recommendations.append(f"Decrease pH (target: {optimal_min}-{optimal_max})")

        if not recommendations:
            recommendations.append("Monitor conditions closely")

        return recommendations


if __name__ == "__main__":
    # Test the classifier
    classifier = HealthClassifier()

    sample_data = {
        'temperature': 25.0,
        'humidity': 65.0,
        'soil_moisture': 55.0,
        'ph': 6.5,
        'ec': 1200
    }

    result = classifier.classify(sample_data)
    print(result)
