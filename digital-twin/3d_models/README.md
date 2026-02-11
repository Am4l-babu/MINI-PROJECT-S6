# Plant Growth Stages
# Placeholder for 3D models at different growth stages
# Models should be created in Blender and exported to .usd or .usdc format

# File naming convention:
# - plant_stage_0_seed.usd
# - plant_stage_1_sprout.usd
# - plant_stage_2_seedling.usd
# - plant_stage_3_vegetative.usd
# - plant_stage_4_mature.usd

# Model Guidelines:
# - Use realistic scale (1 unit = 1 cm)
# - Center origin at base of plant
# - Include proper materials and textures
# - Optimize polygon count for real-time rendering

README.md

## 3D Models Directory

This directory contains 3D assets for the digital twin visualization.

### Required Models

1. **Plant Models** (various growth stages)
   - `plant_stage_0_seed.usd`
   - `plant_stage_1_sprout.usd`
   - `plant_stage_2_seedling.usd`
   - `plant_stage_3_vegetative.usd`
   - `plant_stage_4_mature.usd`

2. **Environment Models**
   - `farming_tray.usd` - Hydroponic tray or soil bed
   - `grow_light.usd` - LED lighting fixture
   - `water_reservoir.usd` - Water tank
   - `irrigation_system.usd` - Pipes and nozzles

3. **Sensor Models** (optional, for visualization)
   - `dht22_sensor.usd`
   - `soil_moisture_sensor.usd`
   - `light_sensor.usd`

### Creating Models in Blender

1. Model the object with attention to scale
2. Apply materials and UV textures
3. File → Export → Universal Scene Description (.usd)
4. Save in this directory

### Model Standards

- **Format**: USD (.usd or .usdc)
- **Units**: Centimeters
- **Up Axis**: Y-up
- **Polygon Budget**: < 10k triangles per model
- **Materials**: PBR workflow (Metallic/Roughness)
