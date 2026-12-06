
# AeroHero-UAV — Design Decisions

## 1. Introduction

This document records the major engineering decisions made during the development of AeroHero-UAV.

Each decision considers functionality, reliability, component compatibility, cost, safety, and future improvements.

Decisions may be revised as the project progresses and new test results become available.

## 2. Flight Controller Selection

### Decision

Use a dedicated flight controller for primary flight stabilization and motor control.

### Reasoning

A racing drone requires reliable and continuous flight stabilization.

A dedicated flight controller provides:
- Real-time sensor processing
- Attitude estimation
- PID-based stabilization
- Motor mixing
- ESC signal generation
- Flight modes and failsafe support

### Alternative Considered

Using ESP32 with an external MPU6050 as the primary flight controller.

### Why It Was Not Selected

Although ESP32 is useful for embedded development, developing a reliable racing-drone flight-control system from scratch requires additional work in sensor fusion, real-time control, motor mixing, timing, and safety validation.

Therefore, the ESP32 will initially operate as a companion subsystem.

## 3. ESP32 Selection

### Decision

Use ESP32 for external sensor experiments, telemetry, and wireless communication.

### Reasoning

ESP32 provides:
- Wi-Fi connectivity
- GPIO interfaces
- I2C communication
- Serial communication
- C/C++ programming support
- Low-cost embedded development

It is suitable for learning embedded systems and developing supplementary features.

### Planned Applications

- MPU6050 interfacing
- Ultrasonic sensor interfacing
- Sensor data processing
- Wireless telemetry
- Ground Control Station communication

## 4. MPU6050 Selection

### Decision

Use MPU6050 for initial IMU experiments.

### Reasoning

The MPU6050 combines a three-axis accelerometer and a three-axis gyroscope.

It provides an affordable platform for learning:
- Accelerometer measurements
- Gyroscope measurements
- I2C communication
- Sensor calibration
- Filtering
- Basic orientation estimation

### Limitation

The external MPU6050 connected to ESP32 will not replace the dedicated flight controller's onboard IMU.

## 5. Ultrasonic Sensor Selection

### Decision

Use an ultrasonic sensor for basic distance-measurement experiments.

### Reasoning

It provides a simple way to understand:
- Distance measurement
- GPIO interfacing
- Echo timing
- Measurement accuracy
- Sensor response

### Limitation

Ultrasonic sensors have range, response-time, and environmental limitations. They will not be treated as the primary obstacle-detection solution for high-speed racing flight.


## 6. Ground Control Station (GCS)

### Decision

Develop a custom, mobile-friendly, web-based Ground Control Station (GCS) that allows the pilot to monitor the drone and provide control inputs through a smartphone.

The GCS is a core subsystem of AeroHero-UAV, not an optional future feature.

The initial target is to access the interface through a smartphone browser without requiring a dedicated Android application.

### Design Objectives

The GCS should provide:

- Smartphone and desktop compatibility.
- Wireless connection with the ESP32.
- Real-time telemetry and sensor monitoring.
- Virtual joystick and throttle interface.
- Pilot input requests through a validated flight-controller communication pathway.
- Arming and disarming requests with appropriate safety checks.
- Flight-mode selection where supported.
- Battery and communication status where available.
- Emergency disarm interface.
- Telemetry logging and system diagnostics.

### Planned Technologies

| Component | Technology |
|---|---|
| Frontend | HTML, CSS, JavaScript |
| Embedded Backend | ESP32 C++ |
| Wireless Communication | Wi-Fi |
| Live Data Exchange | WebSocket |
| Configuration | HTTP |
| Flight Controller Interface | MAVLink over UART; receive-only telemetry decoder implemented, command path locked |

### Control Architecture

The intended control pathway is:

Smartphone GCS → Wireless Communication → ESP32 → Validated Flight Controller Interface → Flight Controller → ESC → Motors

The smartphone provides pilot inputs, while the dedicated flight controller remains responsible for stabilization, motor mixing, motor outputs, arming logic, and flight safety.

The ESP32 must not directly generate motor-control signals or replace the dedicated flight controller.

### Safety Requirements

Phone-based Wi-Fi control introduces potential latency, packet loss, and connection interruptions.

Therefore:

