#include "ardupilot_mavlink.h"

bool ArduPilotMavlinkTelemetry::begin(
    HardwareSerial &serial,
    int8_t rxPin,
    int8_t txPin,
    uint32_t baudRate,
    uint8_t expectedSystemIdValue
) {
    // Pin numbers are intentionally not selected until the FC/ESP32 wiring is verified.
    if (rxPin < 0 || txPin < 0 || baudRate < 9600 || expectedSystemIdValue == 0) {
        started = false;
        serialPort = nullptr;
        return false;
    }

    serialPort = &serial;
    expectedSystemId = expectedSystemIdValue;
    serialPort->begin(baudRate, SERIAL_8N1, rxPin, txPin);
    started = true;
    return true;
}

void ArduPilotMavlinkTelemetry::poll() {
    if (!started || serialPort == nullptr) {
        return;
    }

    while (serialPort->available() > 0) {
        const uint8_t byteValue = static_cast<uint8_t>(serialPort->read());
        if (mavlink_parse_char(MAVLINK_COMM_0, byteValue, &incomingMessage, &parserStatus)) {
            handleMessage(incomingMessage);
        }
    }
}

void ArduPilotMavlinkTelemetry::handleMessage(const mavlink_message_t &message) {
    // Ignore messages from every system except the configured flight-controller system.
    if (message.sysid != expectedSystemId) {
        return;
    }

    const uint32_t now = millis();
    switch (message.msgid) {
        case MAVLINK_MSG_ID_HEARTBEAT: {
            mavlink_heartbeat_t heartbeat{};
            mavlink_msg_heartbeat_decode(&message, &heartbeat);
            latest.heartbeatValid = true;
            latest.heartbeatReceivedMs = now;
            latest.vehicleType = heartbeat.type;
            latest.autopilotType = heartbeat.autopilot;
            latest.systemStatus = heartbeat.system_status;
            latest.customMode = heartbeat.custom_mode;
            break;
        }

        case MAVLINK_MSG_ID_ATTITUDE: {
            mavlink_attitude_t attitude{};
            mavlink_msg_attitude_decode(&message, &attitude);
            latest.attitudeValid = true;
            latest.attitudeReceivedMs = now;
            latest.rollRad = attitude.roll;
            latest.pitchRad = attitude.pitch;
            latest.yawRad = attitude.yaw;
            break;
        }

        case MAVLINK_MSG_ID_SYS_STATUS: {
            mavlink_sys_status_t status{};
            mavlink_msg_sys_status_decode(&message, &status);
            if (status.voltage_battery != UINT16_MAX) {
                latest.batteryValid = true;
                latest.batteryReceivedMs = now;
                latest.batteryVoltageV = static_cast<float>(status.voltage_battery) / 1000.0f;
                latest.batteryCurrentA =
                    status.current_battery < 0
                        ? -1.0f
                        : static_cast<float>(status.current_battery) / 100.0f;
                latest.batteryRemainingPercent = status.battery_remaining;
            }
            break;
        }

        case MAVLINK_MSG_ID_BATTERY_STATUS: {
            mavlink_battery_status_t battery{};
            mavlink_msg_battery_status_decode(&message, &battery);
            if (battery.id == 0) {
                uint32_t totalMilliVolts = 0;
                for (size_t i = 0; i < 10; ++i) {
                    if (battery.voltages[i] == UINT16_MAX) {
                        break;
                    }
                    totalMilliVolts += battery.voltages[i];
                }
                if (totalMilliVolts > 0) {
                    latest.batteryVoltageV = static_cast<float>(totalMilliVolts) / 1000.0f;
                }
                latest.batteryCurrentA =
                    battery.current_battery < 0
                        ? -1.0f
                        : static_cast<float>(battery.current_battery) / 100.0f;
                latest.batteryRemainingPercent = battery.battery_remaining;
                latest.batteryValid = totalMilliVolts > 0 ||
                    battery.current_battery >= 0 || battery.battery_remaining >= 0;
                latest.batteryReceivedMs = now;
            }
            break;
        }

        case MAVLINK_MSG_ID_GLOBAL_POSITION_INT: {
            mavlink_global_position_int_t position{};
            mavlink_msg_global_position_int_decode(&message, &position);
            if (position.lat != INT32_MAX && position.lon != INT32_MAX) {
                latest.positionValid = true;
                latest.positionReceivedMs = now;
                latest.latitudeDeg = static_cast<double>(position.lat) / 10000000.0;
                latest.longitudeDeg = static_cast<double>(position.lon) / 10000000.0;
                latest.relativeAltitudeM = static_cast<float>(position.relative_alt) / 1000.0f;
                latest.velocityNorthMps = static_cast<float>(position.vx) / 100.0f;
                latest.velocityEastMps = static_cast<float>(position.vy) / 100.0f;
                latest.velocityDownMps = static_cast<float>(position.vz) / 100.0f;
                latest.headingDeg =
                    position.hdg == UINT16_MAX
                        ? -1.0f
                        : static_cast<float>(position.hdg) / 100.0f;
            }
            break;
        }

        default:
            break;
    }
}

bool ArduPilotMavlinkTelemetry::isConnected(uint32_t timeoutMs) const {
    return latest.heartbeatValid &&
        (static_cast<uint32_t>(millis() - latest.heartbeatReceivedMs) <= timeoutMs);
}

const ArduPilotTelemetry &ArduPilotMavlinkTelemetry::data() const {
    return latest;
}
