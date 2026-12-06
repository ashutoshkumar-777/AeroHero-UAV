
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
| Simulation | ArduPilot Copter SITL (test harness added; execution pending) |

## 📁 Repository Structure

The repository will contain:

- `docs/` – Project documentation and architecture
- `hardware/` – Components, circuits, wiring, and assembly
- `firmware/esp32/` – ESP32 firmware and companion-system code
- `firmware/esp32/web/` – Smartphone Web GCS frontend
- `firmware/esp32/gcs/` – ESP32 GCS backend, FC adapter boundary, and message protocol
- `testing/ardupilot_sitl/` – Host-side pilot-input tests and future SITL validation procedure
- `testing/` – Test cases and validation reports
- `media/` – Project images and demonstration videos

## 🚀 Development Roadmap

- [x] Core project architecture and safety documentation
- [x] Initial smartphone Web GCS frontend
- [x] Initial ESP32 Wi-Fi / WebSocket backend
- [x] Initial JSON command validation and sensor telemetry serialization
- [x] Single active Web GCS pilot session and browser keepalive timeout
- [x] Host-side ArduPilot MANUAL_CONTROL mapping tests
- [x] Loopback-only ArduPilot SITL MANUAL_CONTROL acceptance harness (execution pending)
- [x] CI checks for Web GCS JavaScript syntax, host tests, ESP32 build and LittleFS assets
- [ ] Confirm hardware and component compatibility
- [ ] Physically test MPU6050 and ultrasonic sensor integration
- [x] Select ArduPilot Copter as the flight firmware
- [ ] Finalize the exact ArduPilot-supported flight-controller board and hardware revision
- [ ] Implement and validate the FC communication adapter
- [ ] Complete the mobile GCS control path with FC-specific failsafe handling
- [ ] Hardware assembly and power-system validation
- [ ] Simulation, bench testing, and communication-loss validation
- [ ] Controlled RC baseline and then Web GCS evaluation flights

### Mobile GCS software

ArduPilot Copter is the selected flight firmware. The integration design, board shortlist, MAVLink pilot-input plan, and failsafe requirements are documented in [ArduPilot integration plan](firmware/esp32/gcs/ARDUPILOT_INTEGRATION.md). The initial mobile interface is in [firmware/esp32/web/index.html](firmware/esp32/web/index.html). Host-side ArduPilot pilot-input mapping tests are in [testing/ardupilot_sitl](testing/ardupilot_sitl/README.md). The ESP32 backend and locked FC adapter are in [firmware/esp32/gcs/](firmware/esp32/gcs/). See the [GCS setup and test guide](firmware/esp32/README.md) and [message protocol](firmware/esp32/gcs/PROTOCOL.md).

**Current limitation:** The phone interface can connect to the ESP32, exchange test messages, and display external sensor telemetry. Flight commands are deliberately rejected until the exact ArduPilot-compatible board, UART wiring, MAVLink configuration, control-source arbitration, and independent failsafe behavior are verified. A receive-only ArduPilot MAVLink telemetry decoder is implemented but compile-time disabled until the exact FC board and UART pins are verified. The ESP32 MANUAL_CONTROL transmitter and command-forwarding path remain locked. A loopback-only SITL MANUAL_CONTROL acceptance harness has been added but not yet executed against SITL. Host-side mapping and input-validation unit tests are included in CI. A Web GCS JavaScript syntax check has also been added. See the consolidated [project engineering status](docs/PROJECT_STATUS.md). Hardware validation is still pending. This is not yet a flight-ready mobile remote.

## ⚠️ Safety

Flight stabilization and motor control must be handled by a suitable dedicated flight controller. ESP32 sensor experiments are not a substitute for a validated flight-control system.

All propulsion testing and flight trials will follow appropriate electrical, battery, and operational safety procedures.

## 👨‍💻 Project Status

**Status:** Software foundation implemented; flight-control integration and hardware validation in progress

There is no fixed ₹7,000–₹8,000 budget cap at present; component selection prioritizes safety, compatibility, reliability and performance. This repository documents the design decisions, experiments, implementation, testing and improvements.

---

*Built with curiosity, engineering, and experimentation.*
