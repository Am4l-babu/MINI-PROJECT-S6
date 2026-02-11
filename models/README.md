# Predictive Models

This directory contains various AI/ML models for plant growth prediction and control optimization.

## Model Types

### 1. Growth Model
- **Purpose**: Predict plant height and biomass over time
- **Input**: Temperature, humidity, light, soil moisture, nutrients
- **Output**: Daily growth predictions, health index
- **Implementation**: `growth_model/growth_predictor.py`

### 2. State Model
- **Purpose**: Estimate current plant health state
- **Input**: Real-time sensor data
- **Output**: Health classification (healthy, warning, critical)
- **Implementation**: `state_model/health_classifier.py`

### 3. Control Model
- **Purpose**: Optimize actuator control decisions
- **Input**: Current conditions, target growth rate
- **Output**: Control actions (pump duration, light intensity, etc.)
- **Implementation**: `control_model/optimizer.py`

## Model Training

To train models with historical data:

```bash
cd models/growth_model
python train_model.py --data ../../data/sample_sensor_data/
```

## Model Files

Trained models are saved in:
- `growth_model/saved_models/`
- `state_model/saved_models/`
- `control_model/saved_models/`

Supported formats:
- Scikit-learn: `.pkl` (pickle)
- TensorFlow/Keras: `.h5`
- PyTorch: `.pt` or `.pth`

## Model Selection

Current implementation uses empirical mathematical models. For data-driven approaches:

1. **Linear Regression** - Simple baseline
2. **Random Forest** - Non-linear relationships
3. **Neural Networks** - Complex patterns (requires large dataset)
4. **LSTM** - Time-series predictions
