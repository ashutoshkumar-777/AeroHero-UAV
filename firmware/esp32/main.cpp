
#include <Arduino.h>
#include <stdio.h>

#include "common/configuration/sensor_config.h"
#include "common/configuration/sensor_data.h"

#include "common/sensors/sensor_manager.h"
#include "common/diagnostics/sensor_diagnostics.h"
#include "common/logging/logger.h"

SensorManager sensorManager;
SensorDiagnostics diagnostics;

SensorData sensorData;

unsigned long lastSensorUpdate = 0;

void setup() {
    Logger::begin(SERIAL_BAUD_RATE);

    Logger::info("AeroHero-UAV ESP32 firmware starting");
    Logger::info("Initializing sensor system...");

    if (!sensorManager.begin()) {
        Logger::error("One or more sensors failed to initialize");
    } else {
        Logger::info("All sensors initialized successfully");
    }
}

void loop() {
    unsigned long currentTime = millis();

    if (currentTime - lastSensorUpdate >= SENSOR_UPDATE_INTERVAL_MS) {
        lastSensorUpdate = currentTime;

        bool readSuccess = sensorManager.readAll(sensorData);

        // Record the time of this sensor update.
        sensorData.timestampMs = currentTime;

        diagnostics.update(sensorData);

        if (readSuccess) {
            Logger::info("All sensor readings updated successfully");
        } else {
            Logger::warning("One or more sensor readings failed");
        }

        // Print MPU6050 data only when its reading is valid.
        if (sensorData.mpu6050.valid) {
            char mpuMessage[180];

            snprintf(
                mpuMessage,
                sizeof(mpuMessage),
                "MPU6050 | Accel: X=%.2f Y=%.2f Z=%.2f | Gyro: X=%.2f Y=%.2f Z=%.2f | Temp=%.2f C",
                sensorData.mpu6050.accelerationX,
                sensorData.mpu6050.accelerationY,
                sensorData.mpu6050.accelerationZ,
                sensorData.mpu6050.gyroscopeX,
                sensorData.mpu6050.gyroscopeY,
                sensorData.mpu6050.gyroscopeZ,
                sensorData.mpu6050.temperature
            );

            Logger::info(mpuMessage);
        } else {
            Logger::warning("MPU6050 reading is invalid");
        }

        // Print ultrasonic data only when its reading is valid.
        if (sensorData.ultrasonic.valid) {
            char ultrasonicMessage[80];

            snprintf(
                ultrasonicMessage,
                sizeof(ultrasonicMessage),
                "Ultrasonic | Distance: %.2f cm",
                sensorData.ultrasonic.distanceCm
            );

            Logger::info(ultrasonicMessage);
        } else {
            Logger::warning("Ultrasonic reading is invalid");
        }

        // Check overall sensor health.
        SensorHealth health = diagnostics.getHealth();

        if (!health.systemHealthy) {
            Logger::warning("Sensor system health check failed");
        }
    }
}
