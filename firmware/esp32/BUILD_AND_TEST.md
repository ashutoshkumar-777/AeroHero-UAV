
# AeroHero-UAV ESP32 Firmware — Build and Test Guide

## 1. Overview

This document explains how to prepare, compile and test the ESP32 companion firmware.

The current firmware focuses on:

- MPU6050 sensor readings
- Ultrasonic distance measurement
- Sensor diagnostics
- Serial logging
- Centralized sensor management

This firmware is not responsible for flight stabilization or direct motor control.

## 2. Development Environment

The project uses:

| Tool | Purpose |
|---|---|
| PlatformIO | Firmware build system |
| Arduino Framework | ESP32 programming framework |
| ESP32 DevKit | Provisional target board |
| Serial Monitor | Firmware output |
| GitHub | Source code management |

## 3. Required Libraries

Install the following dependencies through PlatformIO:

- Adafruit MPU6050
- Adafruit Unified Sensor
- Adafruit BusIO

## 4. Build Configuration

The repository contains a root-level `platformio.ini`.

Current configuration:

- Environment: esp32dev
- Framework: Arduino
- Source directory: firmware/esp32
- Serial baud rate: 115200

The board target must be confirmed against the actual ESP32 hardware.

## 5. Build Procedure

1. Open the AeroHero-UAV repository in a local PlatformIO environment.
2. Confirm the ESP32 board configuration.
3. Allow PlatformIO to install dependencies.
4. Compile the firmware.
5. Review all compiler errors and warnings.
6. Fix configuration and source-code mismatches before uploading.

## 6. Sensor Testing

### MPU6050

Verify:

- I2C communication works.
- Accelerometer values are received.
- Gyroscope values are received.
- Temperature readings are available.

### Ultrasonic Sensor

Verify:

- TRIG output works.
- ECHO input is protected against 5V signals.
- Distance readings respond to nearby objects.
- Timeout handling works when no echo is received.

## 7. Diagnostic Testing

Check:

- Sensor initialization status.
- Valid and invalid readings.
- Failure counters.
- Overall sensor health.

## 8. Serial Monitoring

Expected message types:

- [INFO]
- [WARNING]
- [ERROR]
- [DEBUG]

Serial communication currently uses 115200 baud.

## 9. Safety Requirements

- Keep all propellers removed during bench testing.
- Never connect a 5V ultrasonic ECHO signal directly to an ESP32 GPIO.
- Verify power connections before powering the board.
- Do not use experimental sensor firmware as a flight controller.
- Test LiPo batteries using appropriate charging and safety procedures.

## 10. Current Development Status

The source modules and initial build configuration have been added to the repository.

The firmware has not yet been verified through a complete compilation and hardware test.

Compilation, integration testing and hardware validation remain pending.
