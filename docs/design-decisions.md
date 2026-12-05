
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

## 6. Ground Control Station

### Decision

Start with a mobile-friendly web-based Ground Control Station.

### Reasoning

A web application can be accessed from a phone or computer without requiring a separate Android application installation.

Planned technologies:
- HTML
- CSS
- JavaScript

### Initial Features

- Connection status
- Sensor readings
- Telemetry display
- Battery information where available
- Data logging

### Safety Decision

The initial interface will focus on monitoring. Direct motor control through a phone over Wi-Fi will not be implemented.

## 7. Communication Strategy

### Decision

Use separate communication interfaces according to subsystem requirements.

| Connection | Planned Interface |
|---|---|
| MPU6050 to ESP32 | I2C |
| Ultrasonic to ESP32 | GPIO |
| ESP32 to GCS | Wi-Fi |
| ESP32 to Flight Controller | To be finalized |
| Flight Controller to ESC | Supported FC output protocol |

### Reasoning

Different subsystems have different communication requirements.

The final protocol will depend on the selected flight controller and supported firmware.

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

The initial target budget is approximately ₹7,000–₹8,000.

Component selection will prioritize:
- Compatibility
- Reliability
- Safety
- Availability in India
- Performance
- Cost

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
