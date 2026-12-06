
# AeroHero-UAV — System Architecture

## 1. Overview

AeroHero-UAV follows a modular architecture consisting of five major subsystems:

1. Flight Control System
2. ESP32 Companion System
3. Sensor Subsystem
4. Propulsion and Power System
5. Smartphone Ground Control Station (GCS)

The system is designed to provide smartphone-based pilot input, wireless telemetry, sensor monitoring, and dedicated flight stabilization.

Flight-critical operations remain under the responsibility of a suitable dedicated flight controller. The ESP32 acts as a companion controller and communication bridge.

## 2. High-Level Architecture

### 2.1 Main System Architecture

```text
          SMARTPHONE
    ┌──────────────────────┐
    │  Ground Control     │
    │  Station (Website)  │
    │                      │
    │ Virtual Joystick     │
    │ Throttle             │
    │ Telemetry Dashboard  │
    │ Arm / Disarm Request │
    └──────────┬───────────┘
               │
         Wi-Fi / WebSocket
               │
    ┌──────────▼───────────┐
    │        ESP32         │
    │                      │
    │ Web Communication    │
    │ Command Validation   │
    │ Sensor Acquisition   │
    │ Telemetry Processing │
    └──────────┬───────────┘
               │
       Supported FC Interface
          (MAVLink over UART; board configuration pending)
               │
    ┌──────────▼───────────┐
    │   Flight Controller  │
    │                      │
    │ Onboard IMU          │
    │ Attitude Estimation  │
    │ Stabilization        │
    │ Arming / Failsafe    │
    │ Motor Mixing         │
    └──────────┬───────────┘
               │
         Motor Signals
               │
    ┌──────────▼───────────┐
    │         ESC          │
    └──────────┬───────────┘
               │
    ┌──────────▼───────────┐
    │   Brushless Motors   │
    │       (4 Motors)     │
    └──────────────────────┘


    EXTERNAL SENSOR SUBSYSTEM

    ┌──────────────┐
    │   MPU6050    │
    └──────┬───────┘
           │ I2C
           │
    ┌──────▼───────┐
    │    ESP32     │
    └──────▲───────┘
           │ GPIO
    ┌──────┴───────┐
    │  Ultrasonic  │
    │    Sensor    │
    └──────────────┘
```

The diagram represents the intended architecture, not a completed hardware implementation.

### 2.2 Communication Direction

The system supports two logical communication paths:

**Pilot command path:**

Smartphone → ESP32 → Supported Flight Controller Interface → Flight Controller

**Telemetry path:**

Flight Controller / External Sensors → ESP32 → Smartphone

ArduPilot Copter is selected as flight firmware and MAVLink over UART is the planned FC interface. The exact board UART, pinout, baud rate and message configuration remain to be verified.

## 3. Subsystem Description

### 3.1 Flight Control System

The dedicated flight controller is the primary flight-control unit.

Responsibilities:

- Read onboard inertial sensor measurements.
- Estimate drone attitude.
- Execute stabilization algorithms.
- Process supported pilot control inputs.
- Generate motor-control outputs.
- Manage arming and disarming.
- Support configured flight modes.
- Execute configured failsafe behaviour.

The selected flight controller must support the documented MAVLink interface and pilot-input messages before smartphone-based control can be enabled.

### 3.2 ESP32 Companion Subsystem

The ESP32 acts as the communication and external sensor-processing unit.

Responsibilities:

- Establish wireless communication with the smartphone.
- Support the web-based GCS.
- Receive and validate incoming commands.
- Forward supported control inputs through the selected flight-controller interface.
- Receive available flight-controller telemetry.
- Read external sensors.
- Process supplementary sensor measurements.
- Transmit telemetry to the GCS.
- Monitor communication health.

The ESP32 must not directly generate motor-control signals or replace the dedicated flight controller.

### 3.3 Sensor Subsystem

#### MPU6050

The MPU6050 contains:

- Three-axis accelerometer
- Three-axis gyroscope

Planned experiments:

- Acceleration measurement
- Angular velocity measurement
- Sensor calibration
- Orientation estimation experiments
- Noise analysis
- Filtering

The external MPU6050 is connected to the ESP32 for supplementary experiments. It does not replace the flight controller's onboard IMU.

#### Ultrasonic Sensor

Planned experiments:

- Distance measurement
- Proximity measurement
- Measurement accuracy testing
- Sensor response-time analysis

Ultrasonic measurements are supplementary and will not be treated as the primary obstacle-avoidance system during high-speed racing flight.

### 3.4 Propulsion System

The propulsion system consists of:

