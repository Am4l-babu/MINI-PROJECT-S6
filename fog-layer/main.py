"""
Fog Layer Main Application
Runs on Raspberry Pi or local PC for real-time data processing and local control
"""

import time
from loguru import logger
from mqtt_client.subscriber import MQTTSubscriber
from data_processor.processor import DataProcessor
from local_control.controller import LocalController
from database.local_db import LocalDatabase

def main():
    logger.info("Starting Fog Layer Application")

    # Initialize components
    db = LocalDatabase()
    processor = DataProcessor(db)
    controller = LocalController()
    mqtt_client = MQTTSubscriber(processor, controller)

    try:
        # Start MQTT client
        mqtt_client.connect()
        mqtt_client.start_loop()

        logger.info("Fog Layer is running. Press Ctrl+C to stop.")

        # Main loop
        while True:
            # Periodic tasks can be added here
            time.sleep(1)

    except KeyboardInterrupt:
        logger.info("Shutting down Fog Layer...")
    except Exception as e:
        logger.error(f"Error in main loop: {e}")
    finally:
        mqtt_client.disconnect()
        db.close()
        logger.info("Fog Layer stopped")

if __name__ == "__main__":
    main()
