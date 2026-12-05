```cpp
/*
 * Project: AeroHero-UAV
 * File: sensor_config.h
 *
 * Purpose:
 * Centralized hardware and sensor configuration.
 */

#ifndef SENSOR_CONFIG_H
#define SENSOR_CONFIG_H

// ======================================
// ESP32 I2C CONFIGURATION
// ======================================

#define I2C_SDA_PIN 21
#define I2C_SCL_PIN 22

// ======================================
// ULTRASONIC SENSOR CONFIGURATION
// ======================================

#define ULTRASONIC_TRIG_PIN 5
#define ULTRASONIC_ECHO_PIN 18

#define ULTRASONIC_TIMEOUT_US 30000UL

#define SOUND_SPEED_CM_PER_US 0.0343f

// ======================================
// MPU6050 CONFIGURATION
// ======================================

#define MPU6050_I2C_ADDRESS 0x68

#define MPU6050_ACCEL_RANGE 8
#define MPU6050_GYRO_RANGE 500

// ======================================
// SENSOR READING CONFIGURATION
// ======================================

#define SENSOR_UPDATE_INTERVAL_MS 300

// ======================================
// SERIAL CONFIGURATION
// ======================================

#define SERIAL_BAUD_RATE 115200

#endif
```
