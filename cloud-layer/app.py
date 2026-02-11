"""
Cloud Layer Main Application
Flask API server for data storage, analytics, and visualization
"""

from flask import Flask, jsonify, request
from flask_cors import CORS
from loguru import logger
from api.routes import register_routes
from database.influxdb_client import InfluxDBClient
import sys

# Configure logging
logger.remove()
logger.add(sys.stdout, level="INFO")
logger.add("logs/cloud_layer.log", rotation="10 MB", level="DEBUG")

# Initialize Flask app
app = Flask(__name__)
CORS(app)

# Initialize database
db_client = InfluxDBClient()

# Register API routes
register_routes(app, db_client)

@app.route('/')
def index():
    return jsonify({
        "service": "AI Micro-Farming Digital Twin - Cloud Layer",
        "status": "running",
        "version": "1.0.0"
    })

@app.route('/health')
def health():
    db_status = db_client.check_connection()
    return jsonify({
        "status": "healthy" if db_status else "unhealthy",
        "database": "connected" if db_status else "disconnected"
    })

if __name__ == '__main__':
    logger.info("Starting Cloud Layer Application")
    app.run(host='0.0.0.0', port=5000, debug=True)
