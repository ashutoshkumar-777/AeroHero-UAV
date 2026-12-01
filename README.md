# AeroHero-UAV
Smartphone-Controlled Drone
# AeroLink-UAV 2.0

### Smartphone-Controlled  Drone

AeroHero-UAV is a lightweight brushless racing drone project developed for ROBOTHON racing competitions.

The project combines embedded systems, flight controllers, wireless communication and web application development.

## Project Goals

- Build a lightweight racing quadcopter.
- Develop a smartphone-based web controller.
- Establish Wi-Fi communication using ESP32.
- Use Betaflight for flight stabilization.
- Measure latency, responsiveness and flight performance.

## Technology Stack

| Area | Technology |
|---|---|
| Embedded programming | C++ |
| Microcontroller | ESP32 |
| Flight firmware | Betaflight |
| Web frontend | HTML, CSS, JavaScript |
| Communication | WebSocket |
| Flight-controller protocol | MSP |
| Development environment | VS Code, PlatformIO |

## Repository Structure

- `docs/` — Project documentation
- `hardware/` — Components, BOM and wiring
- `firmware/` — ESP32 and flight-controller software
- `ground-control-app/` — Smartphone remote
- `communication/` — Wireless communication protocol
- `testing/` — Hardware and software testing
- `simulation/` — Simulation resources
- `performance/` — Racing performance records
- `research/` — Technical references
- `presentations/` — Project presentations

## System Architecture

Smartphone → Wi-Fi → ESP32 → Flight Controller → ESC → Brushless Motors

## Development Status

Under development.

## Safety

The smartphone Wi-Fi control interface is experimental. Flight testing requires validated receiver/failsafe configuration, independent disarm capability and compliance with competition and applicable aviation requirements.

## Project Objective

To develop an affordable racing drone while learning embedded programming, wireless communication, flight-control systems and web development.
