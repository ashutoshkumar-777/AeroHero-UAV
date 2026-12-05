# ESP32 Companion System Overview

## 1. Purpose

The ESP32 acts as a companion microcontroller in the AeroHero-UAV project.

It provides an additional platform for sensor integration, data processing, wireless communication, and telemetry development.

The ESP32 is not intended to replace a dedicated flight controller.

## 2. Main Responsibilities

The ESP32 companion system is planned to handle:

- MPU6050 sensor data acquisition.
- Ultrasonic distance measurement.
- Basic sensor-data processing.
- Wi-Fi communication.
- Telemetry transmission.
- Ground Control Station communication.
- Future sensor integration and experimentation.

## 3. System Architecture

```text
                 LiPo Battery
                      |
               Power Distribution
                      |
          +-----------+-----------+
          |                       |
   Flight Controller        Regulated Supply
          |                       |
       ESCs/Motors                ESP32
                                  |
                         +--------+--------+
                         |                 |
                      MPU6050         Ultrasonic
                         |                 |
                         +--------+--------+
                                  |
                            Data Processing
                                  |
                            Wi-Fi Telemetry
                                  |
                            Ground Control
                               Station
```

The flight controller independently manages flight stabilization and motor control.

The ESP32 operates as a separate companion subsystem.

## 4. Hardware Interfaces

| Interface | Purpose |
|---|---|
| I2C | MPU6050 communication |
| GPIO | Ultrasonic trigger and Echo signals |
| Wi-Fi | Wireless telemetry |
| UART | Potential communication with a compatible flight controller |
| USB | Programming and debugging |

Final pin assignments depend on the exact ESP32 board selected.

## 5. Sensor Integration

### MPU6050

The MPU6050 provides accelerometer and gyroscope readings.

These readings can be used for:
- Motion monitoring.
- Sensor-data visualization.
- Calibration experiments.
- Basic orientation estimation experiments.

### Ultrasonic Sensor

The ultrasonic sensor provides close-range distance estimates.

Possible applications:
- Distance monitoring.
- Static obstacle-detection experiments.
- Sensor-data visualization.

Neither sensor is intended to provide flight-critical control through the ESP32.

## 6. Wireless Communication

The ESP32's Wi-Fi capability may be used to transmit telemetry to a phone-based Ground Control Station.

Planned telemetry information includes:

- Sensor readings.
- Distance measurements.
- System connection status.
- Battery information, if a compatible voltage/current monitoring module is added.
- Diagnostic messages.

Wireless communication must not be treated as a guaranteed low-latency flight-control link.

## 7. Flight Controller Communication

A future integration may allow the ESP32 to exchange telemetry with the dedicated flight controller through a supported communication interface.

Possible communication methods include:
- UART
- MAVLink, if supported by the selected flight controller and firmware

Any command interface must be designed with strict validation, failsafe behavior, and flight-controller safety limits.

The ESP32 must not directly control motor outputs.

## 8. Power Requirements

The ESP32 requires a suitable regulated supply.

Before integration, verify:
- ESP32 board input-voltage requirements.
- Regulator output voltage.
- Regulator current capacity.
- Sensor supply requirements.
- Ground reference and wiring compatibility.

Do not assume that the flight controller or ESC provides a suitable power output without checking its documentation.

## 9. Software Architecture

The planned firmware may be divided into these logical modules:

| Module | Responsibility |
|---|---|
| Sensor Manager | Read connected sensors |
| Data Processor | Validate and process readings |
| Telemetry Manager | Prepare outgoing data |
| Wi-Fi Manager | Manage wireless connection |
| Communication Manager | Handle supported external interfaces |
| Diagnostics | Report errors and system status |

## 10. Development Phases

1. ESP32 board setup and basic testing.
2. MPU6050 integration.
3. Ultrasonic integration.
4. Combined sensor monitoring.
5. Sensor calibration and filtering.
6. Wi-Fi telemetry development.
7. Phone-based Ground Control Station.
8. Optional flight-controller telemetry integration.

## 11. Safety Boundaries

- The dedicated flight controller remains responsible for flight stabilization.
- The ESP32 must not directly drive brushless motors.
- Wireless commands must never bypass flight-controller safety checks.
- Loss of Wi-Fi must not compromise the flight controller's failsafe operation.
- All electrical connections must be verified before powering the system.

## 12. Current Development Status

| Feature | Status |
|---|---|
| ESP32 board selection | Pending final confirmation |
| MPU6050 connection | Basic testing documented |
| Ultrasonic connection | Basic testing documented |
| Combined sensor integration | Documented |
| Sensor calibration | Pending |
| Wi-Fi telemetry | Planned |
| Phone-based GCS | Planned |
| Flight controller integration | Planned |

**Document status:** Companion-system architecture defined — implementation ongoing.
