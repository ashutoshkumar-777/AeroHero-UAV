
#ifndef ULTRASONIC_SENSOR_H
#define ULTRASONIC_SENSOR_H

#include <Arduino.h>
#include "../configuration/sensor_data.h"
#include "../configuration/sensor_config.h"

class UltrasonicSensor {
public:
    bool begin();

    bool read(UltrasonicData &data);

    bool isInitialized() const;

private:
    bool initialized = false;
};

#endif
