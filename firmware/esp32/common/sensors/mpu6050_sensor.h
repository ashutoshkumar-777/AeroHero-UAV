/*
 * Project: AeroHero-UAV
 * File: mpu6050_sensor.h
 *
 * Purpose:
 * Reusable MPU6050 sensor module interface.
 */

#ifndef MPU6050_SENSOR_H
#define MPU6050_SENSOR_H

#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

#include "../configuration/sensor_data.h"
#include "../configuration/sensor_config.h"

class MPU6050Sensor {

public:

    // Initialize the MPU6050
    bool begin();

    // Read and update sensor data
    bool read(MPU6050Data &data);

    // Check initialization status
    bool isInitialized() const;

private:

    Adafruit_MPU6050 mpu;

    bool initialized = false;
};

#endif
