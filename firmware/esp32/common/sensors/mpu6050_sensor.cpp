
#include "mpu6050_sensor.h"

bool MPU6050Sensor::begin() {
    // Initialize I2C using configured ESP32 pins.
    Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

    // Initialize MPU6050.
    if (!mpu.begin(MPU6050_I2C_ADDRESS, &Wire)) {
        initialized = false;
        return false;
    }

    // Configure accelerometer range.
#if MPU6050_ACCEL_RANGE == 2
    mpu.setAccelerometerRange(MPU6050_RANGE_2_G);
#elif MPU6050_ACCEL_RANGE == 4
    mpu.setAccelerometerRange(MPU6050_RANGE_4_G);
#elif MPU6050_ACCEL_RANGE == 8
    mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
#elif MPU6050_ACCEL_RANGE == 16
    mpu.setAccelerometerRange(MPU6050_RANGE_16_G);
#else
#error "Unsupported MPU6050 accelerometer range"
#endif

    // Configure gyroscope range.
#if MPU6050_GYRO_RANGE == 250
    mpu.setGyroRange(MPU6050_RANGE_250_DEG);
#elif MPU6050_GYRO_RANGE == 500
    mpu.setGyroRange(MPU6050_RANGE_500_DEG);
#elif MPU6050_GYRO_RANGE == 1000
    mpu.setGyroRange(MPU6050_RANGE_1000_DEG);
#elif MPU6050_GYRO_RANGE == 2000
    mpu.setGyroRange(MPU6050_RANGE_2000_DEG);
#else
#error "Unsupported MPU6050 gyroscope range"
#endif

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

    mpu.getEvent(&accel, &gyro, &temp);

    data.accelerationX = accel.acceleration.x;
    data.accelerationY = accel.acceleration.y;
    data.accelerationZ = accel.acceleration.z;

    data.gyroscopeX = gyro.gyro.x;
    data.gyroscopeY = gyro.gyro.y;
    data.gyroscopeZ = gyro.gyro.z;

    data.temperature = temp.temperature;

    data.valid = true;
    return true;
}

bool MPU6050Sensor::isInitialized() const {
    return initialized;
}
