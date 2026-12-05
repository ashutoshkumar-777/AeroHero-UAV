
#ifndef SENSOR_DIAGNOSTICS_H
#define SENSOR_DIAGNOSTICS_H

#include <Arduino.h>
#include "../configuration/sensor_data.h"

struct SensorHealth {
    bool mpu6050Healthy = false;
    bool ultrasonicHealthy = false;
    bool systemHealthy = false;

    unsigned long mpu6050Failures = 0;
    unsigned long ultrasonicFailures = 0;
};

class SensorDiagnostics {
public:
    void update(const SensorData &data);

    SensorHealth getHealth() const;

    void reset();

private:
    SensorHealth health;
};

#endif
