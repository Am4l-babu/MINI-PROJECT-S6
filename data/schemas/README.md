# Data Schemas

## InfluxDB Schema

### Measurement: environment

**Tags:**
- `device_id`: Device identifier (e.g., "ESP32-SENSOR-01")

**Fields:**
- `temperature`: Temperature in Celsius (float)
- `humidity`: Relative humidity in percentage (float)
- `soil_moisture`: Soil moisture percentage (float)
- `light`: Light intensity in lux (float)
- `ph`: pH value (float)
- `ec`: Electrical conductivity in μS/cm (float)

**Timestamp:** Nanosecond precision

---

## MQTT Message Schema

### Topic: sensors/data

```json
{
  "device_id": "string",
  "timestamp": "integer (milliseconds)",
  "temperature": "float",
  "humidity": "float",
  "soil_moisture": "float",
  "light": "float",
  "ph": "float",
  "ec": "float"
}
```

### Topic: actuators/control

```json
{
  "pump": "string ('on' or 'off')",
  "duration": "integer (milliseconds, optional)",
  "fan": "string ('on' or 'off')",
  "light": "string ('on' or 'off')",
  "light_intensity": "integer (0-100, optional)",
  "valve": "string ('on' or 'off')"
}
```

### Topic: actuators/status

```json
{
  "device_id": "string",
  "timestamp": "integer (milliseconds)",
  "pump": "boolean",
  "fan": "boolean",
  "light": "boolean",
  "valve": "boolean",
  "light_intensity": "integer (0-100)"
}
```

---

## SQLite Schema (Fog Layer)

### Table: sensor_data

```sql
CREATE TABLE sensor_data (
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
);
```

### Table: actuator_status

```sql
CREATE TABLE actuator_status (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    timestamp TEXT NOT NULL,
    device_id TEXT,
    pump INTEGER,
    fan INTEGER,
    light INTEGER,
    valve INTEGER,
    light_intensity INTEGER
);
```

---

## API Response Schema

### GET /api/sensors/latest

```json
{
  "status": "string",
  "data": {
    "temperature": "float",
    "humidity": "float",
    "soil_moisture": "float",
    "light": "float",
    "ph": "float",
    "ec": "float"
  }
}
```

### POST /api/growth/predict

**Request:**
```json
{
  "temperature": "float",
  "humidity": "float",
  "light": "float",
  "soil_moisture": "float",
  "days": "integer"
}
```

**Response:**
```json
{
  "status": "string",
  "prediction": {
    "health_index": "float (0-100)",
    "growth_rate": "float",
    "daily_predictions": [
      {
        "day": "integer",
        "growth_increment": "float (cm)",
        "cumulative_growth": "float (cm)"
      }
    ],
    "total_predicted_growth": "float (cm)"
  }
}
```
