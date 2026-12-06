# ESP32 Companion System Overview

## 1. Purpose

The ESP32 acts as the companion communication and sensor controller in AeroHero-UAV.

It connects our custom smartphone-based Web Ground Control Station (Web GCS) to the dedicated flight controller through a supported communication interface.

It also handles external sensor integration, wireless communication, telemetry and diagnostics.

**Important:** The ESP32 is not the flight controller. It must never replace the dedicated flight controller's stabilization, arming checks, motor mixing or motor-output responsibilities.

## 2. Main Responsibilities

The ESP32 companion system is planned to handle:

- Hosting or supporting the smartphone Web GCS communication service.
- Receiving pilot-control requests from the phone.
- Validating incoming commands and checking command freshness.
- Forwarding permitted commands through a verified flight-controller interface.
- Receiving flight-controller telemetry.
- Sending telemetry to the smartphone Web GCS.
- MPU6050 sensor data acquisition.
- Ultrasonic distance measurement.
- System diagnostics and communication monitoring.
- Detecting phone disconnection and stale control commands.

The ESP32 must not directly generate motor-control signals or drive brushless motors.

## 3. System Architecture

```text
             Smartphone Web GCS
             (Browser Interface)
                      |
                Wi-Fi Connection
                      |
                    ESP32
          (Web Server and Companion
             Communication Unit)
                      |
          Command Validation and
             Freshness Checking
                      |
              MAVLink over UART
             (Subject to Verification)
                      |
           Dedicated Flight Controller
           - Onboard IMU
           - Stabilization
           - Arming and Failsafe
           - Motor Mixing
                      |
                     ESCs
                      |
                    Motors


       External Sensors Connected to ESP32

              ESP32
                |
          +-----+-----+
          |           |
        MPU6050    Ultrasonic
          |           |
          +-----+-----+
                |
         Sensor Processing
                |
          Web GCS Telemetry
```

The smartphone Web GCS is intended to become the primary pilot-control interface.

The flight controller remains responsible for all flight-critical stabilization and motor-control functions.

## 4. Hardware Interfaces

| Interface | Purpose |
|---|---|
| I2C | MPU6050 communication |
| GPIO | Ultrasonic trigger and Echo signals |
| Wi-Fi | Smartphone Web GCS communication |
| UART | Communication with a compatible flight controller |
| USB | Programming and debugging |

Final pin assignments, baud rate, voltage levels and connector requirements depend on the selected hardware.

## 5. Sensor Integration

### MPU6050

The MPU6050 provides accelerometer and gyroscope readings.

Planned applications:

- Motion monitoring.
- Sensor-data visualization.
- Calibration experiments.
- Basic orientation estimation experiments.

The dedicated flight controller's onboard IMU remains responsible for flight stabilization.

### Ultrasonic Sensor

The ultrasonic sensor provides close-range distance estimates.

Possible applications:

- Distance monitoring.
- Static obstacle-detection experiments.
- Sensor-data visualization.

Neither external sensor is currently intended to provide flight-critical control through the ESP32.

## 6. Smartphone Web GCS Communication

The ESP32 will provide the communication link between the smartphone Web GCS and the flight controller.

### Planned Web GCS Features

- Mobile-friendly browser interface.
- Virtual joystick for pilot inputs.
- Throttle control.
- Arming and disarming requests.
- Supported flight-mode selection.
- Live telemetry display.
- Battery and connection status.
- Sensor readings and diagnostics.
- Communication-loss warnings.
- Emergency disarm request, subject to flight-controller support and validation.

### Communication Flow

**Pilot-control direction:**

Smartphone Web GCS → Wi-Fi → ESP32 → Command Validation → Supported Flight Controller Interface → Flight Controller

**Telemetry direction:**

Flight Controller → ESP32 → Wi-Fi → Smartphone Web GCS

The exact protocol, message format and control-input mechanism must be verified against the selected flight-controller hardware and firmware.

## 7. Flight Controller Communication

The planned leading candidate is ArduPilot Copter, with MAVLink over UART as the proposed communication method.

This is a candidate architecture, not a finalized hardware decision.

Before implementation, verify:

