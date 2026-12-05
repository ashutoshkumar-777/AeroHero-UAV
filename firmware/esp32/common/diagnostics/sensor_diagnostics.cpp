
#include "sensor_diagnostics.h"

void SensorDiagnostics::update(const SensorData &data) {
    // Check MPU6050 reading validity.
    health.mpu6050Healthy = data.mpu6050.valid;

    if (!data.mpu6050.valid) {
        health.mpu6050Failures++;
    }

    // Check ultrasonic reading validity.
    health.ultrasonicHealthy = data.ultrasonic.valid;

    if (!data.ultrasonic.valid) {
        health.ultrasonicFailures++;
    }

    // Overall health requires both sensors to be healthy.
    health.systemHealthy =
        health.mpu6050Healthy &&
        health.ultrasonicHealthy;
}

SensorHealth SensorDiagnostics::getHealth() const {
    return health;
}

void SensorDiagnostics::reset() {
    health.mpu6050Healthy = false;
    health.ultrasonicHealthy = false;
    health.systemHealthy = false;

    health.mpu6050Failures = 0;
    health.ultrasonicFailures = 0;
}
