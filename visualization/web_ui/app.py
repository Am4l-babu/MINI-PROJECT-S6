"""
Flask Dashboard Application for AI Micro-Farming
Features:
- User authentication (admin/user roles)
- Real-time sensor data visualization
- Admin calibration panel
- RESTful API endpoints
- WebSocket support for live updates
"""

import importlib.util
import pkgutil

if not hasattr(pkgutil, "get_loader"):
    def _get_loader(fullname):
        try:
            spec = importlib.util.find_spec(fullname)
        except (ValueError, ImportError):
            return None
        return spec.loader if spec else None
    pkgutil.get_loader = _get_loader

from flask import Flask, render_template, request, jsonify, session, redirect, url_for, flash
from flask_socketio import SocketIO, emit
from flask_cors import CORS
from werkzeug.security import generate_password_hash, check_password_hash
import paho.mqtt.client as mqtt
import json
import sqlite3
from datetime import datetime, timedelta
from functools import wraps
import threading
import time

app = Flask(__name__)
app.config['SECRET_KEY'] = 'your-secret-key-change-this-in-production'
CORS(app)
socketio = SocketIO(app, cors_allowed_origins="*", async_mode="threading")
SOCKETIO_ENABLED = False

# MQTT Configuration
MQTT_BROKER = "192.168.1.5"
MQTT_PORT = 1883
MQTT_USER = ""
MQTT_PASSWORD = ""

# Database configuration
DATABASE = 'farm_dashboard.db'

# Global variables
latest_sensor_data = {}
mqtt_client = None

def safe_emit(event, data):
    """Emit Socket.IO event without crashing on backend incompatibilities."""
    if not SOCKETIO_ENABLED:
        return
    try:
        socketio.emit(event, data)
    except Exception as exc:
        print(f"[WARN] Socket.IO emit failed: {exc}")

#===============================================================================
# Database Functions
#===============================================================================

def get_db():
    """Get database connection"""
    conn = sqlite3.connect(DATABASE)
    conn.row_factory = sqlite3.Row
    return conn

def init_db():
    """Initialize database with tables"""
    conn = get_db()
    cursor = conn.cursor()

    # Users table
    cursor.execute('''
        CREATE TABLE IF NOT EXISTS users (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            username TEXT UNIQUE NOT NULL,
            password TEXT NOT NULL,
            role TEXT NOT NULL,
            created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
        )
    ''')

    # Sensor data table
    cursor.execute('''
        CREATE TABLE IF NOT EXISTS sensor_data (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            device_id TEXT,
            timestamp TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
            temperature REAL,
            humidity REAL,
            light REAL,
            soil_moisture REAL,
            ph REAL,
            ec REAL,
            rssi INTEGER
        )
    ''')

    # Calibration history table
    cursor.execute('''
        CREATE TABLE IF NOT EXISTS calibration_history (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            sensor_type TEXT,
            parameter TEXT,
            old_value TEXT,
            new_value TEXT,
            calibrated_by TEXT,
            timestamp TIMESTAMP DEFAULT CURRENT_TIMESTAMP
        )
    ''')

    # Alerts table
    cursor.execute('''
        CREATE TABLE IF NOT EXISTS alerts (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            sensor_type TEXT,
            alert_message TEXT,
            severity TEXT,
            resolved BOOLEAN DEFAULT 0,
            timestamp TIMESTAMP DEFAULT CURRENT_TIMESTAMP
        )
    ''')

    # Create default admin and user if they don't exist
    cursor.execute("SELECT * FROM users WHERE username = 'admin'")
    if not cursor.fetchone():
        admin_hash = generate_password_hash('admin123')
        cursor.execute("INSERT INTO users (username, password, role) VALUES (?, ?, ?)",
                      ('admin', admin_hash, 'admin'))

    cursor.execute("SELECT * FROM users WHERE username = 'user'")
    if not cursor.fetchone():
        user_hash = generate_password_hash('user123')
        cursor.execute("INSERT INTO users (username, password, role) VALUES (?, ?, ?)",
                      ('user', user_hash, 'user'))

    conn.commit()
    conn.close()

