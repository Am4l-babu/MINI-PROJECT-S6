/**
 * Actuator Control Library
 *
 * Provides classes and functions for controlling relays and PWM outputs
 */

#ifndef ACTUATORS_H
#define ACTUATORS_H

#include <Arduino.h>
#include "config.h"

/**
 * Actuator State Structure
 */
struct ActuatorState {
    bool pump;
    bool fan;
    bool light;
    bool valve;
    int lightIntensity;  // 0-100%
};

/**
 * Actuator Controller Class
 * Manages all actuator outputs
 */
class ActuatorController {
private:
    ActuatorState state;
    unsigned long lastPumpActivation;

public:
    /**
     * Constructor
     */
    ActuatorController() {
        state.pump = false;
        state.fan = false;
        state.light = false;
        state.valve = false;
        state.lightIntensity = 0;
        lastPumpActivation = 0;
    }

    /**
     * Initialize all pins and actuators
     */
    void begin() {
        // Configure relay pins as outputs
        pinMode(PUMP_RELAY_PIN, OUTPUT);
        pinMode(FAN_RELAY_PIN, OUTPUT);
        pinMode(LIGHT_RELAY_PIN, OUTPUT);
        pinMode(VALVE_RELAY_PIN, OUTPUT);
        pinMode(LIGHT_PWM_PIN, OUTPUT);

        // Set all relays to OFF initially
        digitalWrite(PUMP_RELAY_PIN, RELAY_OFF);
        digitalWrite(FAN_RELAY_PIN, RELAY_OFF);
        digitalWrite(LIGHT_RELAY_PIN, RELAY_OFF);
        digitalWrite(VALVE_RELAY_PIN, RELAY_OFF);

        // Initialize PWM
        analogWriteFreq(PWM_FREQUENCY);
        analogWriteRange(PWM_RANGE);
        analogWrite(LIGHT_PWM_PIN, 0);

        Serial.println("✓ Actuators initialized");
    }

    /**
     * Control water pump
     * @param state true = ON, false = OFF
     * @return true if successful, false if safety limit prevents operation
     */
    bool setPump(bool newState) {
        // Safety check: minimum interval between activations
        if (newState && (millis() - lastPumpActivation < MIN_PUMP_INTERVAL)) {
            Serial.println("✗ Pump activation denied: minimum interval not met");
            return false;
        }

        if (newState) {
            lastPumpActivation = millis();
        }

        state.pump = newState;
        digitalWrite(PUMP_RELAY_PIN, newState ? RELAY_ON : RELAY_OFF);
        return true;
    }

    /**
     * Control ventilation fan
     * @param state true = ON, false = OFF
     */
    void setFan(bool newState) {
        state.fan = newState;
        digitalWrite(FAN_RELAY_PIN, newState ? RELAY_ON : RELAY_OFF);
    }

    /**
     * Control grow lights
     * @param state true = ON, false = OFF
     */
    void setLight(bool newState) {
        state.light = newState;
        digitalWrite(LIGHT_RELAY_PIN, newState ? RELAY_ON : RELAY_OFF);
    }

    /**
     * Control solenoid valve
     * @param state true = OPEN, false = CLOSED
     */
    void setValve(bool newState) {
        state.valve = newState;
        digitalWrite(VALVE_RELAY_PIN, newState ? RELAY_ON : RELAY_OFF);
    }

    /**
     * Set light intensity using PWM
     * @param intensity 0-100 (percentage)
     */
    void setLightIntensity(int intensity) {
        // Constrain to valid range
        intensity = constrain(intensity, 0, 100);
        state.lightIntensity = intensity;

        // Convert percentage to PWM value
        int pwmValue = map(intensity, 0, 100, 0, PWM_RANGE);
        analogWrite(LIGHT_PWM_PIN, pwmValue);
    }

    /**
     * Get current actuator states
     * @return ActuatorState structure
     */
    ActuatorState getState() {
        return state;
    }

    /**
     * Turn off all actuators
     */
    void allOff() {
        setPump(false);
        setFan(false);
        setLight(false);
        setValve(false);
        setLightIntensity(0);
        Serial.println("✓ All actuators deactivated");
    }

    /**
     * Test all relays (blink sequence)
     */
    void testAll() {
        #if ENABLE_RELAY_TEST
        Serial.println("Testing all relays...");

        // Test pump
        Serial.print("  Pump... ");
        digitalWrite(PUMP_RELAY_PIN, RELAY_ON);
        delay(RELAY_TEST_DURATION);
        digitalWrite(PUMP_RELAY_PIN, RELAY_OFF);
        Serial.println("✓");

        delay(200);

        // Test fan
        Serial.print("  Fan... ");
        digitalWrite(FAN_RELAY_PIN, RELAY_ON);
        delay(RELAY_TEST_DURATION);
        digitalWrite(FAN_RELAY_PIN, RELAY_OFF);
        Serial.println("✓");

        delay(200);

        // Test light
        Serial.print("  Light... ");
        digitalWrite(LIGHT_RELAY_PIN, RELAY_ON);
        delay(RELAY_TEST_DURATION);
        digitalWrite(LIGHT_RELAY_PIN, RELAY_OFF);
        Serial.println("✓");

        delay(200);

        // Test valve
        Serial.print("  Valve... ");
        digitalWrite(VALVE_RELAY_PIN, RELAY_ON);
        delay(RELAY_TEST_DURATION);
        digitalWrite(VALVE_RELAY_PIN, RELAY_OFF);
        Serial.println("✓");

        delay(200);

        // Test PWM
        Serial.print("  PWM Dimming... ");
        for (int i = 0; i <= 100; i += 25) {
            setLightIntensity(i);
            delay(100);
        }
        setLightIntensity(0);
        Serial.println("✓");

        Serial.println("Relay test complete!");
        #endif
    }

    /**
     * Safety check: ensure pump doesn't run too long
     * Call this in loop() to enforce maximum run time
     * @param maxDuration Maximum run time in milliseconds
     */
    void enforcePumpSafetyLimit(unsigned long maxDuration = MAX_PUMP_DURATION) {
        if (state.pump && (millis() - lastPumpActivation > maxDuration)) {
            Serial.println("⚠ Safety limit: Pump ran too long, forcing OFF");
            setPump(false);
        }
    }
};

#endif // ACTUATORS_H
