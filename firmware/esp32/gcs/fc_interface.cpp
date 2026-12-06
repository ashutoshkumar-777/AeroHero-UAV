#include "fc_interface.h"
#include "gcs_config.h"

bool FlightControllerInterface::begin() {
    // ArduPilot Copter is selected, but the exact board, UART configuration,
    // MAVLink identity and failsafe setup are not verified. Control stays locked.
    configured = false;
    telemetryLinkReady = false;

#if AEROHERO_ENABLE_FC_MAVLINK_TELEMETRY
    telemetryLinkReady = mavlinkTelemetry.begin(
        Serial2,
        GCS_FC_UART_RX_PIN,
        GCS_FC_UART_TX_PIN,
        GCS_FC_UART_BAUD,
        GCS_FC_SYSTEM_ID
    );
#endif

    return telemetryLinkReady;
}

bool FlightControllerInterface::isConfigured() const {
    // Telemetry reception never unlocks pilot command forwarding.
    return configured;
}

bool FlightControllerInterface::forwardPilotInput(const PilotInput &input) {
    (void)input;
    return false;
}

bool FlightControllerInterface::requestArm() {
    return false;
}

bool FlightControllerInterface::requestDisarm() {
    return false;
}

void FlightControllerInterface::pollTelemetry() {
    if (telemetryLinkReady) {
        mavlinkTelemetry.poll();
    }
}

bool FlightControllerInterface::telemetryConnected() const {
    return telemetryLinkReady && mavlinkTelemetry.isConnected();
}

const ArduPilotTelemetry &FlightControllerInterface::telemetry() const {
    return mavlinkTelemetry.data();
}

const char *FlightControllerInterface::status() const {
    return telemetryConnected()
        ? "TELEMETRY_ONLY_CONTROL_LOCKED"
        : "NOT_CONFIGURED_CONTROL_LOCKED";
}
