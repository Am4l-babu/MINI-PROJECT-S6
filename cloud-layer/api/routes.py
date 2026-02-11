"""
API Routes for Cloud Layer
"""

from flask import jsonify, request
from datetime import datetime, timedelta
from loguru import logger

def register_routes(app, db_client):

    @app.route('/api/sensors/data', methods=['POST'])
    def receive_sensor_data():
        """Receive and store sensor data"""
        try:
            data = request.get_json()

            # Write to InfluxDB
            success = db_client.write_sensor_data(
                measurement='environment',
                tags={'device_id': data.get('device_id', 'unknown')},
                fields={
                    'temperature': float(data.get('temperature', 0)),
                    'humidity': float(data.get('humidity', 0)),
                    'soil_moisture': float(data.get('soil_moisture', 0)),
                    'light': float(data.get('light', 0)),
                    'ph': float(data.get('ph', 0)),
                    'ec': float(data.get('ec', 0))
                }
            )

            if success:
                return jsonify({'status': 'success', 'message': 'Data stored'}), 201
            else:
                return jsonify({'status': 'error', 'message': 'Failed to store data'}), 500

        except Exception as e:
            logger.error(f"Error receiving sensor data: {e}")
            return jsonify({'status': 'error', 'message': str(e)}), 500

    @app.route('/api/sensors/data', methods=['GET'])
    def get_sensor_data():
        """Retrieve sensor data with time range"""
        try:
            # Get query parameters
            hours = int(request.args.get('hours', 24))
            device_id = request.args.get('device_id')

            # Query InfluxDB
            data = db_client.query_sensor_data(
                measurement='environment',
                hours=hours,
                device_id=device_id
            )

            return jsonify({'status': 'success', 'data': data}), 200

        except Exception as e:
            logger.error(f"Error retrieving sensor data: {e}")
            return jsonify({'status': 'error', 'message': str(e)}), 500

    @app.route('/api/sensors/latest', methods=['GET'])
    def get_latest_data():
        """Get latest sensor readings"""
        try:
            device_id = request.args.get('device_id')

            data = db_client.query_latest_data(
                measurement='environment',
                device_id=device_id
            )

            return jsonify({'status': 'success', 'data': data}), 200

        except Exception as e:
            logger.error(f"Error retrieving latest data: {e}")
            return jsonify({'status': 'error', 'message': str(e)}), 500

    @app.route('/api/analytics/summary', methods=['GET'])
    def get_analytics_summary():
        """Get statistical summary of sensor data"""
        try:
            hours = int(request.args.get('hours', 24))
            device_id = request.args.get('device_id')

            summary = db_client.get_statistics(
                measurement='environment',
                hours=hours,
                device_id=device_id
            )

            return jsonify({'status': 'success', 'summary': summary}), 200

        except Exception as e:
            logger.error(f"Error computing analytics: {e}")
            return jsonify({'status': 'error', 'message': str(e)}), 500

    @app.route('/api/growth/predict', methods=['POST'])
    def predict_growth():
        """Predict plant growth based on current conditions"""
        try:
            data = request.get_json()

            # Import growth model
            from ml_models.growth_predictor import GrowthPredictor

            predictor = GrowthPredictor()
            prediction = predictor.predict(
                temperature=data.get('temperature'),
                humidity=data.get('humidity'),
                light=data.get('light'),
                soil_moisture=data.get('soil_moisture'),
                days=data.get('days', 7)
            )

            return jsonify({'status': 'success', 'prediction': prediction}), 200

        except Exception as e:
            logger.error(f"Error predicting growth: {e}")
            return jsonify({'status': 'error', 'message': str(e)}), 500

    @app.route('/api/control/command', methods=['POST'])
    def send_control_command():
        """Send control command to actuators"""
        try:
            data = request.get_json()

            # Forward command to MQTT
            from mqtt_bridge.publisher import CloudMQTTPublisher

            publisher = CloudMQTTPublisher()
            success = publisher.publish_command(data)

            if success:
                return jsonify({'status': 'success', 'message': 'Command sent'}), 200
            else:
                return jsonify({'status': 'error', 'message': 'Failed to send command'}), 500

        except Exception as e:
            logger.error(f"Error sending command: {e}")
            return jsonify({'status': 'error', 'message': str(e)}), 500
