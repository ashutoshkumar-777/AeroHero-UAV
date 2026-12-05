
#include <Arduino.h>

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

        diagnostics.update(sensorData);

        if (readSuccess) {
            Logger::info("Sensor readings updated successfully");
        } else {
            Logger::warning("One or more sensor readings failed");
        }

        SensorHealth health = diagnostics.getHealth();

        if (!health.systemHealthy) {
            Logger::warning("Sensor system health check failed");
        }
    }
}
