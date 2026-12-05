```cpp
/*
 * Project: AeroHero-UAV
 * File: sensor_data.h
 *
 * Purpose:
 * Common data structures for sensor readings.
 */

#ifndef SENSOR_DATA_H
#define SENSOR_DATA_H

#include <stdint.h>

// ======================================
// MPU6050 DATA
// ======================================

struct MPU6050Data {

  float accelerationX = 0.0f;
  float accelerationY = 0.0f;
  float accelerationZ = 0.0f;

  float gyroscopeX = 0.0f;
  float gyroscopeY = 0.0f;
  float gyroscopeZ = 0.0f;

  float temperature = 0.0f;

  bool valid = false;
};

// ======================================
// ULTRASONIC SENSOR DATA
// ======================================

struct UltrasonicData {

  float distanceCm = 0.0f;

  bool valid = false;
};

// ======================================
// COMPLETE SENSOR DATA
// ======================================

struct SensorData {

  MPU6050Data mpu6050;

  UltrasonicData ultrasonic;

  uint32_t timestampMs = 0;
};

#endif
```
