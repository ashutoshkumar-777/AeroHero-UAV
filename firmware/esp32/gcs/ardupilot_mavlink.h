#ifndef AEROHERO_ARDUPILOT_MAVLINK_H
#define AEROHERO_ARDUPILOT_MAVLINK_H

#include <Arduino.h>
#include <HardwareSerial.h>
#include <mavlink.h>

// Receive-only telemetry snapshot. This module never transmits MAVLink packets.
struct ArduPilotTelemetry {
    bool heartbeatValid = false;
    uint32_t heartbeatReceivedMs = 0;
    uint8_t vehicleType = 0;
    uint8_t autopilotType = 0;
    uint8_t systemStatus = 0;
    uint32_t customMode = 0;

    bool attitudeValid = false;
    uint32_t attitudeReceivedMs = 0;
    float rollRad = 0.0f;
    float pitchRad = 0.0f;
    float yawRad = 0.0f;

    bool batteryValid = false;
    uint32_t batteryReceivedMs = 0;
    float batteryVoltageV = 0.0f;
    float batteryCurrentA = 0.0f;
    int8_t batteryRemainingPercent = -1;

    bool positionValid = false;
    uint32_t positionReceivedMs = 0;
    double latitudeDeg = 0.0;
    double longitudeDeg = 0.0;
    float relativeAltitudeM = 0.0f;
    float velocityNorthMps = 0.0f;
    float velocityEastMps = 0.0f;
    float velocityDownMps = 0.0f;
    float headingDeg = 0.0f;
};

class ArduPilotMavlinkTelemetry {
public:
    bool begin(
        HardwareSerial &serial,
        int8_t rxPin,
        int8_t txPin,
        uint32_t baudRate,
        uint8_t expectedSystemId
    );
    void poll();
    bool isConnected(uint32_t timeoutMs = 3000UL) const;
    const ArduPilotTelemetry &data() const;

private:
    HardwareSerial *serialPort = nullptr;
    uint8_t expectedSystemId = 1;
    bool started = false;
    mavlink_message_t incomingMessage{};
    mavlink_status_t parserStatus{};
    ArduPilotTelemetry latest{};

    void handleMessage(const mavlink_message_t &message);
};

#endif