- Four brushless DC motors
- Electronic Speed Controller (ESC)
- Propellers
- Power distribution system

The flight controller generates supported motor-control signals. The ESC drives the brushless motors according to those signals.

Motor configuration and propulsion components will be finalized after hardware selection.

### 3.5 Smartphone Ground Control Station

The GCS will be a custom, responsive web application accessible through a smartphone browser.

Its purpose is to provide both monitoring and pilot-input functionality.

Planned features:

- Wireless connection interface
- Connection and communication status
- Virtual joystick
- Throttle control
- Arming and disarming requests
- Supported flight-mode selection
- Live sensor readings
- Available flight-controller telemetry
- Battery information where supported
- Emergency disarm request
- Data logging and diagnostics

The interface will be developed using HTML, CSS, and JavaScript.

The ESP32 will provide the embedded communication backend using C++.

The GCS will not directly control individual motor outputs. Pilot inputs must pass through the validated flight-controller control pathway.

## 4. Communication Architecture

| Connection | Purpose | Planned Interface |
|---|---|---|
| Smartphone → ESP32 | Pilot inputs and requests | Wi-Fi / WebSocket |
| ESP32 → Smartphone | Telemetry and status | Wi-Fi / WebSocket |
| MPU6050 → ESP32 | Sensor measurements | I2C |
| Ultrasonic → ESP32 | Distance measurements | GPIO |
| ESP32 ↔ Flight Controller | MAVLink telemetry and future pilot-input messages | UART; receive-only decoder implemented but disabled |
| Flight Controller → ESC | Motor-control signals | Supported FC output protocol |
| ESC → Motors | Motor drive | Electrical power |

### Communication Considerations

- WebSocket will be used for continuous live communication where appropriate.
- HTTP may be used for configuration and serving the web interface.
- MAVLink over UART is selected; exact hardware, serial-port settings and message acceptance must be verified before use.
- Communication messages must have defined formats and validation rules.
- The system must detect communication interruptions and handle them safely.

MAVLink over UART is the selected integration protocol; physical port and parameter configuration remain pending.

## 5. Power Architecture

The power subsystem supplies the propulsion and electronic components.

Expected loads include:

- ESC and motors
- Flight controller
- ESP32
- External sensors
- Other peripherals

The design must account for:

- Battery voltage and current ratings
- Regulator output voltage
- Current capacity
- Electrical noise
- Ground connections
- Component voltage compatibility
- Battery protection and charging safety

The final power-distribution design will be documented after component selection.

## 6. Safety Architecture

Safety must be considered throughout the system.

The following principles will be followed:

1. Flight stabilization and motor outputs remain under the dedicated flight controller.
2. ESP32 must not directly drive the propulsion motors.
3. Incoming pilot commands must be validated.
4. Arming must require appropriate safety conditions.
5. Communication loss must not result in uncontrolled motor operation.
6. The flight controller must have an independently configured communication-loss failsafe.
7. Emergency disarm functionality must be implemented and tested.
8. External sensor failures must not compromise primary flight stabilization.
9. Initial motor tests must be conducted without propellers.
10. Battery and power-system limits must be respected.

A smartphone Wi-Fi link alone is not considered a proven safety mechanism.

The system must undergo simulation, bench testing, communication-loss testing, and controlled validation before any flight attempt.

## 7. Development and Integration Strategy

The system will be developed in the following order:

1. Finalize project documentation and architecture.
2. Verify hardware selection and component compatibility.
3. Complete external sensor integration.
4. Organize ESP32 firmware into independent modules.
5. Develop Wi-Fi communication and the web backend.
6. Develop the smartphone GCS frontend.
7. Implement live telemetry exchange.
8. Select and validate the flight-controller communication interface.
9. Implement and test pilot-input handling and safety mechanisms.
10. Perform simulation and controlled system testing.
11. Complete hardware integration and assembly.

Each stage must be tested before proceeding to the next integration stage.

## 8. Future Architecture Improvements

Potential future additions include:

- GPS module
- FPV camera and video transmission
- Dedicated telemetry radio
- Additional environmental sensors
- Advanced flight-data logging
- Improved GCS visualizations
- Simulation-based development
- Additional autonomous features

These are not assumed to be part of the initial implementation.

## 9. Architecture Status

**Status:** Architecture and initial ESP32/Web GCS software foundation implemented. ArduPilot Copter is selected; MAVLink FC integration, final board selection, SITL execution and hardware validation remain pending.

The architecture will be revised as the exact flight-controller board, UART wiring, control-source arbitration, failsafe parameters and physical test results are finalized.

---

**Project:** AeroHero-UAV  
**Document:** System Architecture  
**Version:** 2.0
