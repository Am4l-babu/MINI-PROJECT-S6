# Sample Sensor Data

This directory contains sample sensor data files for testing and development.

## File Formats

### CSV Format

Example: `sensor_data_sample.csv`

```csv
timestamp,device_id,field,value
2026-02-11T10:00:00Z,ESP32-SENSOR-01,temperature,25.5
2026-02-11T10:00:00Z,ESP32-SENSOR-01,humidity,60.2
2026-02-11T10:00:00Z,ESP32-SENSOR-01,soil_moisture,45.5
```

### JSON Format

Example: `sensor_data_sample.json`

```json
[
  {
    "timestamp": "2026-02-11T10:00:00Z",
    "device_id": "ESP32-SENSOR-01",
    "temperature": 25.5,
    "humidity": 60.2,
    "soil_moisture": 45.5,
    "light": 450.0,
    "ph": 6.8,
    "ec": 1200.5
  }
]
```

## Generating Sample Data

Use the provided script to generate sample data:

```bash
python ../scripts/generate_sample_data.py --days 7 --output sample_data.csv
```

## Using Sample Data

### Import to InfluxDB

```bash
python ../scripts/data_migration.py import-csv --file sensor_data_sample.csv
```

### Test Analytics

```python
import pandas as pd

# Load sample data
df = pd.read_csv('sensor_data_sample.csv')

# Calculate statistics
print(df.groupby('field')['value'].describe())
```
