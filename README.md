
# AeroHero-UAV 🚁

### Engineering an Intelligent Racing Drone


AeroHero-UAV is an engineering-focused racing drone project aimed at developing a compact, responsive, and reliable unmanned aerial vehicle (UAV).

The project combines drone hardware, embedded systems, sensor integration, dedicated flight control, wireless communication, and a custom smartphone-based web Ground Control Station (GCS).

A key objective is to develop a web-based interface that allows a pilot to send validated control inputs and monitor available drone telemetry using a smartphone browser.

## 🎯 Project Objectives


- Develop a functional engineering-focused racing drone.
- Integrate external sensors for supplementary measurements and experiments.
- Develop ESP32-based embedded firmware.
- Use a dedicated flight controller for stabilization and motor control.
- Build a custom smartphone-accessible web Ground Control Station.
- Enable validated pilot-input communication through the ESP32 and a compatible flight-controller interface.
- Implement wireless telemetry and communication monitoring.
- Validate the system through simulation, bench testing, and controlled experiments.


## 🧩 System Overview

The project is divided into four major subsystems:

1. **Flight Control System** – Handles stabilization and motor control.
2. **Embedded System** – ESP32-based sensor experiments and telemetry.
3. **Hardware System** – Frame, motors, ESC, battery, sensors, and electronics.
4. **Ground Control Station** – A smartphone-accessible web application for pilot inputs, telemetry monitoring, and communication with the drone through the ESP32.


## 🔧 Technologies & Components

| Area | Technology |
|---|---|
| Microcontroller | ESP32 |
| Programming | C / C++ |
| Sensors | MPU6050, Ultrasonic |
| Communication | Wi-Fi / Serial |
| Ground Control | HTML, CSS, JavaScript |
| Version Control | Git & GitHub |
| Simulation | SITL (planned) |

## 📁 Repository Structure

The repository will contain:

- `docs/` – Project documentation and architecture
- `hardware/` – Components, circuits, wiring, and assembly
- `firmware/` – ESP32 code and flight controller configuration
- `ground-control-station/` – Smartphone web GCS frontend, virtual controls, and telemetry dashboard
- `protocols/` – Flight-controller communication, command formats, and telemetry documentation
- `simulation/` – Simulation setup and results
- `testing/` – Test cases and validation reports
- `media/` – Project images and demonstration videos

## 🚀 Development Roadmap

- [x] Core project architecture and safety documentation
- [x] Initial smartphone Web GCS frontend
- [x] Initial ESP32 Wi-Fi / WebSocket backend
- [x] Initial JSON command validation and sensor telemetry serialization
- [ ] Confirm hardware and component compatibility
- [ ] Physically test MPU6050 and ultrasonic sensor integration
- [ ] Select and configure the exact flight controller and firmware
- [ ] Implement and validate the FC communication adapter
- [ ] Complete the mobile GCS control path with FC-specific failsafe handling
- [ ] Hardware assembly and power-system validation
- [ ] Simulation, bench testing, and communication-loss validation
- [ ] Controlled RC baseline and then Web GCS evaluation flights

### Mobile GCS software

The initial mobile interface is in [firmware/esp32/web/index.html](firmware/esp32/web/index.html). The ESP32 backend and locked FC adapter are in [firmware/esp32/gcs/](firmware/esp32/gcs/). See the [GCS setup and test guide](firmware/esp32/README.md) and [message protocol](firmware/esp32/gcs/PROTOCOL.md).

**Current limitation:** The phone interface can connect to the ESP32, exchange test messages, and display external sensor telemetry. Flight commands are deliberately rejected until the exact flight controller, supported protocol, wiring, and independent failsafe behavior are verified. This is not yet a flight-ready mobile remote.

## ⚠️ Safety

Flight stabilization and motor control must be handled by a suitable dedicated flight controller. ESP32 sensor experiments are not a substitute for a validated flight-control system.

All propulsion testing and flight trials will follow appropriate electrical, battery, and operational safety procedures.

## 👨‍💻 Project Status

**Status:** Initial Development

This repository documents the complete development journey of AeroHero-UAV, including design decisions, experiments, implementation, testing, and improvements.

---

*Built with curiosity, engineering, and experimentation.*
