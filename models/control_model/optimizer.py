"""
Control Optimizer
Determines optimal actuator control based on current conditions and targets
"""

import numpy as np
from loguru import logger


class ControlOptimizer:
    def __init__(self):
        # Control parameters
        self.targets = {
            'temperature': 25.0,
            'humidity': 65.0,
            'soil_moisture': 55.0,
            'light_hours': 16.0
        }

        # Control constraints
        self.constraints = {
            'pump_min_interval': 1800,  # seconds (30 minutes)
            'pump_max_duration': 120,   # seconds
            'fan_change_interval': 300, # seconds (5 minutes)
            'light_min_on': 14,         # hours
            'light_max_on': 18          # hours
        }

        logger.info("Control Optimizer initialized")

    def optimize_control(self, current_conditions, state_history=None):
        """
        Determine optimal control actions

        Args:
            current_conditions: Current sensor readings
            state_history: Recent history of states (optional)

        Returns:
            Dictionary with control recommendations
        """
        try:
            actions = {
                'pump': None,
                'fan': None,
                'light': None,
                'priority': []
            }

            # Soil moisture control
            moisture = current_conditions.get('soil_moisture', 50)
            moisture_action = self.optimize_irrigation(moisture)
            if moisture_action:
                actions['pump'] = moisture_action
                actions['priority'].append('irrigation')

            # Temperature control
            temperature = current_conditions.get('temperature', 25)
            fan_action = self.optimize_ventilation(temperature)
            if fan_action:
                actions['fan'] = fan_action
                actions['priority'].append('ventilation')

            # Light control
            light_action = self.optimize_lighting(current_conditions)
            if light_action:
                actions['light'] = light_action
                actions['priority'].append('lighting')

            logger.info(f"Control optimization complete: {actions['priority']}")
            return actions

        except Exception as e:
            logger.error(f"Error in control optimization: {e}")
            return None

    def optimize_irrigation(self, current_moisture):
        """Optimize irrigation control"""
        target = self.targets['soil_moisture']
        tolerance = 5.0

        if current_moisture < target - tolerance:
            # Calculate pump duration based on moisture deficit
            deficit = target - current_moisture
            duration = min(int(deficit * 2), self.constraints['pump_max_duration'])

            return {
                'action': 'activate',
                'duration': duration,
                'reason': f"Moisture deficit: {deficit:.1f}%"
            }
        elif current_moisture > target + tolerance:
            return {
                'action': 'deactivate',
                'reason': f"Moisture surplus: {current_moisture - target:.1f}%"
            }

        return None

    def optimize_ventilation(self, current_temp):
        """Optimize fan control based on temperature"""
        target = self.targets['temperature']
        tolerance = 2.0

        if current_temp > target + tolerance:
            return {
                'action': 'activate',
                'reason': f"Temperature high: {current_temp:.1f}°C"
            }
        elif current_temp < target - tolerance:
            return {
                'action': 'deactivate',
                'reason': f"Temperature low: {current_temp:.1f}°C"
            }

        return None

    def optimize_lighting(self, current_conditions):
        """Optimize grow light control"""
        # Simple time-based control (can be enhanced with DLI calculation)
        from datetime import datetime

        current_hour = datetime.now().hour

        # Default photoperiod: 6 AM to 10 PM (16 hours)
        if 6 <= current_hour < 22:
            return {
                'action': 'on',
                'intensity': 80,  # 80% intensity
                'reason': 'Photoperiod active'
            }
        else:
            return {
                'action': 'off',
                'reason': 'Dark period'
            }

    def calculate_pid_control(self, setpoint, current_value, kp=1.0, ki=0.1, kd=0.05):
        """
        PID controller for precise control
        (Future enhancement for more advanced control)

        Args:
            setpoint: Target value
            current_value: Current measured value
            kp, ki, kd: PID gains

        Returns:
            Control output
        """
        error = setpoint - current_value

        # Simplified PID (would need integral and derivative history)
        output = kp * error

        return output

    def set_targets(self, new_targets):
        """Update control targets"""
        self.targets.update(new_targets)
        logger.info(f"Targets updated: {self.targets}")


if __name__ == "__main__":
    # Test the optimizer
    optimizer = ControlOptimizer()

    sample_conditions = {
        'temperature': 28.0,
        'humidity': 60.0,
        'soil_moisture': 40.0,
        'light': 500.0
    }

    actions = optimizer.optimize_control(sample_conditions)
    print(actions)
