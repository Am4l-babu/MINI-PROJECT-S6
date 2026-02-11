"""
Growth Simulation Script
Animates plant growth over time based on predictive model
"""

import numpy as np
from loguru import logger
import requests
import time

# Try importing USD
try:
    from pxr import Usd, UsdGeom, Gf
    USD_AVAILABLE = True
except ImportError:
    logger.warning("USD Python API not available")
    USD_AVAILABLE = False


class GrowthSimulation:
    def __init__(self, stage_path="growth_simulation.usda", cloud_api_url="http://localhost:5000"):
        self.stage_path = stage_path
        self.cloud_api_url = cloud_api_url
        self.stage = None

        if USD_AVAILABLE:
            self.initialize_stage()

    def initialize_stage(self):
        """Initialize USD stage for growth simulation"""
        try:
            self.stage = Usd.Stage.CreateNew(self.stage_path)
            UsdGeom.SetStageUpAxis(self.stage, UsdGeom.Tokens.y)

            # Create plant model
            plant_path = "/World/Plant"
            plant = UsdGeom.Sphere.Define(self.stage, plant_path)
            plant.CreateRadiusAttr(5.0)
            plant.AddTranslateOp().Set(Gf.Vec3d(0, 5, 0))

            self.stage.Save()
            logger.info("Growth simulation stage initialized")

        except Exception as e:
            logger.error(f"Error initializing stage: {e}")

    def get_growth_prediction(self, current_conditions, days=30):
        """Get growth prediction from cloud API"""
        try:
            payload = {
                'temperature': current_conditions.get('temperature', 25),
                'humidity': current_conditions.get('humidity', 60),
                'light': current_conditions.get('light', 500),
                'soil_moisture': current_conditions.get('soil_moisture', 50),
                'days': days
            }

            response = requests.post(
                f"{self.cloud_api_url}/api/growth/predict",
                json=payload,
                timeout=10
            )

            if response.status_code == 200:
                result = response.json()
                return result.get('prediction')
            else:
                logger.error(f"API request failed: {response.status_code}")
                return None

        except Exception as e:
            logger.error(f"Error getting growth prediction: {e}")
            return None

    def simulate_growth(self, prediction_data, animation_speed=1.0):
        """
        Animate plant growth based on prediction

        Args:
            prediction_data: Growth prediction from API
            animation_speed: Speed multiplier (1.0 = real-time, higher = faster)
        """
        if not USD_AVAILABLE or not self.stage:
            logger.warning("USD not available, using console output")
            self.simulate_console(prediction_data, animation_speed)
            return

        try:
            daily_predictions = prediction_data.get('daily_predictions', [])

            plant_prim = self.stage.GetPrimAtPath("/World/Plant")
            plant_xform = UsdGeom.Xformable(plant_prim)

            initial_height = 5.0  # cm

            for day_data in daily_predictions:
                day = day_data['day']
                cumulative_growth = day_data['cumulative_growth']

                # Calculate new height
                new_height = initial_height + cumulative_growth

                # Update scale
                scale_factor = new_height / initial_height
                scale_op = plant_xform.AddScaleOp()
                scale_op.Set(Gf.Vec3f(scale_factor, scale_factor, scale_factor))

                # Update position (grow upward)
                translate_op = plant_xform.AddTranslateOp()
                translate_op.Set(Gf.Vec3d(0, new_height / 2, 0))

                self.stage.Save()

                logger.info(f"Day {day}: Height = {new_height:.2f} cm")

                # Delay based on animation speed
                time.sleep(1.0 / animation_speed)

            logger.info("Growth simulation completed")

        except Exception as e:
            logger.error(f"Error simulating growth: {e}")

    def simulate_console(self, prediction_data, animation_speed=1.0):
        """Console-based simulation output when USD is not available"""
        daily_predictions = prediction_data.get('daily_predictions', [])

        print("\n=== Plant Growth Simulation ===\n")
        print(f"Health Index: {prediction_data.get('health_index', 0):.1f}/100")
        print(f"Total Predicted Growth: {prediction_data.get('total_predicted_growth', 0):.2f} cm\n")
        print("Day | Growth (cm) | Cumulative (cm)")
        print("-" * 40)

        for day_data in daily_predictions:
            day = day_data['day']
            increment = day_data['growth_increment']
            cumulative = day_data['cumulative_growth']

            print(f"{day:3d} | {increment:10.2f} | {cumulative:14.2f}")
            time.sleep(0.5 / animation_speed)

        print("\n" + "=" * 40 + "\n")


if __name__ == "__main__":
    # Example usage
    simulation = GrowthSimulation()

    # Sample current conditions
    current_conditions = {
        'temperature': 25.0,
        'humidity': 65.0,
        'light': 500.0,
        'soil_moisture': 55.0
    }

    # Get prediction
    prediction = simulation.get_growth_prediction(current_conditions, days=14)

    if prediction:
        # Run simulation
        simulation.simulate_growth(prediction, animation_speed=2.0)