#===============================================================================
# Authentication Decorators
#===============================================================================

def login_required(f):
    """Decorator for routes that require authentication"""
    @wraps(f)
    def decorated_function(*args, **kwargs):
        if 'user_id' not in session:
            return redirect(url_for('login'))
        return f(*args, **kwargs)
    return decorated_function

def admin_required(f):
    """Decorator for routes that require admin role"""
    @wraps(f)
    def decorated_function(*args, **kwargs):
        if 'user_id' not in session:
            return redirect(url_for('login'))
        if session.get('role') != 'admin':
            flash('Admin access required', 'error')
            return redirect(url_for('dashboard'))
        return f(*args, **kwargs)
    return decorated_function

#===============================================================================
# MQTT Functions
#===============================================================================

def on_connect(client, userdata, flags, rc):
    """MQTT connection callback"""
    if rc == 0:
        print("[OK] Connected to MQTT Broker")
        client.subscribe("sensors/data")
        client.subscribe("sensors/status")
        client.subscribe("sensors/calibration")
    else:
        print(f"[ERROR] Failed to connect, return code {rc}")

def on_message(client, userdata, msg):
    """MQTT message callback"""
    global latest_sensor_data

    try:
        payload = json.loads(msg.payload.decode())

        if msg.topic == "sensors/data":
            # Store in database
            conn = get_db()
            cursor = conn.cursor()
            cursor.execute('''
                INSERT INTO sensor_data
                (device_id, temperature, humidity, light, soil_moisture, ph, ec, rssi)
                VALUES (?, ?, ?, ?, ?, ?, ?, ?)
            ''', (
                payload.get('device_id'),
                float(payload.get('temperature', 0)),
                float(payload.get('humidity', 0)),
                float(payload.get('light', 0)),
                float(payload.get('soil_moisture', 0)),
                float(payload.get('ph', 0)),
                float(payload.get('ec', 0)),
                payload.get('rssi', 0)
            ))
            conn.commit()
            conn.close()

            # Update latest data
            latest_sensor_data = payload

            # Broadcast to connected clients via WebSocket
            safe_emit('sensor_update', payload)

            # Check for alerts
            check_alerts(payload)

        elif msg.topic == "sensors/calibration":
            # Broadcast calibration data
            safe_emit('calibration_update', payload)

        elif msg.topic == "sensors/status":
            # Broadcast device status
            safe_emit('status_update', payload)

    except Exception as e:
        print(f"Error processing message: {e}")

def check_alerts(data):
    """Check sensor data for alert conditions"""
    alerts = []

    temp = float(data.get('temperature', 25))
    humidity = float(data.get('humidity', 60))
    moisture = float(data.get('soil_moisture', 50))
    ph = float(data.get('ph', 7))

    if temp < 18 or temp > 30:
        alerts.append(('temperature', f'Temperature {temp}°C out of range', 'warning'))
    if humidity < 40 or humidity > 80:
        alerts.append(('humidity', f'Humidity {humidity}% out of range', 'warning'))
    if moisture < 30:
        alerts.append(('soil_moisture', f'Soil moisture low: {moisture}%', 'critical'))
    if ph < 5.5 or ph > 7.5:
        alerts.append(('ph', f'pH {ph} out of optimal range', 'warning'))

    # Store alerts in database
    if alerts:
        conn = get_db()
        cursor = conn.cursor()
        for alert in alerts:
            cursor.execute('''
                INSERT INTO alerts (sensor_type, alert_message, severity)
                VALUES (?, ?, ?)
            ''', alert)
        conn.commit()
        conn.close()

        # Broadcast alerts
        safe_emit('new_alerts', {'alerts': [{'type': a[0], 'message': a[1], 'severity': a[2]} for a in alerts]})

