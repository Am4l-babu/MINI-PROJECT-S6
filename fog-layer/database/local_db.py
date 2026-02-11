"""
Local SQLite database for caching sensor data
"""

import sqlite3
from loguru import logger
from datetime import datetime
import json

class LocalDatabase:
    def __init__(self, db_path='local_data.db'):
        self.db_path = db_path
        self.conn = None
        self.create_tables()

    def create_tables(self):
        """Create database tables if they don't exist"""
        try:
            self.conn = sqlite3.connect(self.db_path, check_same_thread=False)
            cursor = self.conn.cursor()

            # Sensor data table
            cursor.execute('''
                CREATE TABLE IF NOT EXISTS sensor_data (
                    id INTEGER PRIMARY KEY AUTOINCREMENT,
                    timestamp TEXT NOT NULL,
                    device_id TEXT,
                    temperature REAL,
                    humidity REAL,
                    soil_moisture REAL,
                    light REAL,
                    ph REAL,
                    ec REAL,
                    temperature_avg REAL,
                    humidity_avg REAL,
                    moisture_avg REAL
                )
            ''')

            # Actuator status table
            cursor.execute('''
                CREATE TABLE IF NOT EXISTS actuator_status (
                    id INTEGER PRIMARY KEY AUTOINCREMENT,
                    timestamp TEXT NOT NULL,
                    device_id TEXT,
                    pump INTEGER,
                    fan INTEGER,
                    light INTEGER,
                    valve INTEGER,
                    light_intensity INTEGER
                )
            ''')

            self.conn.commit()
            logger.info("Database tables created successfully")

        except sqlite3.Error as e:
            logger.error(f"Database error: {e}")

    def insert_sensor_data(self, data):
        """Insert sensor data into database"""
        try:
            cursor = self.conn.cursor()
            cursor.execute('''
                INSERT INTO sensor_data (
                    timestamp, device_id, temperature, humidity, soil_moisture,
                    light, ph, ec, temperature_avg, humidity_avg, moisture_avg
                ) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
            ''', (
                data.get('timestamp'),
                data.get('device_id'),
                data.get('temperature'),
                data.get('humidity'),
                data.get('soil_moisture'),
                data.get('light'),
                data.get('ph'),
                data.get('ec'),
                data.get('temperature_avg'),
                data.get('humidity_avg'),
                data.get('moisture_avg')
            ))
            self.conn.commit()
            return True

        except sqlite3.Error as e:
            logger.error(f"Error inserting sensor data: {e}")
            return False

    def insert_actuator_status(self, data):
        """Insert actuator status into database"""
        try:
            cursor = self.conn.cursor()
            cursor.execute('''
                INSERT INTO actuator_status (
                    timestamp, device_id, pump, fan, light, valve, light_intensity
                ) VALUES (?, ?, ?, ?, ?, ?, ?)
            ''', (
                data.get('timestamp'),
                data.get('device_id'),
                data.get('pump'),
                data.get('fan'),
                data.get('light'),
                data.get('valve'),
                data.get('light_intensity')
            ))
            self.conn.commit()
            return True

        except sqlite3.Error as e:
            logger.error(f"Error inserting actuator status: {e}")
            return False

    def get_recent_data(self, table_name, limit=100):
        """Retrieve recent data from specified table"""
        try:
            cursor = self.conn.cursor()
            cursor.execute(f'SELECT * FROM {table_name} ORDER BY timestamp DESC LIMIT ?', (limit,))
            rows = cursor.fetchall()
            return rows

        except sqlite3.Error as e:
            logger.error(f"Error retrieving data: {e}")
            return []

    def close(self):
        """Close database connection"""
        if self.conn:
            self.conn.close()
            logger.info("Database connection closed")
