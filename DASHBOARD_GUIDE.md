# 🌱 Smart Farming Dashboard - Complete Guide

## ✅ What Has Been Created

### 1. Enhanced ESP32 Firmware with Calibration Mode
**File**: `firmware/esp32-sensor-node/src/main_calibration.cpp`

**Features:**
- ✅ Real-time sensor data collection (DHT22, BH1750, Soil, pH, EC)
- ✅ Calibration mode activated via MQTT commands
- ✅ Raw sensor values for calibration
- ✅ Persistent calibration storage (EEPROM)
- ✅ Beautiful serial output with tables
- ✅ Automatic reconnection
- ✅ Heartbeat status updates

**MQTT Topics:**
- `sensors/data` - Normal sensor readings
- `sensors/calibration` - Raw calibration data
- `sensors/calibrate` - Calibration commands
- `sensors/status` - Device status

### 2. Beautiful Web Dashboard System
**Location**: `visualization/web_ui/`

**Backend** (`app.py`):
- ✅ User authentication (Admin & User roles)
- ✅ SQLite database for sensor data, users, alerts
- ✅ WebSocket support for real-time updates
- ✅ MQTT integration
- ✅ RESTful API endpoints
- ✅ Sensor calibration API
- ✅ Alert system with notifications

**Frontend Templates**:
- ✅ `base.html` - Beautiful base template with navigation
- ✅ `login.html` - Modern login page with gradients
- 📝 `dashboard.html` - User monitoring dashboard (to be created)
- 📝 `admin.html` - Admin panel with calibration (to be created)

## 🚀 Quick Start Guide

### Step 1: Upload Enhanced ESP32 Firmware

```bash
# Navigate to ESP32 project
cd firmware/esp32-sensor-node

# IMPORTANT: Rename the calibration firmware to main.cpp
# Option A: Backup old file
mv src/main.cpp src/main_old.cpp
mv src/main_calibration.cpp src/main.cpp

# Option B: Just overwrite
cp src/main_calibration.cpp src/main.cpp

# Configure WiFi/MQTT in include/config.h
# Then upload
pio run --target upload
pio device monitor
```

### Step 2: Install Dashboard Dependencies

```bash
cd visualization/web_ui

# Install Python dependencies
pip install -r requirements.txt
```

### Step 3: Start MQTT Broker

```bash
# Install Mosquitto if not already installed
# Ubuntu/Debian:
sudo apt install mosquitto mosquitto-clients

# Windows: Download from mosquitto.org
# macOS:
brew install mosquitto

# Start broker
mosquitto -v
```

### Step 4: Launch Dashboard

```bash
cd visualization/web_ui
python app.py
```

### Step 5: Access Dashboards

Open browser and go to:
- **Login Page**: http://localhost:5000

**Login Credentials:**
- **Admin**: `admin` / `admin123` (full access + calibration)
- **User**: `user` / `user123` (monitoring only)

## 📊 Dashboard Features

### User Dashboard (Coming Soon)
- 📈 Real-time sensor charts (Temperature, Humidity, Light, Soil, pH, EC)
- 🎯 Current readings with gauges
- ⚠️ Alert notifications
- 📊 Historical data graphs
- 📱 Responsive design
- 🔄 Auto-refresh every 2 seconds

### Admin Dashboard (Coming Soon)
All user features PLUS:
- 🔧 **Sensor Calibration Panel**
  - Soil Moisture calibration (dry/wet values)
  - pH sensor calibration (offset adjustment)
  - EC sensor calibration (K-value)
  - Real-time raw values display
  - One-click calibration saving
- 👥 User management
- ⚙️ System configuration
- 📝 Calibration history
- 🚨 Alert configuration

## 🔧 Calibration Workflow

### Soil Moisture Calibration

1. **Login as Admin** → Go to Calibration Panel
2. **Click "Start Calibration"** for Soil Moisture
3. **Dry Reading**:
   - Remove sensor from soil (air dry)
   - Wait for reading to stabilize
   - Note the RAW value
   - Enter as "Dry Value"
4. **Wet Reading**:
   - Submerge sensor in water
   - Wait for reading to stabilize
   - Note the RAW value
   - Enter as "Wet Value"
5. **Click "Save Calibration"**
6. Values saved to ESP32 EEPROM permanently

### pH Sensor Calibration

1. **Start Calibration** for pH
2. **Use pH Buffer Solutions**:
   - Test with pH 7.0 buffer
   - Check reading
   - Calculate offset needed
   - Enter offset value
3. **Verify** with pH 4.0 and pH 10.0 buffers
4. **Save Calibration**

### EC Sensor  Calibration

1. **Start Calibration** for EC
2. **Use Standard EC Solution** (usually 1413 μS/cm)
3. **Measure** actual vs displayed
4. **Calculate K-value**: K = Actual / Displayed
5. **Enter K-value** and save

## 📡 Real-Time Communication Flow

