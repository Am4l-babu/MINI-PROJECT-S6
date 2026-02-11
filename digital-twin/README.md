# Digital Twin Engine

## Overview

The Digital Twin Engine provides real-time 3D visualization and simulation of the micro-farming environment using NVIDIA Omniverse and Blender.

## Components

### 3D Models
- Plant models (various growth stages)
- Farming tray/bed
- Irrigation system components
- Lighting fixtures
- Environmental enclosure

### Simulation Scripts
- Real-time state synchronization
- Growth animation
- Environmental parameter visualization
- Predictive simulation

## NVIDIA Omniverse Integration

### Requirements
- NVIDIA Omniverse Kit 105.1 or later
- USD Python API
- RTX-capable GPU (recommended)

### Setup

1. Install NVIDIA Omniverse
2. Install USD Python bindings:
```bash
pip install usd-core
```

3. Configure connection to Nucleus server (optional for collaboration)

### Running the Digital Twin

```bash
python simulation/digital_twin_sync.py
```

## Blender Models

3D models created in Blender are exported to USD format for Omniverse compatibility.

### Exporting from Blender

1. Open model in Blender
2. File → Export → Universal Scene Description (.usd/.usdc)
3. Place in `3d_models/` directory

## Data Synchronization

The digital twin synchronizes with real sensor data via MQTT:

- Temperature → Environmental color coding
- Plant height → 3D model scaling
- Soil moisture → Soil visualization
- Light intensity → Lighting simulation

## Visualization Features

- Real-time environmental parameters overlay
- Health status color coding (green/yellow/red)
- Predicted growth trajectory animation
- Time-lapse simulation capability
