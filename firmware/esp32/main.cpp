#include <Arduino.h>
#include <stdio.h>
#include <WiFi.h>

#include "common/configuration/sensor_config.h"
#include "common/configuration/sensor_data.h"
#include "common/sensors/sensor_manager.h"
#include "common/diagnostics/sensor_diagnostics.h"
#include "common/logging/logger.h"
#include "gcs/gcs_server.h"

SensorManager sensorManager;
SensorDiagnostics diagnostics;
SensorData sensorData;
GcsServer gcsServer;

uint32_t lastSensorUpdate = 0;

void setup() {
    Logger::begin(SERIAL_BAUD_RATE);

    Logger::info("AeroHero-UAV ESP32 firmware starting");
    Logger::info("Initializing external sensor system...");

    if (!sensorManager.begin()) {
        Logger::warning("One or more external sensors failed to initialize");
    } else {
        Logger::info("External sensors initialized successfully");
    }

    Logger::info("Starting smartphone Web GCS access point...");
    if (gcsServer.begin()) {
        String ipAddress = WiFi.softAPIP().toString();
        Logger::info("Web GCS access point started");
        Logger::info(ipAddress.c_str());
        Logger::info("Connect phone to AeroHero-GCS and open http://192.168.4.1");
    } else {
        Logger::error("Web GCS access point failed to start");
    }

    Logger::warning("Flight-control commands are locked until FC hardware and protocol are verified");
}

void loop() {
    gcsServer.loop();

    const uint32_t currentTime = millis();
    if ((uint32_t)(currentTime - lastSensorUpdate) >= SENSOR_UPDATE_INTERVAL_MS) {
        lastSensorUpdate = currentTime;

        const bool readSuccess = sensorManager.readAll(sensorData);
        sensorData.timestampMs = currentTime;
        diagnostics.update(sensorData);

        if (!readSuccess) {
            Logger::warning("One or more external sensor readings failed");
        }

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
        }

        if (sensorData.ultrasonic.valid) {
            char ultrasonicMessage[80];
            snprintf(
                ultrasonicMessage,
                sizeof(ultrasonicMessage),
                "Ultrasonic | Distance: %.2f cm",
                sensorData.ultrasonic.distanceCm
            );
            Logger::info(ultrasonicMessage);
        }

        if (!diagnostics.getHealth().systemHealthy) {
            Logger::warning("External sensor system health check failed");
        }

        gcsServer.updateTelemetry(sensorData, diagnostics.getHealth());
    }
}
