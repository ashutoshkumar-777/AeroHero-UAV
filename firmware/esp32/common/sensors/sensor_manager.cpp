
#include "sensor_manager.h"

bool SensorManager::begin() {
    bool mpuReady = mpu6050.begin();
    bool ultrasonicReady = ultrasonic.begin();

    initialized = mpuReady && ultrasonicReady;

    return initialized;
}

bool SensorManager::readAll(SensorData &data) {
    if (!initialized) {
        data.mpu6050.valid = false;
        data.ultrasonic.valid = false;
        return false;
    }

    bool mpuReadSuccess = mpu6050.read(data.mpu6050);
    bool ultrasonicReadSuccess = ultrasonic.read(data.ultrasonic);

    // Both sensor readings must succeed for a complete update.
    return mpuReadSuccess && ultrasonicReadSuccess;
}

bool SensorManager::isInitialized() const {
    return initialized;
}
