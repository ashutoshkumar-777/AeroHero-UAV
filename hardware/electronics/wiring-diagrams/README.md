# Wiring Diagrams

## 1. Purpose

This directory contains wiring diagrams and connection references for the AeroHero-UAV electronics system.

The diagrams will help document the electrical connections between the flight controller, ESP32 companion system, sensors, ESCs, and power distribution system.

## 2. Planned Wiring Diagrams

| Diagram | Description | Status |
|---|---|---|
| ESP32 and MPU6050 | I2C communication and power connections | Planned |
| ESP32 and Ultrasonic Sensor | Trigger, Echo, and voltage-level compatibility | Planned |
| ESP32 Sensor Integration | Combined sensor connection architecture | Planned |
| Flight Controller and ESC | Control signals and propulsion connections | Planned |
| Power Distribution | Battery, ESC, regulator, and electronics supply | Planned |
| Complete Electronics Architecture | Overall electronic connection overview | Planned |

## 3. Wiring Documentation Rules

Every wiring diagram must clearly identify:

- Component names and board variants
- Pin names and GPIO numbers
- Supply voltage and ground connections
- Communication interfaces
- Signal direction
- Voltage-level requirements
- Any required level shifters or protective components

## 4. Important Safety Notes

- Never assume two boards use the same pin numbering.
- Verify every connection using the exact component datasheet.
- ESP32 GPIO pins are not 5V tolerant.
- Do not connect a 5V ultrasonic Echo output directly to an ESP32 GPIO.
- Never connect motors directly to ESP32 GPIO pins.
- Perform initial electronics testing without propellers installed.
- Disconnect the battery before changing wiring.

## 5. Documentation Status

This directory is being developed alongside the hardware integration process.

Diagrams will be added after the exact board variants and component specifications are confirmed.

**Current status:** Wiring documentation structure created; detailed diagrams pending.