- Flight-control communication must use an interface supported by the selected flight controller and firmware.
- Commands must be validated before being forwarded.
- The flight controller must retain responsibility for stabilization and motor control.
- Communication loss must trigger an appropriate, independently configured failsafe.
- Arming must require appropriate safety conditions.
- An emergency disarm mechanism must be implemented and tested.
- Initial control development must take place in a safe bench-testing environment and simulation.
- No phone-based control system will be considered flight-ready until its reliability and failsafe behaviour have been validated.

### Design Constraint

The smartphone Web GCS remains the intended primary pilot-control interface. A compatible conventional RC transmitter and receiver may be arranged for initial baseline testing and retained as an independent backup during early Web GCS evaluation. This testing arrangement does not replace the smartphone-control objective.

Smartphone-based control suitability for actual racing will depend on measured control latency, reliability, flight-controller compatibility, safety validation, and event regulations.

### Development Strategy

Development will proceed in stages:

1. Build the responsive GCS frontend.
2. Develop ESP32 Wi-Fi connectivity.
3. Implement WebSocket communication.
4. Display live sensor and telemetry data.
5. Develop virtual pilot controls.
6. Establish a supported flight-controller communication pathway.
7. Implement command validation and failsafe handling.
8. Validate the complete system through simulation and controlled testing.


## 7. Communication Strategy

### Decision

Use separate communication interfaces according to subsystem requirements.

| Connection | Planned Interface |
|---|---|
| MPU6050 to ESP32 | I2C |
| Ultrasonic to ESP32 | GPIO |
| ESP32 to GCS | Wi-Fi |
| ESP32 to Flight Controller | MAVLink over UART; board pinout and baud rate pending |
| Flight Controller to ESC | Supported FC output protocol |

### Reasoning

Different subsystems have different communication requirements.

ArduPilot Copter is selected and MAVLink over UART is the planned interface. The exact FC board, UART, baud rate, source IDs and failsafe configuration must still be verified.

## 8. Power Management

### Decision

Use a suitable regulated power supply for electronic components.

### Reasoning

The ESP32 and sensors require compatible supply voltages, while motors and ESCs operate from the propulsion battery.

The power system must account for:
- Voltage compatibility
- Current requirements
- Regulator capacity
- Electrical noise
- Ground connections
- Battery safety

All voltage and current ratings will be verified before hardware integration.

## 9. Development Approach

### Decision

Follow modular development and testing.

### Reasoning

Testing every subsystem independently makes debugging easier.

The planned order is:

1. Sensor testing
2. Sensor integration
3. Communication testing
4. Flight controller configuration
5. Hardware assembly
6. Ground Control Station integration
7. System validation

## 10. Budget Considerations

There is currently no fixed ₹7,000–₹8,000 budget cap. Component selection will prioritize:
- Safety
- Compatibility
- Reliability
- Performance
- Availability
- Maintainability

Cost will be tracked, but must not override safety or technical compatibility.

Final costs will be recorded in the hardware BOM.

## 11. Decision Review Policy

Every major design change should include:

- Previous decision
- New decision
- Reason for change
- Technical advantages
- Limitations
- Impact on budget
- Testing required

## 12. Current Decision Summary

| Decision | Current status |
|---|---|
| Flight firmware | ArduPilot Copter selected |
| FC communication | MAVLink over UART selected as the planned interface |
| Pilot input | MANUAL_CONTROL preferred for SITL evaluation; ESP32 forwarding remains locked |
| Flight-controller board | Holybro Kakute H7 V1.5 recommended compact candidate; final fit/availability verification pending |
| Pilot interface | Smartphone Web GCS remains the primary project objective |
| RC equipment | May be arranged for baseline testing and early backup |
| Budget | No fixed cap; safety and compatibility first |

| Area | Current Direction |
|---|---|
| Flight stabilization | Dedicated flight controller |
| Companion controller | ESP32 |
| Experimental IMU | MPU6050 |
| Distance measurement | Ultrasonic sensor |
| Ground Control Station | Web application |
| Communication | Wi-Fi and supported serial interfaces |
| Development | Modular testing |

---

**Project:** AeroHero-UAV  
**Document:** Design Decisions  
**Version:** 1.0
