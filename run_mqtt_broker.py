"""
Simple MQTT Broker for Development
Using async-mqtt-broker
"""
import asyncio
import logging
from mqtt_broker import create_broker

logging.basicConfig(level=logging.INFO, format='%(asctime)s - %(message)s')
logger = logging.getLogger(__name__)

async def main():
    broker = create_broker(port=1883, host='0.0.0.0')
    
    logger.info("=" * 50)
    logger.info("MQTT Broker Started Successfully!")
    logger.info("Listening on: 0.0.0.0:1883")
    logger.info("=" * 50)
    
    await broker.serve_forever()

if __name__ == '__main__':
    try:
        asyncio.run(main())
    except KeyboardInterrupt:
        logger.info("Shutting down MQTT broker...")
