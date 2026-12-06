
# AeroHero-UAV — Project Overview

## 1. Introduction

AeroHero-UAV is an engineering-focused racing drone development project.

The objective is to design, develop, integrate, and test a functional unmanned aerial vehicle (UAV) while gaining practical experience in embedded systems, electronics, sensor integration, wireless communication, and flight control.

The project follows a modular development approach, where individual subsystems are developed and tested before complete system integration.

## 2. Problem Statement

Building a racing drone requires the integration of multiple engineering disciplines.

These include:
- Mechanical design and frame selection
- Electronic component selection
- Motor and ESC integration
- Flight stabilization
- Sensor data acquisition
- Wireless communication
- Ground-based monitoring
- System testing and validation

AeroHero-UAV aims to explore these areas through a structured, documented development process.

## 3. Project Objectives


### Primary Objectives

1. Develop a functional engineering-focused racing drone.
2. Understand drone architecture and dedicated flight-control systems.
3. Integrate an ESP32-based companion subsystem.
4. Perform external sensor experiments using MPU6050 and ultrasonic sensors.
5. Develop a custom, smartphone-accessible web Ground Control Station (GCS).
6. Enable validated smartphone pilot-input requests through the ESP32 and a compatible flight-controller interface.
7. Establish wireless telemetry communication between the drone and the GCS.
8. Implement connection monitoring, command validation, and communication-loss safety mechanisms.
9. Validate individual subsystems through simulation and controlled testing before integration.


### Learning Objectives

- Embedded C/C++ programming
- Microcontroller interfacing
- Sensor calibration and data processing
- Electronics and power management
- Wireless communication protocols
- Flight controller configuration
- Web-based interface development
- Hardware debugging and testing

## 4. System Architecture

The project is divided into four major subsystems.

### 4.1 Flight Control System

Responsible for:
- Drone stabilization
- Attitude estimation
- Motor control
- Flight modes
- Arming and disarming
- Flight safety mechanisms

A dedicated flight controller will be used for actual flight stabilization.

### 4.2 Embedded System

The ESP32 subsystem will be explored for:
- Sensor data acquisition
- MPU6050 interfacing
- Ultrasonic distance measurement
- Telemetry transmission
- Wireless communication experiments

The ESP32 will initially operate as a companion subsystem rather than the primary flight controller.

### 4.3 Hardware System

Expected hardware includes:
- Drone frame
- Brushless motors
- Electronic Speed Controller (ESC)
- Flight controller
- LiPo battery
- Propellers
- ESP32 development board
- Sensors
- Voltage regulation components

Final component selection will prioritize safety, compatibility, reliability, performance and availability. The earlier ₹7,000–₹8,000 budget cap is no longer in force.


### 4.4 Smartphone Ground Control Station

A custom, mobile-friendly web application will serve as the primary Ground Control Station (GCS).

The application will be accessible through a smartphone browser and is intended to provide both monitoring and pilot-input functionality.

Planned capabilities:

- Virtual joystick and throttle controls
- Wireless connection to the ESP32
- Validated pilot-input requests forwarded through a compatible flight-controller interface
- Arming and disarming requests
- Supported flight-mode selection
- Live telemetry and external sensor readings
- Battery and connection-status display where supported
- Emergency disarm request
- Data logging and diagnostics

The ESP32 will handle wireless communication and command forwarding. A dedicated flight controller will remain responsible for flight stabilization, motor mixing, and motor outputs.

The project aims to avoid purchasing a dedicated RC transmitter. However, smartphone-based control must be validated for communication reliability, safety, and compatibility with the event's rules before racing use.


## 5. Development Methodology

The project will follow these stages:

| Phase | Description |
|---|---|
| Phase 1 | Documentation and planning |
| Phase 2 | Component selection |
| Phase 3 | Individual sensor testing |
| Phase 4 | Sensor integration |
| Phase 5 | Flight controller configuration |
| Phase 6 | Hardware assembly |
| Phase 7 | Ground Control Station |
| Phase 8 | Telemetry integration |
| Phase 9 | Simulation and validation |
| Phase 10 | Controlled flight testing |

Each phase will be documented with implementation details, observations, and test results.

## 6. Project Scope

### Included

- Racing drone hardware development
- Embedded system programming
- Sensor integration
- Flight controller configuration
- Wireless telemetry
- Ground Control Station development
- Simulation and testing
- Technical documentation

### Not Included in the Initial Scope

- Autonomous navigation
- Advanced computer vision
- Fully autonomous obstacle avoidance
- Advanced AI-based flight control

These features may be considered in future versions.

## 7. Safety Considerations

Safety is a core requirement.

- Use a dedicated and properly configured flight controller.
- Never test motors with propellers attached during initial electronics testing.
- Verify wiring and power connections before energizing the system.
- Use a suitable LiPo balance charger and follow battery safety procedures.
- Implement arming checks and communication-loss failsafes.
- Conduct initial flight tests in a suitable controlled area.

## 8. Current Development Status

**Stage:** Initial Development

The project is currently focused on documentation, hardware planning, and embedded sensor experimentation.

Further progress will be recorded as individual subsystems are developed and validated.

## 9. Future Improvements

Potential future development areas:
- GPS integration
- Advanced telemetry
- Improved ground control interface
- Flight data logging
- FPV integration
- Autonomous features
- Computer vision experiments

---

**Project:** AeroHero-UAV  
**Domain:** UAV / Robotics / Embedded Systems  
**Development Approach:** Modular, experimental, and engineering-focused
