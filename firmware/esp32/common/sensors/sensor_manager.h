
#ifndef SENSOR_MANAGER_H
#define SENSOR_MANAGER_H

#include "../configuration/sensor_data.h"
#include "mpu6050_sensor.h"
#include "ultrasonic_sensor.h"

class SensorManager {
public:
    bool begin();

    bool readAll(SensorData &data);

    bool isInitialized() const;

private:
    MPU6050Sensor mpu6050;
    UltrasonicSensor ultrasonic;

    bool initialized = false;
};

#endif
