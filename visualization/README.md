# Visualization Components

This directory contains visualization dashboards and web UI components.

## Grafana Dashboards

### Setup

1. Install Grafana:
```bash
# Ubuntu/Debian
sudo apt-get install -y grafana

# Start Grafana
sudo systemctl start grafana-server
```

2. Access Grafana at `http://localhost:3000` (default credentials: admin/admin)

3. Add InfluxDB data source:
   - Configuration → Data Sources → Add InfluxDB
   - URL: `http://localhost:8086`
   - Database: `sensor_data`
   - Configure authentication as needed

4. Import dashboard:
   - Create → Import → Upload `dashboard_config.json`

### Dashboard Features

- Real-time sensor data visualization
- Historical trends
- Plant health gauge
- Actuator status indicators
- Alert notifications

## Web UI

Simple web interface for system monitoring and manual control.

### Running the Web UI

```bash
cd visualization/web_ui
python app.py
```

Access at `http://localhost:8080`

### Features

- Live sensor readings
- Manual actuator control
- Growth prediction visualization
- System status monitoring
- Configuration management

## Custom Visualizations

Additional visualization scripts can be added to `custom/` directory.
