
#include "sensor_manager.h"

bool SensorManager::begin() {
    bool mpuReady = mpu6050.begin();
    bool ultrasonicReady = ultrasonic.begin();

    initialized = mpuReady && ultrasonicReady;

    return initialized;
}


bool SensorManager::readAll(SensorData &data) {

    // Read each sensor independently.
    // A failure in one sensor must not block the other.

    bool mpuReadSuccess = mpu6050.read(data.mpu6050);

    bool ultrasonicReadSuccess = ultrasonic.read(data.ultrasonic);

    // Return true only when both readings succeed.
    // Individual sensor data remains available when only one succeeds.
    return mpuReadSuccess && ultrasonicReadSuccess;
}


bool SensorManager::isInitialized() const {
    return initialized;
}