- External pilot-control input support.
- Required roll, pitch, yaw and throttle channels.
- Supported arming and disarming mechanisms.
- Available telemetry messages.
- UART voltage compatibility and baud rate.
- Firmware-specific configuration requirements.
- Communication-loss failsafe behavior.

The presence of a UART port or telemetry support alone does not prove that pilot-control inputs are supported.

The ESP32 must never bypass the flight controller's safety checks or directly control motor outputs.

## 8. Command Validation and Communication Safety

The ESP32 must implement a reliable command-handling system.

Required protections:

- Validate incoming command values and ranges.
- Reject malformed or unsupported commands.
- Check command timestamps or sequence information.
- Detect stale commands and phone disconnection.
- Never continue forwarding old joystick or throttle values as valid pilot input.
- Monitor the flight-controller communication link.
- Report communication failures to the Web GCS.
- Ensure that ESP32 heartbeat messages do not hide a disconnected smartphone from the flight controller's failsafe system.

The flight controller must independently handle its configured failsafe behavior.

Exact timeout values and failsafe actions will be finalized after selecting the hardware and firmware.

Only one pilot-control source should be active at a time unless a properly designed and validated control-arbitration system is implemented.

Wi-Fi communication must not be assumed to provide guaranteed low latency or uninterrupted connectivity.

## 9. Power Requirements

The ESP32 requires a suitable regulated supply.

Before integration, verify:

- ESP32 board input-voltage requirements.
- Regulator output voltage.
- Regulator current capacity.
- Sensor supply requirements.
- Ground reference and wiring compatibility.
- UART logic-level compatibility.

Do not assume that the flight controller or ESC provides a suitable power output without checking its documentation.

## 10. Software Architecture

The planned ESP32 firmware may be divided into these logical modules:

| Module | Responsibility |
|---|---|
| Sensor Manager | Read connected sensors |
| Data Processor | Validate and process sensor readings |
| Web Server / GCS Interface | Provide the phone communication interface |
| Command Manager | Validate and manage incoming pilot requests |
| Flight Controller Interface | Handle the verified UART communication protocol |
| Telemetry Manager | Receive and prepare telemetry data |
| Wi-Fi Manager | Manage wireless communication |
| Failsafe Monitor | Detect stale commands and communication failures |
| Diagnostics | Report errors and system status |

These modules will be implemented incrementally after the hardware and communication protocol are finalized.

## 11. Development Phases

1. ESP32 board setup and basic testing.
2. MPU6050 integration.
3. Ultrasonic integration.
4. Combined sensor monitoring.
5. Sensor calibration and filtering.
6. Wi-Fi communication setup.
7. Smartphone Web GCS interface development.
8. Web GCS to ESP32 command and telemetry testing.
9. Flight-controller communication integration.
10. Command validation and communication-loss handling.
11. Simulation and controlled bench validation.
12. Controlled Web GCS flight evaluation after all safety checks.

Initial flight-controller and motor-integration tests must be performed with propellers removed.

## 12. Safety Boundaries

- The dedicated flight controller remains responsible for flight stabilization.
- The flight controller handles arming checks, motor mixing and motor outputs.
- The ESP32 acts as a companion communication bridge and sensor controller.
- The ESP32 must not directly drive brushless motors.
- Wireless commands must never bypass flight-controller safety checks.
- Loss of Wi-Fi must not compromise the flight controller's independent failsafe operation.
- The arranged RC system will be used for initial baseline testing and may serve as a backup during early Web GCS evaluation, where compatible.
- Phone-controlled flight must not begin before simulation, bench validation and communication-loss testing are complete.
- All electrical connections must be verified before powering the system.

## 13. Current Development Status

| Feature | Status |
|---|---|
| ESP32 board selection | Pending final confirmation |
| MPU6050 connection | Basic testing documented |
| Ultrasonic connection | Basic testing documented |
| Combined sensor integration | Documented |
| Sensor calibration | Pending |
| Wi-Fi communication | Planned |
| Smartphone Web GCS | Primary project control interface — planned |
| Web GCS command handling | Pending implementation |
| Flight-controller protocol | MAVLink candidate — verification pending |
| Flight-controller integration | Planned |
| Command validation and failsafe monitoring | Planned |

**Document status:** Companion-system architecture updated — implementation ongoing.

**Project:** AeroHero-UAV
