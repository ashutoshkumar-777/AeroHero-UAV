#ifndef AEROHERO_FC_INTERFACE_H
#define AEROHERO_FC_INTERFACE_H

#include <Arduino.h>
#include "ardupilot_mavlink.h"

// Safe placeholder for the not-yet-selected flight-controller protocol.
// This adapter deliberately refuses all flight commands until a specific FC,
// firmware version, wiring, and supported control method are verified.
struct PilotInput {
    uint32_t sequence = 0;
    float roll = 0.0f;
    float pitch = 0.0f;
    float yaw = 0.0f;
    float throttle = 0.0f;
};

class FlightControllerInterface {
public:
    bool begin();
    bool isConfigured() const;

    // Returns false until a reviewed FC-specific implementation replaces this stub.
    bool forwardPilotInput(const PilotInput &input);
    bool requestArm();
    bool requestDisarm();

    void pollTelemetry();
    bool telemetryConnected() const;
    const ArduPilotTelemetry &telemetry() const;

    const char *status() const;

private:
    bool configured = false;
    bool telemetryLinkReady = false;
    ArduPilotMavlinkTelemetry mavlinkTelemetry;
};

#endif