```
ESP32 Sensors
     ↓
  MQTT Broker (mosquitto)
     ↓
Flask Backend (app.py)
     ↓
WebSocket (Socket.IO)
     ↓
Web Dashboard (Browser)
```

## 🎨 Dashboard Color Scheme

```css
Primary Green:   #10b981
Secondary Blue:  #3b82f6
Warning Orange:  #f59e0b
Danger Red:      #ef4444
Gradient:        #667eea → #764ba2
```

## 📝 API Endpoints

### Authentication
- `POST /login` - User login
- `GET /logout` - User logout

### Sensor Data
- `GET /api/sensor/latest` - Latest readings
- `GET /api/sensor/history?hours=24` - Historical data
- `GET /api/sensor/stats?hours=24` - Statistics

### Calibration (Admin Only)
- `POST /api/calibration/start` - Start calibration mode
  ```json
  {"sensor": "soil"}
  ```
- `POST /api/calibration/stop` - Stop calibration
- `POST /api/calibration/save` - Save calibration values
  ```json
  {
    "sensor": "soil",
    "values": {"dry": 2800, "wet": 1200}
  }
  ```

### Alerts
- `GET /api/alerts` - Get active alerts
- `POST /api/alerts/resolve/<id>` - Resolve alert

## 🌐 WebSocket Events

### Client → Server
- `connect` - Client connected
- `request_data` - Request latest data

### Server → Client
- `sensor_update` - New sensor data
  ```json
  {
    "temperature": 25.5,
    "humidity": 60.2,
    "soil_moisture": 45.5,
    ...
  }
  ```
- `calibration_update` - Calibration data
- `status_update` - Device status
- `new_alerts` - New alerts

## 📁 File Structure

```
visualization/web_ui/
├── app.py                      # ✅ Flask backend
├── requirements.txt            # ✅ Dependencies
├── farm_dashboard.db          # Auto-created database
├── templates/
│   ├── base.html              # ✅ Base template
│   ├── login.html             # ✅ Login page
│   ├── dashboard.html         # 📝 User dashboard (to create)
│   └── admin.html             # 📝 Admin panel (to create)
└── static/                    # Static files (CSS, JS, images)
```

## 🔒 Security Features

- ✅ Password hashing (Werkzeug)
- ✅ Session-based authentication
- ✅ Role-based access control (Admin/User)
- ✅ Protected API endpoints
- ✅ CORS enabled for development

## 📊 Database Schema

### users
```sql
id, username, password (hashed), role, created_at
```

### sensor_data
```sql
id, device_id, timestamp, temperature, humidity,
light, soil_moisture, ph, ec, rssi
```

### calibration_history
```sql
id, sensor_type, parameter, old_value, new_value,
calibrated_by, timestamp
```

### alerts
```sql
id, sensor_type, alert_message, severity,
resolved, timestamp
```

## 🎯 Next Steps

1. **Create User Dashboard HTML** (`dashboard.html`)
   - Real-time charts with Chart.js
   - Sensor value cards
   - Alert notifications

2. **Create Admin Dashboard HTML** (`admin.html`)
   - Calibration panel
   - Raw value displays
   - Control buttons

3. **Add Chart.js Visualizations**
   - Line charts for historical data
   - Gauge charts for current values
   - Bar charts for comparisons

4. **Test Complete System**
   - ESP32 → MQTT → Dashboard
   - Calibration workflow
   - Real-time updates

## 🔍 Troubleshooting

### ESP32 Not Connecting to MQTT
```bash
# Check broker is running
mosquitto -v

# Check ESP32 serial output
pio device monitor

# Verify broker IP in config.h
```

### Dashboard Not Receiving Data
```bash
# Check MQTT messages
mosquitto_sub -t "sensors/#" -v

# Check Flask console for errors
# Verify Socket.IO connection in browser console
```

### Calibration Not Saving
- Ensure admin login
- Check ESP32 serial output for "Calibration saved"
- Verify MQTT message published to `sensors/calibrate`

## 📚 Technology Stack

- **ESP32**: C++ with Arduino framework
- **Backend**: Python Flask, Socket.IO, MQTT
- **Database**: SQLite
- **Frontend**: HTML5, CSS3, JavaScript
- **Charts**: Chart.js
- **Real-time**: WebSockets (Socket.IO)
- **MQTT Broker**: Mosquitto

## 🎨 Beautiful UI Elements

- ✅ Gradient backgrounds
- ✅ Smooth animations
- ✅ Card-based layout
- ✅ Responsive design
- ✅ Modern icons (Font Awesome)
- ✅ Real-time updates
- ✅ Flash notifications

---

**Status**: Backend complete ✅ | Frontend templates in progress 📝

**Ready to use**: Login system, API endpoints, MQTT integration, ESP32 calibration firmware

**To be added**: User dashboard HTML, Admin dashboard HTML with calibration UI

Would you like me to create the remaining dashboard templates with beautiful charts and calibration controls?
