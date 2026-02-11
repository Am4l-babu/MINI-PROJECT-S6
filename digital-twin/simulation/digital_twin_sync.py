"""
Digital Twin State Synchronization
Connects sensor data to 3D visualization in NVIDIA Omniverse
"""

import paho.mqtt.client as mqtt
import json
from loguru import logger
import yaml
import time

# Try importing USD - gracefully handle if Omniverse not installed
try:
    from pxr import Usd, UsdGeom, Gf
    USD_AVAILABLE = True
except ImportError:
    logger.warning("USD Python API not available. Install usd-core for full functionality.")
    USD_AVAILABLE = False


class DigitalTwinSync:
    def __init__(self, stage_path="digital_twin_stage.usda"):
        self.stage_path = stage_path
        self.stage = None
        self.current_state = {
            'temperature': 25.0,
            'humidity': 60.0,
            'soil_moisture': 50.0,
            'light': 500.0,
            'plant_height': 10.0  # cm
        }

        # Load MQTT configuration
        with open('../config/mqtt_config.yaml', 'r') as f:
            config = yaml.safe_load(f)

        self.broker = config['broker']['host']
        self.port = config['broker']['port']
        self.username = config['broker'].get('username')
        self.password = config['broker'].get('password')

        # Initialize USD stage if available
        if USD_AVAILABLE:
            self.initialize_stage()

        # Initialize MQTT client
        self.mqtt_client = mqtt.Client()
        self.mqtt_client.on_connect = self.on_connect
        self.mqtt_client.on_message = self.on_message

        if self.username and self.password:
            self.mqtt_client.username_pw_set(self.username, self.password)

    def initialize_stage(self):
        """Initialize USD stage for digital twin"""
        try:
            self.stage = Usd.Stage.CreateNew(self.stage_path)
            logger.info(f"USD stage created: {self.stage_path}")

            # Set up default prim
            UsdGeom.SetStageUpAxis(self.stage, UsdGeom.Tokens.y)

            # Create basic scene structure
            self.create_scene_layout()

        except Exception as e:
            logger.error(f"Error initializing USD stage: {e}")

    def create_scene_layout(self):
        """Create basic 3D scene layout"""
        if not self.stage:
            return

        # Define paths for scene objects
        plant_path = "/World/Plant"
        tray_path = "/World/FarmingTray"
        light_path = "/World/GrowLight"

        # Create plant (simple sphere for now - replace with actual model)
        plant = UsdGeom.Sphere.Define(self.stage, plant_path)
        plant.CreateRadiusAttr(5.0)
        plant.AddTranslateOp().Set(Gf.Vec3d(0, 10, 0))

        # Create farming tray
        tray = UsdGeom.Cube.Define(self.stage, tray_path)
        tray.CreateSizeAttr(1.0)
        tray.AddScaleOp().Set(Gf.Vec3f(50, 2, 50))
        tray.AddTranslateOp().Set(Gf.Vec3d(0, 0, 0))

        # Create grow light
        light = UsdGeom.Sphere.Define(self.stage, light_path)
        light.CreateRadiusAttr(10.0)
        light.AddTranslateOp().Set(Gf.Vec3d(0, 100, 0))

        self.stage.Save()
        logger.info("Scene layout created")

    def on_connect(self, client, userdata, flags, rc):
        """MQTT connection callback"""
        if rc == 0:
            logger.info("Connected to MQTT broker for Digital Twin sync")
            client.subscribe("sensors/data")
        else:
            logger.error(f"Failed to connect to MQTT broker: {rc}")

    def on_message(self, client, userdata, msg):
        """MQTT message callback"""
        try:
            payload = json.loads(msg.payload.decode())
            logger.debug(f"Received sensor data: {payload}")

            # Update current state
            self.current_state['temperature'] = payload.get('temperature', self.current_state['temperature'])
            self.current_state['humidity'] = payload.get('humidity', self.current_state['humidity'])
            self.current_state['soil_moisture'] = payload.get('soil_moisture', self.current_state['soil_moisture'])
            self.current_state['light'] = payload.get('light', self.current_state['light'])

            # Update digital twin visualization
            self.update_twin()

        except json.JSONDecodeError as e:
            logger.error(f"Failed to decode MQTT message: {e}")
        except Exception as e:
            logger.error(f"Error processing MQTT message: {e}")

    def update_twin(self):
        """Update digital twin based on current sensor state"""
        if not USD_AVAILABLE or not self.stage:
            logger.debug(f"State updated (visualization disabled): {self.current_state}")
            return

        try:
            # Update plant height based on growth prediction
            plant_prim = self.stage.GetPrimAtPath("/World/Plant")
            if plant_prim:
                # Scale plant based on height
                scale_factor = self.current_state['plant_height'] / 10.0
                scale_op = UsdGeom.Xformable(plant_prim).AddScaleOp()
                scale_op.Set(Gf.Vec3f(scale_factor, scale_factor, scale_factor))

            # Update environment color based on health
            health_score = self.calculate_health_score()
            # Color coding: green (healthy) → yellow (warning) → red (critical)

            self.stage.Save()
            logger.debug(f"Digital twin updated. Health: {health_score:.1f}")

        except Exception as e:
            logger.error(f"Error updating digital twin: {e}")

    def calculate_health_score(self):
        """Calculate plant health score (0-100)"""
        # Simple scoring based on optimal ranges
        temp = self.current_state['temperature']
        humidity = self.current_state['humidity']
        moisture = self.current_state['soil_moisture']

        temp_score = 100 if 20 <= temp <= 30 else max(0, 100 - abs(temp - 25) * 5)
        humidity_score = 100 if 50 <= humidity <= 80 else max(0, 100 - abs(humidity - 65) * 3)
        moisture_score = 100 if 40 <= moisture <= 70 else max(0, 100 - abs(moisture - 55) * 3)

        return (temp_score + humidity_score + moisture_score) / 3

    def run(self):
        """Start digital twin synchronization"""
        try:
            self.mqtt_client.connect(self.broker, self.port, 60)
            self.mqtt_client.loop_start()

            logger.info("Digital Twin synchronization started")

            while True:
                time.sleep(1)

        except KeyboardInterrupt:
            logger.info("Stopping Digital Twin sync...")
        finally:
            self.mqtt_client.loop_stop()
            self.mqtt_client.disconnect()


if __name__ == "__main__":
    twin = DigitalTwinSync()
    twin.run()
