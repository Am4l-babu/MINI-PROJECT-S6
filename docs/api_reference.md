# API Reference

## Base URL

```
http://localhost:5000/api
```

## Authentication

Currently using basic authentication. Future versions will implement JWT tokens.

## Endpoints

### Health Check

#### GET /health

Check if the cloud service is running and database is connected.

**Response:**
```json
{
  "status": "healthy",
  "database": "connected"
}
```

---

### Sensor Data

#### POST /api/sensors/data

Submit sensor data to the cloud database.

**Request Body:**
```json
{
  "device_id": "ESP32-SENSOR-01",
  "temperature": 25.5,
  "humidity": 60.2,
  "soil_moisture": 45.5,
  "light": 450.0,
  "ph": 6.8,
  "ec": 1200.5
}
```

**Response:**
```json
{
  "status": "success",
  "message": "Data stored"
}
```

**Status Codes:**
- 201: Created successfully
- 500: Server error

---

#### GET /api/sensors/data

Retrieve historical sensor data.

**Query Parameters:**
- `hours` (optional): Number of hours to retrieve (default: 24)
- `device_id` (optional): Filter by device ID

**Example:**
```
GET /api/sensors/data?hours=48&device_id=ESP32-SENSOR-01
```

**Response:**
```json
{
  "status": "success",
  "data": [
    {
      "time": "2026-02-11T12:00:00Z",
      "field": "temperature",
      "value": 25.5,
      "device_id": "ESP32-SENSOR-01"
    },
    ...
  ]
}
```

---

#### GET /api/sensors/latest

Get the most recent sensor readings.

**Query Parameters:**
- `device_id` (optional): Filter by device ID

**Example:**
```
GET /api/sensors/latest?device_id=ESP32-SENSOR-01
```

**Response:**
```json
{
  "status": "success",
  "data": {
    "temperature": 25.5,
    "humidity": 60.2,
    "soil_moisture": 45.5,
    "light": 450.0,
    "ph": 6.8,
    "ec": 1200.5
  }
}
```

---

### Analytics

#### GET /api/analytics/summary

Get statistical summary of sensor data.

**Query Parameters:**
- `hours` (optional): Time window for statistics (default: 24)
- `device_id` (optional): Filter by device ID

**Example:**
```
GET /api/analytics/summary?hours=24
```

**Response:**
```json
{
  "status": "success",
  "summary": {
    "temperature_mean": 25.3,
    "temperature_min": 22.1,
    "temperature_max": 28.5,
    "humidity_mean": 62.5,
    "humidity_min": 55.0,
    "humidity_max": 70.0,
    "soil_moisture_mean": 48.2,
    "soil_moisture_min": 40.0,
    "soil_moisture_max": 60.0
  }
}
```

---

### Growth Prediction

#### POST /api/growth/predict

Predict plant growth based on environmental conditions.

**Request Body:**
```json
{
  "temperature": 25.0,
  "humidity": 65.0,
  "light": 500.0,
  "soil_moisture": 55.0,
  "days": 7
}
```

**Response:**
```json
{
  "status": "success",
  "prediction": {
    "current_conditions": {
      "temperature": 25.0,
      "humidity": 65.0,
      "soil_moisture": 55.0,
      "light": 500.0
    },
    "growth_factors": {
      "temperature_factor": 0.985,
      "humidity_factor": 1.0,
      "moisture_factor": 0.998,
      "light_factor": 1.0
    },
    "growth_rate": 0.0491,
    "health_index": 99.6,
    "daily_predictions": [
      {
        "day": 1,
        "growth_increment": 4.91,
        "cumulative_growth": 4.91
      },
      ...
    ],
    "total_predicted_growth": 35.24
  }
}
```

---

### Control Commands

#### POST /api/control/command

Send control command to actuators.

**Request Body:**
```json
{
  "pump": "on",
  "duration": 30000,
  "fan": "on",
  "light": "on",
  "light_intensity": 80
}
```

**Command Options:**

**Pump:**
```json
{
  "pump": "on",
  "duration": 30000  // milliseconds (optional)
}
```

**Fan:**
```json
{
  "fan": "on"  // or "off"
}
```

**Light:**
```json
{
  "light": "on",  // or "off"
  "light_intensity": 80  // 0-100 (optional)
}
```

**Response:**
```json
{
  "status": "success",
  "message": "Command sent"
}
```

---

## Error Responses

All endpoints may return error responses:

```json
{
  "status": "error",
  "message": "Error description"
}
```

**Common Status Codes:**
- 200: OK
- 201: Created
- 400: Bad Request
- 404: Not Found
- 500: Internal Server Error

---

## MQTT Topics

For real-time communication, the system uses MQTT:

### Publishing Topics

| Topic | Purpose | Format |
|-------|---------|--------|
| `sensors/data` | Sensor readings | JSON |
| `actuators/status` | Actuator state | JSON |

### Subscribing Topics

| Topic | Purpose | Format |
|-------|---------|--------|
| `actuators/control` | Control commands | JSON |
| `sensors/command` | Sensor configuration | JSON |

---

## Python Client Example

```python
import requests

# Get latest sensor data
response = requests.get('http://localhost:5000/api/sensors/latest')
data = response.json()
print(data)

# Predict growth
payload = {
    'temperature': 25.0,
    'humidity': 65.0,
    'light': 500.0,
    'soil_moisture': 55.0,
    'days': 7
}
response = requests.post('http://localhost:5000/api/growth/predict', json=payload)
prediction = response.json()
print(prediction)

# Send control command
command = {
    'pump': 'on',
    'duration': 30000
}
response = requests.post('http://localhost:5000/api/control/command', json=command)
print(response.json())
```

## JavaScript Client Example

```javascript
// Fetch latest sensor data
fetch('http://localhost:5000/api/sensors/latest')
  .then(response => response.json())
  .then(data => console.log(data));

// Predict growth
fetch('http://localhost:5000/api/growth/predict', {
  method: 'POST',
  headers: { 'Content-Type': 'application/json' },
  body: JSON.stringify({
    temperature: 25.0,
    humidity: 65.0,
    light: 500.0,
    soil_moisture: 55.0,
    days: 7
  })
})
  .then(response => response.json())
  .then(data => console.log(data));
```
