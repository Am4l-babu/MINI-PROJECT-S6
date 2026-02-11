/**
 * Sensor Helper Functions and Classes
 *
 * Provides utility classes for sensor data processing
 */

#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>

/**
 * Moving Average Filter Class
 * Smooths sensor readings by averaging over a window
 */
class SensorFilter {
private:
    float* buffer;
    int bufferSize;
    int index;
    int count;
    float sum;

public:
    /**
     * Constructor
     * @param size Window size for moving average
     */
    SensorFilter(int size) {
        bufferSize = size;
        buffer = new float[size];
        index = 0;
        count = 0;
        sum = 0.0;

        // Initialize buffer
        for (int i = 0; i < size; i++) {
            buffer[i] = 0.0;
        }
    }

    /**
     * Destructor
     */
    ~SensorFilter() {
        delete[] buffer;
    }

    /**
     * Add new value and get filtered result
     * @param value New sensor reading
     * @return Filtered value (moving average)
     */
    float addValue(float value) {
        // Subtract old value from sum
        sum -= buffer[index];

        // Add new value
        buffer[index] = value;
        sum += value;

        // Move to next position
        index = (index + 1) % bufferSize;

        // Track how many values we have
        if (count < bufferSize) {
            count++;
        }

        // Return average
        return sum / count;
    }

    /**
     * Get current filtered value without adding new data
     * @return Current moving average
     */
    float getValue() {
        if (count == 0) return 0.0;
        return sum / count;
    }

    /**
     * Reset the filter
     */
    void reset() {
        index = 0;
        count = 0;
        sum = 0.0;
        for (int i = 0; i < bufferSize; i++) {
            buffer[i] = 0.0;
        }
    }
};

/**
 * Calibration Helper
 * Stores and applies sensor calibration
 */
class SensorCalibration {
private:
    float minRaw;
    float maxRaw;
    float minScaled;
    float maxScaled;

public:
    SensorCalibration(float minR, float maxR, float minS, float maxS) {
        minRaw = minR;
        maxRaw = maxR;
        minScaled = minS;
        maxScaled = maxS;
    }

    /**
     * Convert raw value to scaled value
     * @param raw Raw sensor reading
     * @return Scaled value
     */
    float scale(float raw) {
        // Linear interpolation
        float range = maxRaw - minRaw;
        if (range == 0) return minScaled;

        float normalized = (raw - minRaw) / range;
        float scaled = minScaled + normalized * (maxScaled - minScaled);

        // Constrain to bounds
        scaled = constrain(scaled, min(minScaled, maxScaled), max(minScaled, maxScaled));

        return scaled;
    }
};

/**
 * Utility Functions
 */

/**
 * Calculate dewpoint from temperature and humidity
 * @param temperature Temperature in Celsius
 * @param humidity Relative humidity in percent
 * @return Dewpoint in Celsius
 */
inline float calculateDewpoint(float temperature, float humidity) {
    float a = 17.27;
    float b = 237.7;
    float alpha = ((a * temperature) / (b + temperature)) + log(humidity / 100.0);
    float dewpoint = (b * alpha) / (a - alpha);
    return dewpoint;
}

/**
 * Calculate Vapor Pressure Deficit (VPD)
 * @param temperature Temperature in Celsius
 * @param humidity Relative humidity in percent
 * @return VPD in kPa
 */
inline float calculateVPD(float temperature, float humidity) {
    // Saturation vapor pressure (kPa)
    float svp = 0.6108 * exp((17.27 * temperature) / (temperature + 237.3));

    // Actual vapor pressure
    float avp = svp * (humidity / 100.0);

    // VPD
    float vpd = svp - avp;

    return vpd;
}

/**
 * Check if sensor reading is valid
 * @param value Sensor reading
 * @param min Minimum valid value
 * @param max Maximum valid value
 * @return true if valid
 */
inline bool isValidReading(float value, float min, float max) {
    return (!isnan(value) && !isinf(value) && value >= min && value <= max);
}

#endif // SENSORS_H
