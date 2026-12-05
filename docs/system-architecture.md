
# AeroHero-UAV — System Architecture

## 1. Overview

AeroHero-UAV follows a modular architecture consisting of four major subsystems:

1. Flight Control System
2. Embedded Sensor and Telemetry System
3. Propulsion and Power System
4. Ground Control Station (GCS)

Each subsystem performs a specific function and communicates with other subsystems through defined interfaces.

The architecture is designed to keep flight-critical operations separate from experimental embedded and communication features.

## 2. High-Level Architecture

```text
                  ┌─────────────────────────┐
                  │    Ground Control       │
                  │   Station (Phone/Web)   │
                  └────────────┬────────────┘
                               │
                        Wireless Link
                               │
                  ┌────────────▼────────────┐
                  │       ESP32             │
                  │ Companion Subsystem     │
                  └────────────┬────────────┘
                               │
                       Telemetry / Data
                               │
                  ┌────────────▼────────────┐
                  │    Flight Controller    │
                  │                         │
                  │ Stabilization & Control │
                  └────────────┬────────────┘
                               │
                         Motor Signals
                               │
                  ┌────────────▼────────────┐
                  │          ESC             │
                  └────────────┬────────────┘
                               │
                  ┌────────────▼────────────┐
                  │    Brushless Motors     │
                  │       (4 Motors)        │
                  └─────────────────────────┘


       Sensors
          │
          ▼
   ┌──────────────┐
   │ MPU6050      │
   │ Ultrasonic   │
   └──────┬───────┘
          │
          ▼
       ESP32
```

**Note:** This is a conceptual architecture. The exact communication interfaces and wiring will be finalized after component selection. The flight controller uses its own onboard sensors for flight stabilization.

## 3. Subsystem Description

### 3.1 Flight Control System

The flight controller is the primary control unit responsible for stable flight.

Responsibilities:

- Read onboard inertial sensor measurements.
- Estimate drone attitude.
- Execute stabilization algorithms.
- Generate motor control outputs.
- Manage arming and disarming.
- Support configured flight modes.
- Execute failsafe behavior.

The flight controller will be selected according to the drone frame, motor configuration, firmware support, and budget.

### 3.2 ESP32 Companion Subsystem

The ESP32 is intended for experimental embedded development and supplementary data handling.

Responsibilities:

- Read external sensor measurements.
- Interface with MPU6050.
- Interface with ultrasonic sensors.
- Process experimental sensor data.
- Transmit telemetry.
- Communicate with the Ground Control Station.

The ESP32 will not independently control the racing drone's motors.

### 3.3 Sensor Subsystem

#### MPU6050

The MPU6050 combines:
- 3-axis accelerometer
- 3-axis gyroscope

Planned experiments:
- Acceleration measurement
- Angular velocity measurement
- Sensor calibration
- Orientation estimation experiments
- Noise and filtering analysis

#### Ultrasonic Sensor

Planned experiments:
- Distance measurement
- Obstacle proximity detection
- Measurement accuracy testing
- Sensor response-time analysis

Ultrasonic measurements are supplementary and will not be treated as the primary obstacle-avoidance system during high-speed flight.

### 3.4 Propulsion System

The propulsion system consists of:

- Four brushless DC motors
- Electronic Speed Controller (ESC)
- Propellers
- Power distribution system

The flight controller generates the motor control signals. The ESC drives the motors according to those signals.

### 3.5 Ground Control Station

The Ground Control Station will initially be a mobile-friendly web application.

Planned features:

- Connection status
- Sensor data display
- Telemetry monitoring
- Battery information, where available
- Flight-controller status, where supported
- Data logging

Any future command interface must use validated flight-controller interfaces and safety checks.

## 4. Communication Architecture

| Connection | Purpose | Interface |
|---|---|---|
| MPU6050 → ESP32 | Sensor readings | I2C |
| Ultrasonic → ESP32 | Distance measurement | GPIO |
| ESP32 → GCS | Telemetry | Wi-Fi |
| ESP32 ↔ Flight Controller | Data exchange | To be selected |
| Flight Controller → ESC | Motor control | Supported FC output protocol |
| ESC → Motors | Motor drive | Electrical power |

The final interfaces depend on the selected hardware.

## 5. Power Architecture

The power subsystem will distribute electrical power to:

- ESC and motors
- Flight controller
- ESP32
- Sensors
- Other peripherals

Voltage regulators and suitable power distribution components will be selected according to component requirements.

Power compatibility and current capacity must be verified before connecting components.

## 6. Safety Architecture

The following safety principles will be maintained:

1. Flight stabilization remains under the dedicated flight controller.
2. Loss of communication must not cause uncontrolled motor operation.
3. Arming must require appropriate safety conditions.
4. Sensor failures must not compromise the flight controller.
5. Motor testing must initially be performed without propellers.
6. Battery voltage and current limits must be respected.

## 7. Future Architecture Improvements

Potential future additions:

- GPS module
- Dedicated telemetry radio
- FPV camera and video transmission
- Additional environmental sensors
- Flight data logging
- Advanced Ground Control Station
- Simulation-based testing

## 8. Architecture Status

**Status:** Initial conceptual design

The architecture will be updated as hardware selection, wiring design, and integration decisions are finalized.

---

**Project:** AeroHero-UAV
**Document:** System Architecture
**Version:** 1.0
