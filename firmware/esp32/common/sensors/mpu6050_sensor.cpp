
#include "mpu6050_sensor.h"

bool MPU6050Sensor::begin() {
    // Initialize I2C using the configured ESP32 pins.
    Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

    // Initialize the MPU6050.
    if (!mpu.begin(MPU6050_I2C_ADDRESS, &Wire)) {
        initialized = false;
        return false;
    }

    // Configure sensor measurement ranges.
    mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
    mpu.setGyroRange(MPU6050_RANGE_500_DEG);
    mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

    initialized = true;
    return true;
}

bool MPU6050Sensor::read(MPU6050Data &data) {
    if (!initialized) {
        data.valid = false;
        return false;
    }

    sensors_event_t accel;
    sensors_event_t gyro;
    sensors_event_t temp;

    // Read accelerometer, gyroscope and temperature.
    mpu.getEvent(&accel, &gyro, &temp);

    data.accelX = accel.acceleration.x;
    data.accelY = accel.acceleration.y;
    data.accelZ = accel.acceleration.z;

    data.gyroX = gyro.gyro.x;
    data.gyroY = gyro.gyro.y;
    data.gyroZ = gyro.gyro.z;

    data.temperature = temp.temperature;

    data.valid = true;
    return true;
}

bool MPU6050Sensor::isInitialized() const {
    return initialized;
}
