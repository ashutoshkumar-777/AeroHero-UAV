
#include "ultrasonic_sensor.h"

bool UltrasonicSensor::begin() {
    pinMode(ULTRASONIC_TRIG_PIN, OUTPUT);
    pinMode(ULTRASONIC_ECHO_PIN, INPUT);

    digitalWrite(ULTRASONIC_TRIG_PIN, LOW);

    initialized = true;
    return true;
}

bool UltrasonicSensor::read(UltrasonicData &data) {
    if (!initialized) {
        data.valid = false;
        return false;
    }

    // Send a 10-microsecond trigger pulse.
    digitalWrite(ULTRASONIC_TRIG_PIN, LOW);
    delayMicroseconds(2);

    digitalWrite(ULTRASONIC_TRIG_PIN, HIGH);
    delayMicroseconds(10);

    digitalWrite(ULTRASONIC_TRIG_PIN, LOW);

    // Measure the duration of the ECHO pulse.
    unsigned long duration = pulseIn(
        ULTRASONIC_ECHO_PIN,
        HIGH,
        ULTRASONIC_TIMEOUT_US
    );

    // No echo received within the timeout.
    if (duration == 0) {
        data.valid = false;
        data.distanceCm = -1.0f;
        return false;
    }

    // Convert echo duration into distance.
    data.distanceCm = (duration * SOUND_SPEED_CM_PER_US) / 2.0f;

    data.valid = true;
    return true;
}

bool UltrasonicSensor::isInitialized() const {
    return initialized;
}
