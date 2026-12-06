# ESP32 Firmware

## 1. Overview

This directory contains the firmware for the ESP32 companion system of AeroHero-UAV.

The ESP32 is responsible for external sensor acquisition, the planned smartphone Web Ground Control Station (Web GCS) communication, command validation, and telemetry bridging.

**The ESP32 is not the flight controller.** The dedicated flight controller (FC) remains responsible for onboard-IMU-based stabilization, arming checks, failsafe behavior, motor mixing, and motor outputs. The ESP32 must never directly drive the propulsion motors or replace these flight-critical functions.

The Web GCS control path and FC communication interface are planned and are not yet implemented or hardware-validated.

## 2. Firmware Objectives

- MPU6050 external sensor integration for experiments.
- Ultrasonic distance measurement for experiments.
- Combined sensor-data acquisition.
- Sensor calibration and filtering.
- Serial-based debugging and diagnostics.
- Wi-Fi connectivity for the smartphone Web GCS.
- WebSocket communication for pilot requests and telemetry.
- Command validation, freshness checks, and connection-state monitoring.
- Communication with a compatible flight controller after hardware, firmware, and protocol selection.
- Clear separation between sensor acquisition, GCS communication, and FC communication.

## 3. Firmware Architecture

The planned firmware responsibilities, command-validation rules, phone-link monitoring, flight-controller interface boundary, telemetry flow, and safety requirements are documented in [COMMUNICATION_ARCHITECTURE.md](COMMUNICATION_ARCHITECTURE.md).

This is a design specification. The Web GCS and FC communication modules are not yet implemented.

## 4. Planned Directory Structure

```text
firmware/
└── esp32/
    ├── README.md
    ├── COMMUNICATION_ARCHITECTURE.md
    ├── sensor-tests/
    │   ├── mpu6050-test/
    │   └── ultrasonic-test/
    ├── sensor-integration/
    │   └── combined-sensor-test/
    └── common/
        ├── configuration/
        ├── diagnostics/
        ├── logging/
        └── sensors/
```

Additional directories and files will be created as development progresses.

## 5. Development Environment

The primary firmware build environment for AeroHero-UAV is PlatformIO.

The project uses:

- PlatformIO Core / PlatformIO IDE
- Arduino framework for ESP32
- ESP32 DevKit development board (provisional target)
- C/C++
- Adafruit MPU6050 library
- Adafruit Unified Sensor library
- Adafruit BusIO library
- Serial Monitor for debugging

The root-level `platformio.ini` defines the build environment and dependencies. Standalone sensor-test sketches are maintained separately from the main firmware application.

Arduino IDE may be used for isolated sensor experiments, but PlatformIO is the primary build system for integrated firmware.

## 6. Development Phases

| Phase | Task | Status |
|---|---|---|
| 1 | ESP32 setup | Planned |
| 2 | MPU6050 testing | Basic test documented |
| 3 | Ultrasonic testing | Basic test documented |
| 4 | Combined sensor integration | Basic test documented |
| 5 | Sensor calibration | Pending |
| 6 | Data filtering | Pending |
| 7 | Wi-Fi GCS communication | Planned |
| 8 | Phone-based Web GCS | Planned |
| 9 | Flight-controller interface and telemetry | Pending FC selection |

## 7. Firmware Design Principles

- Keep code modular and readable.
- Separate sensor acquisition from communication.
- Validate sensor readings before transmitting them.
- Avoid unnecessary blocking delays in communication-related tasks.
- Handle sensor disconnection and communication failures.
- Reject malformed, out-of-range, and stale pilot-input messages.
- Keep phone-link and FC-link health as separate states.
- Keep flight-critical stabilization and motor outputs independent of the ESP32.

## 8. Safety Considerations

- Do not connect motors directly to ESP32 GPIO pins.
- Do not use Wi-Fi as the sole flight-control safety mechanism.
- Verify voltage and logic-level compatibility before connecting sensors or serial interfaces.
- Test electronics and communication with propellers removed.
- Ensure the FC's independent failsafe remains operational.
- Do not allow the ESP32 to mask phone-link loss with a misleading healthy GCS heartbeat.

## 9. Current Status

The current `main.cpp` initializes the sensor manager, reads external sensor data, updates diagnostics, and logs readings.

The Web GCS server, phone command parser, freshness monitor, and FC communication interface are not yet implemented. The FC hardware and protocol must be selected and verified before that integration begins.

**Next development target:** complete and verify the external sensor modules, then implement the Web GCS communication layer in stages according to [COMMUNICATION_ARCHITECTURE.md](COMMUNICATION_ARCHITECTURE.md).
