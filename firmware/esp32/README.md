# ESP32 Firmware

## 1. Overview

This directory contains the firmware developed for the ESP32 companion system of AeroHero-UAV.

The ESP32 is responsible for sensor acquisition, data processing, wireless telemetry, and communication experiments.

It does not replace the dedicated flight controller.

## 2. Firmware Objectives

The firmware development aims to achieve:

- MPU6050 sensor integration.
- Ultrasonic distance measurement.
- Combined sensor-data acquisition.
- Sensor calibration and filtering.
- Serial-based debugging.
- Wi-Fi-based telemetry.
- Phone-based Ground Control Station integration.
- Optional communication with a compatible flight controller.

## 3. Planned Directory Structure

```text
firmware/
└── esp32/
    ├── README.md
    ├── sensor-tests/
    │   ├── mpu6050-test/
    │   └── ultrasonic-test/
    ├── sensor-integration/
    │   └── combined-sensor-test/
    ├── telemetry/
    │   └── wifi-telemetry/
    ├── communication/
    │   └── flight-controller-interface/
    └── common/
        └── configuration/
```

Additional directories and files will be created as development progresses.


## 4. Development Environment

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

The root-level `platformio.ini` defines the build environment and dependencies.

Standalone sensor-test sketches are maintained separately from the main firmware application.

Arduino IDE may be used for isolated sensor experiments, but PlatformIO is the primary build system for the integrated firmware.


## 5. Development Phases

| Phase | Task | Status |
|---|---|---|
| 1 | ESP32 setup | Planned |
| 2 | MPU6050 testing | Basic test documented |
| 3 | Ultrasonic testing | Basic test documented |
| 4 | Combined sensor integration | Basic test documented |
| 5 | Sensor calibration | Pending |
| 6 | Data filtering | Pending |
| 7 | Wi-Fi telemetry | Pending |
| 8 | Phone-based GCS | Pending |
| 9 | Flight-controller telemetry | Pending |

## 6. Firmware Design Principles

- Keep code modular and readable.
- Separate sensor acquisition from communication.
- Validate sensor readings before transmitting them.
- Avoid unnecessary blocking delays in future telemetry firmware.
- Handle sensor disconnection and communication failures.
- Keep flight-critical stabilization independent of the ESP32.

## 7. Safety Considerations

- Do not connect motors directly to ESP32 GPIO pins.
- Do not use Wi-Fi as the sole flight-control safety mechanism.
- Verify voltage compatibility before connecting sensors.
- Test electronics with propellers removed.
- Keep the flight controller's independent failsafe mechanisms operational.

## 8. Current Status

The firmware directory is being organized before individual modules are implemented.

**Next development target:** Create separate, testable sensor firmware modules.