def setup_mqtt():
    """Initialize MQTT client"""
    global mqtt_client

    mqtt_client = mqtt.Client()
    if MQTT_USER and MQTT_PASSWORD:
        mqtt_client.username_pw_set(MQTT_USER, MQTT_PASSWORD)

    mqtt_client.on_connect = on_connect
    mqtt_client.on_message = on_message

    try:
        mqtt_client.connect(MQTT_BROKER, MQTT_PORT, 60)
        mqtt_client.loop_start()
        print("[OK] MQTT Client started")
    except Exception as e:
        print(f"[ERROR] MQTT Connection failed: {e}")
        print("[INFO] Dashboard will run in demo mode without live sensor data")

#===============================================================================
# Routes - Authentication
#===============================================================================

@app.route('/')
def index():
    """Landing page"""
    if 'user_id' in session:
        return redirect(url_for('dashboard'))
    return redirect(url_for('login'))

@app.route('/login', methods=['GET', 'POST'])
def login():
    """Login page"""
    if request.method == 'POST':
        username = request.form['username']
        password = request.form['password']

        conn = get_db()
        cursor = conn.cursor()
        cursor.execute("SELECT * FROM users WHERE username = ?", (username,))
        user = cursor.fetchone()
        conn.close()

        if user and check_password_hash(user['password'], password):
            session['user_id'] = user['id']
            session['username'] = user['username']
            session['role'] = user['role']
            flash(f'Welcome back, {username}!', 'success')

            if user['role'] == 'admin':
                return redirect(url_for('admin_dashboard'))
            else:
                return redirect(url_for('dashboard'))
        else:
            flash('Invalid username or password', 'error')

    return render_template('login.html')

@app.route('/logout')
def logout():
    """Logout user"""
    session.clear()
    flash('You have been logged out', 'info')
    return redirect(url_for('login'))

#===============================================================================
# Routes - User Dashboard
#===============================================================================

@app.route('/dashboard')
@login_required
def dashboard():
    """User dashboard - monitored view only"""
    return render_template('dashboard.html',
                         username=session.get('username'),
                         role=session.get('role'))

#===============================================================================
# Routes - Admin Dashboard
#===============================================================================

@app.route('/admin')
@admin_required
def admin_dashboard():
    """Admin dashboard with full control and calibration"""
    return render_template('admin.html',
                         username=session.get('username'))

#===============================================================================
# API Endpoints - Sensor Data
#===============================================================================

@app.route('/api/sensor/latest')
@login_required
def get_latest_sensor_data():
    """Get latest sensor readings"""
    return jsonify(latest_sensor_data)

@app.route('/api/sensor/history')
@login_required
def get_sensor_history():
    """Get historical sensor data"""
    hours = request.args.get('hours', 24, type=int)

    conn = get_db()
    cursor = conn.cursor()
    cursor.execute('''
        SELECT * FROM sensor_data
        WHERE timestamp >= datetime('now', '-' || ? || ' hours')
        ORDER BY timestamp DESC
    ''', (hours,))

    rows = cursor.fetchall()
    conn.close()

    data = []
    for row in rows:
        data.append(dict(row))

    return jsonify(data)

@app.route('/api/sensor/stats')
@login_required
def get_sensor_stats():
    """Get statistical summary"""
    hours = request.args.get('hours', 24, type=int)

    conn = get_db()
    cursor = conn.cursor()
    cursor.execute('''
        SELECT
            AVG(temperature) as temp_avg,
            MIN(temperature) as temp_min,
            MAX(temperature) as temp_max,
            AVG(humidity) as hum_avg,
            MIN(humidity) as hum_min,
            MAX(humidity) as hum_max,
            AVG(soil_moisture) as soil_avg,
            MIN(soil_moisture) as soil_min,
            MAX(soil_moisture) as soil_max,
            AVG(ph) as ph_avg,
            AVG(ec) as ec_avg
        FROM sensor_data
        WHERE timestamp >= datetime('now', '-' || ? || ' hours')
    ''', (hours,))

    stats = dict(cursor.fetchone())
    conn.close()

    return jsonify(stats)

