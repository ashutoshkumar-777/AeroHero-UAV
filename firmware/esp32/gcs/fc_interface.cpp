#include "fc_interface.h"

bool FlightControllerInterface::begin() {
    // No FC model or protocol has been finalized. Keep control locked.
    configured = false;
    return false;
}

bool FlightControllerInterface::isConfigured() const {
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

const char *FlightControllerInterface::status() const {
    return configured ? "CONFIGURED" : "NOT_CONFIGURED_CONTROL_LOCKED";
}
