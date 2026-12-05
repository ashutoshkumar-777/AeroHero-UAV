# Power Distribution Architecture

## 1. Purpose

This document describes the conceptual power distribution architecture of the AeroHero-UAV racing drone.

The power system must provide suitable electrical power to the propulsion system, flight controller, ESP32 companion system, and onboard sensors.

**Important:** Final wiring must be verified against the datasheets and documentation of the exact battery, ESC, flight controller, regulator, and ESP32 board selected for the project.

## 2. Main Power Sources

The drone is expected to use a rechargeable LiPo battery as its primary power source.

The battery voltage and cell count must be compatible with:
- ESC input voltage range
- Flight controller power requirements
- Voltage regulator input range
- Other connected electronic components

No final voltage or current rating is fixed until the hardware components are selected.

## 3. Conceptual Power Distribution

```text
                 LiPo Battery
                      |
                      |
              Power Distribution
                      |
          +-----------+-----------+
          |                       |
       ESCs                  Regulator / BEC
          |                       |
       Motors              +------+------+
                           |             |
                    Flight Controller  ESP32
                                          |
                                      Sensors
                                  +-------+-------+
                                  |               |
                               MPU6050        Ultrasonic
```

This is a conceptual diagram, not a final wiring diagram.

## 4. Propulsion Power

The battery supplies power to the ESCs through an appropriate power distribution arrangement.

The ESCs control the brushless motors according to commands from the flight controller.

Important considerations:
- ESC voltage rating must support the selected battery.
- ESC current rating must be suitable for the selected motors and propellers.
- Battery connectors and wires must support the expected current.
- Power connections must have correct polarity.
- Motors must never be powered through the ESP32 or a small sensor regulator.

## 5. Flight Controller Power

The flight controller must receive power through an input method supported by its manufacturer.

Depending on the selected hardware, this may involve:
- A dedicated power module
- An ESC-integrated BEC
- A separate regulated power supply

Not every ESC provides a BEC. Its presence and output specifications must be verified before wiring.

## 6. ESP32 and Sensor Power

The ESP32 is used as a companion subsystem for telemetry, sensor monitoring, and communication.

Its supply must:
- Meet the exact ESP32 development board's input requirements.
- Provide sufficient current for the board and connected peripherals.
- Remain within the permitted voltage range.
- Be regulated appropriately.

The MPU6050 and ultrasonic sensor must receive power according to their individual module specifications.

The ESP32 GPIO pins are not 5V tolerant. Any 5V sensor output connected to an ESP32 GPIO must use an appropriate level-shifting circuit.

## 7. Grounding

Where signals are exchanged between separate electronic modules, a suitable common ground reference may be required.

Before connecting grounds:
- Check the documentation of each module.
- Verify the intended power architecture.
- Avoid unintended ground paths.
- Keep high-current motor wiring away from sensitive sensor signal wiring where practical.

## 8. Electrical Safety Checks

Before powering the electronics, verify:

1. Battery voltage and cell count are compatible with every connected power device.
2. ESC voltage and current ratings are suitable.
3. Regulator input and output ratings are correct.
4. Regulator current capacity is sufficient.
5. Positive and negative connections are correctly identified.
6. No exposed wires can create a short circuit.
7. ESP32 and sensor voltage requirements are satisfied.
8. No component is powered simultaneously from multiple sources unless its board explicitly supports that arrangement.

## 9. Initial Power-Up Procedure

The first electronics power-up must be performed without propellers installed.

Recommended sequence:

1. Inspect all wiring visually.
2. Check for short circuits using an appropriate multimeter procedure.
3. Verify the battery and regulator specifications.
4. Power the low-voltage electronics using a suitable current-limited supply where possible.
5. Check ESP32 and sensor operation.
6. Verify flight-controller power and status indicators.
7. Inspect for unexpected heating, smell, smoke, or abnormal behavior.
8. Disconnect power immediately if an electrical fault is suspected.

## 10. Pending Hardware Decisions

The following details must be finalized before creating the actual wiring diagram:

| Parameter | Status |
|---|---|
| LiPo battery voltage and cell count | Pending |
| Battery capacity and discharge rating | Pending |
| ESC model and current rating | Pending |
| Flight controller model | Pending |
| BEC or power module specifications | Pending |
| ESP32 board variant | Pending |
| Sensor power requirements | Pending |
| Wire and connector specifications | Pending |

## 11. Design Principle

The propulsion power system and low-voltage electronics supply must be designed together but treated as separate functional sections.

Electrical compatibility, current capacity, voltage regulation, and safety must be verified before connecting or testing the complete system.

**Document status:** Conceptual architecture — final hardware verification pending.