#===============================================================================
# API Endpoints - Calibration (Admin Only)
#===============================================================================

@app.route('/api/calibration/start', methods=['POST'])
@admin_required
def start_calibration():
    """Start calibration mode for a sensor"""
    data = request.json
    sensor = data.get('sensor')

    mqtt_client.publish('sensors/calibrate', json.dumps({
        'mode': 'start',
        'sensor': sensor
    }))

    return jsonify({'status': 'success', 'message': f'Calibration started for {sensor}'})

@app.route('/api/calibration/stop', methods=['POST'])
@admin_required
def stop_calibration():
    """Stop calibration mode"""
    mqtt_client.publish('sensors/calibrate', json.dumps({
        'mode': 'stop'
    }))

    return jsonify({'status': 'success', 'message': 'Calibration stopped'})

@app.route('/api/calibration/save', methods=['POST'])
@admin_required
def save_calibration():
    """Save calibration values"""
    data = request.json
    sensor = data.get('sensor')
    values = data.get('values')

    # Save to calibration history
    conn = get_db()
    cursor = conn.cursor()
    for key, value in values.items():
        cursor.execute('''
            INSERT INTO calibration_history
            (sensor_type, parameter, new_value, calibrated_by)
            VALUES (?, ?, ?, ?)
        ''', (sensor, key, str(value), session.get('username')))
    conn.commit()
    conn.close()

    # Send to ESP32
    mqtt_client.publish('sensors/calibrate', json.dumps({
        'mode': 'save',
        'sensor': sensor,
        **values
    }))

    return jsonify({'status': 'success', 'message': 'Calibration saved'})

#===============================================================================
# API Endpoints - Alerts
#===============================================================================

@app.route('/api/alerts')
@login_required
def get_alerts():
    """Get recent alerts"""
    conn = get_db()
    cursor = conn.cursor()
    cursor.execute('''
        SELECT * FROM alerts
        WHERE resolved = 0
        ORDER BY timestamp DESC
        LIMIT 50
    ''')

    alerts = [dict(row) for row in cursor.fetchall()]
    conn.close()

    return jsonify(alerts)

@app.route('/api/alerts/resolve/<int:alert_id>', methods=['POST'])
@admin_required
def resolve_alert(alert_id):
    """Mark alert as resolved"""
    conn = get_db()
    cursor = conn.cursor()
    cursor.execute('UPDATE alerts SET resolved = 1 WHERE id = ?', (alert_id,))
    conn.commit()
    conn.close()

    return jsonify({'status': 'success'})

#===============================================================================
# WebSocket Events
#===============================================================================

@socketio.on('connect')
def handle_connect(auth=None):
    """Handle WebSocket connection"""
    print(f'Client connected: {request.sid}')
    # Avoid emitting on connect to prevent compatibility errors.

@socketio.on('disconnect')
def handle_disconnect():
    """Handle WebSocket disconnection"""
    print(f'Client disconnected: {request.sid}')

@socketio.on('request_data')
def handle_data_request():
    """Handle client request for latest data"""
    emit('sensor_update', latest_sensor_data)

#===============================================================================
# Initialization
#===============================================================================

if __name__ == '__main__':
    print("=" * 45)
    print("  Smart Farming Dashboard Server")
    print("=" * 45)

    # Initialize database
    init_db()
    print("[OK] Database initialized")

    # Setup MQTT
    setup_mqtt()

    # Default credentials
    print("\nDefault Login Credentials:")
    print("   Admin: admin / admin123")
    print("   User:  user / user123")
    print("\nStarting Flask server...")
    print("   Dashboard: http://localhost:5000")
    print("=" * 45)

    # Run Flask app without Socket.IO to avoid engine incompatibilities
    app.run(host='0.0.0.0', port=5000, debug=False)
