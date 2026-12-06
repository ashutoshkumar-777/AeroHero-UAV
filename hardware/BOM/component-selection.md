
# AeroHero-UAV — Component Selection Guide

## 1. Introduction

This document defines the technical requirements and selection criteria for the major components of AeroHero-UAV.

The objective is to select components that provide suitable performance, reliability, compatibility, and safety without imposing the previous ₹7,000–₹8,000 planning cap. Safety, compatibility, reliability and performance take priority.

No component should be purchased until its compatibility with the complete system has been checked.

## 2. Drone Frame

### Function

The frame provides the mechanical structure for mounting motors, electronics, battery, and other components.

### Selection Criteria

- Suitable quadcopter configuration
- Appropriate wheelbase
- Lightweight construction
- Sufficient structural strength
- Flight controller mounting compatibility
- Motor mounting compatibility
- Propeller clearance

### Parameters to Finalize

- Frame size:
- Wheelbase:
- Material:
- Weight:
- Mounting pattern:

**Status:** Selection pending.

## 3. Brushless Motors

### Function

Brushless motors generate the thrust required for flight.

### Selection Criteria

- Motor size
- KV rating
- Maximum current
- Compatible battery voltage
- Compatible propeller size
- Thrust performance
- Mounting dimensions

### Important Considerations

Motor KV, propeller dimensions, battery voltage, and ESC current rating must be selected together.

A higher KV rating does not automatically mean better performance.

**Status:** Selection pending.

## 4. Electronic Speed Controller (ESC)

### Function

The ESC controls the speed of the brushless motors based on commands from the flight controller.

### Selection Criteria

- Compatible battery voltage
- Continuous current rating
- Burst current rating
- Supported motor-control protocol
- Cooling requirements
- Firmware compatibility
- Physical mounting dimensions

### Configuration

For a conventional quadcopter, a compatible 4-in-1 ESC is one possible option.

An individual ESC configuration may also be considered.

**Status:** Selection pending.


## 5. Flight Controller

### Function

The flight controller is the primary flight-control unit responsible for stabilization, attitude estimation, arming, motor mixing, and motor outputs.

It must support the selected ESC and provide a documented communication pathway for the ESP32 companion system.

### Selection Criteria

- Supported flight-control firmware
- Processor performance
- Onboard IMU
- ESC output support
- UART or another documented communication interface
- Telemetry access
- Mounting compatibility
- Power requirements
- Availability of firmware documentation and configuration tools

### Smartphone GCS Compatibility Requirements

Since the project uses a smartphone-based web GCS instead of purchasing a dedicated RC transmitter, flight-controller compatibility is a critical selection requirement.

The selected flight controller and firmware must be checked for:

1. A documented method for receiving external pilot-control inputs from the ESP32.
2. Support for the required roll, pitch, yaw, and throttle input channels.
3. A documented method for receiving available flight telemetry.
4. Supported arming and disarming control mechanisms.
5. Configurable communication-loss failsafe behaviour.
6. Compatibility with the ESP32's electrical interface and communication speed.
7. Firmware-specific configuration requirements and limitations.

**Important:** The presence of a UART port or telemetry support alone does not prove that external pilot-control inputs are supported.

The exact firmware protocol and command pathway must be verified from official documentation before hardware purchase or implementation.

### Firmware Candidates and Control-Link Decision

#### 1. ArduPilot Copter — Selected

**Decision: ArduPilot Copter is selected as the project's flight firmware.** Official ArduPilot documentation describes GCS-only Copter operation as possible, although it generally recommends an RC system as the primary control method. Our phone-based GCS objective remains, with a compatible RC system arranged for baseline testing and available as a backup during early evaluation. See `firmware/esp32/gcs/ARDUPILOT_INTEGRATION.md`.

ArduPilot provides documented support for:

- MAVLink-based external pilot inputs.
- Ground Control Station-based operation.
- Configurable communication-loss failsafes.
- Conventional RC receiver input alongside GCS control.

Its suitability for our racing-drone requirements, selected hardware, and smartphone-based control architecture must still be verified.

#### 2. Betaflight — Not Selected

ArduPilot Copter is the selected firmware platform. Betaflight remains only a comparison reference in the project's design history.

Betaflight is designed for racing-focused flight control.

However, its documented MSP control configurations have important limitations:

- MSP as the sole receiver is intended for bench or hardware-in-the-loop testing, not normal flight.
- Its documented flight-oriented MSP override configuration requires a physical RC receiver and pilot switches.

Therefore, it is not currently our preferred candidate for the planned smartphone-control architecture.

#### 3. Planned Control Architecture

Our intended architecture is:

Smartphone Web GCS
        |
      Wi-Fi
        |
      ESP32
        |
   MAVLink over UART
        |
 ArduPilot Flight Controller
        |
       ESC
        |
      Motors

The protocol decision is MAVLink over UART, with `MANUAL_CONTROL` as the preferred pilot-input message to validate. The exact UART, message acceptance and failsafe settings still require SITL and board-specific verification.

#### 4. Two-Stage Control Strategy

**Stage A — Initial RC Testing**

- Arrange a compatible RC transmitter and receiver for initial testing.
- Verify the flight controller, ESCs, motors, stabilization and failsafe.
- Establish a reliable baseline before introducing our custom controller.
- The arranged RC equipment is a testing aid, not the final primary control interface.

**Stage B — Custom Smartphone Web GCS**

- Develop our own mobile-friendly web application.
- Use a virtual joystick and throttle to provide pilot inputs.
- Send validated commands through the ESP32 to the flight controller.
- Display telemetry, battery information and connection status.
- Implement arming, disarming, supported flight modes and communication-loss handling.
- Validate the complete control pathway before controlled flight evaluation.

**Final project objective:** The smartphone Web GCS must become the primary pilot-control interface for AeroHero-UAV.

#### 5. Communication-Loss and Failsafe Requirements

- The ESP32 must detect stale smartphone commands and phone disconnection.
- It must never continue forwarding old joystick or throttle values as valid pilot input.
- The flight controller must have a separately configured and tested failsafe.
- ESP32 heartbeat behavior must not hide a disconnected smartphone from the flight controller.
- The arranged RC system must remain available as a backup during initial web-control evaluation, where compatible.
- Loss and recovery of both communication paths must be tested.
- Exact timeout values and failsafe actions must be selected after the hardware and firmware are finalized.

#### 6. Safety Boundaries

- The flight controller remains responsible for stabilization, arming checks, motor mixing and motor outputs.
- The ESP32 acts as a companion communication bridge and sensor controller.
- The smartphone GCS must not bypass flight-controller safety checks.
- Only one pilot-control source should be active at a time unless a properly designed control-arbitration system is implemented.
- No phone-controlled flight is permitted until simulation, bench validation and failsafe testing are complete.

### Final Selection Status

| Item | Current Decision | Status |
|---|---|---|
| Flight firmware | ArduPilot Copter | Selected |
| Flight controller board | Holybro Kakute H7 V2 recommended for compact racing form factor; Pixhawk 6C Mini alternative for Pixhawk-class redundancy | Final fit/availability verification pending |
| Smartphone Web GCS | Primary project control interface | Planned |
| ESP32 communication | MAVLink over UART | Planned; exact UART configuration pending |
| Arranged RC transmitter and receiver | Initial testing and backup | To be arranged |
| Pilot input | MAVLink MANUAL_CONTROL preferred for evaluation | Not implemented; SITL validation pending |

**Budget decision:** There is no fixed ₹7,000–₹8,000 cap now. Select hardware based on compatibility, safety and performance.\n\n**Board recommendation:** Holybro Kakute H7 V2 is the compact-racing candidate to evaluate first: ArduPilot documents an STM32H743, BMI270 IMU, BMP280 barometer, 2S–8S input, eight motor-capable PWM outputs, and six UARTs. It has no onboard compass, so add one only if the selected navigation setup requires it. Pixhawk 6C Mini offers a more conventional Pixhawk architecture with redundant IMUs and vibration isolation, but its form factor and port layout must be checked against the racing frame. The exact frame and mounting pattern are not yet selected, so neither board is marked as purchased or physically finalized.\n\nOfficial references: https://ardupilot.org/copter/docs/common-holybro-kakuteh7-v2.html and https://ardupilot.org/copter/docs/common-holybro-pixhawk6C.html\n\nDo not purchase flight-critical hardware until the complete compatibility, control-input and safety requirements have been checked.


## 6. LiPo Battery

### Function

The battery supplies electrical energy to the propulsion and electronic systems.

### Selection Criteria

- Cell count
- Nominal voltage
- Capacity
- Discharge rating
- Connector type
- Physical dimensions
- Weight
- Compatibility with ESC and motors

### Safety Requirements

- Use a compatible balance charger.
- Verify the manufacturer's charging specifications.
- Never use swollen or damaged batteries.
- Check voltage and polarity before connection.

**Status:** Selection pending.

## 7. Propellers

### Function

Propellers convert motor rotation into thrust.

### Selection Criteria

- Diameter
- Pitch
- Blade count
- Material
- Motor compatibility
- Frame clearance
- Correct rotation direction

The propeller selection must match the motor and battery configuration.

**Status:** Selection pending.

## 8. ESP32 Development Board

### Function

The ESP32 acts as a companion embedded controller.

### Selection Criteria

- Wi-Fi support
- GPIO availability
- I2C support
- UART support
- USB programming interface
- Power requirements
- Board dimensions

### Planned Applications

- Sensor interfacing
- Telemetry
- Wireless communication
- Experimental data processing

**Status:** Selection pending.

## 9. MPU6050

### Function

The MPU6050 measures acceleration and angular velocity.

### Selection Criteria

- I2C compatibility
- Module voltage requirements
- Sensor condition
- Mounting options
- Library compatibility

**Planned Applications:**
- Sensor testing
- Calibration
- Filtering
- Orientation estimation experiments

**Status:** Available or to be confirmed.

## 10. Ultrasonic Sensor

### Function

The ultrasonic sensor measures distance using ultrasonic sound waves.

### Selection Criteria

- Measurement range
- Operating voltage
- Trigger and echo interface
- Response time
- Environmental limitations

### Compatibility Warning

Some ultrasonic modules provide a 5 V echo signal. ESP32 GPIO is not 5 V tolerant, so appropriate level shifting or voltage reduction must be used.

**Status:** Available or to be confirmed.

## 11. Buck Converter

### Function

A buck converter reduces a higher DC voltage to a lower regulated DC voltage.

### Selection Criteria

- Input voltage range
- Output voltage
- Continuous current capacity
- Efficiency
- Thermal performance
- Output stability

The output voltage must match the requirements of the connected electronics.

**Status:** Selection pending.

## 12. Buzzer and Connectors

### Buzzer

Used for status indication and alerts where supported.

### Connectors and Wires

Selection must consider:
- Current capacity
- Wire gauge
- Connector compatibility
- Insulation quality
- Mechanical reliability

**Status:** Selection pending.

## 13. Compatibility Checklist

Before finalizing the hardware:

- [ ] Frame and motor mounting compatibility
- [ ] Motor and propeller compatibility
- [ ] Motor and battery compatibility
- [ ] ESC voltage and current compatibility
- [ ] Flight controller and ESC protocol compatibility
- [ ] Flight controller mounting compatibility
- [ ] Battery and connector compatibility
- [ ] Regulator voltage and current compatibility
- [ ] ESP32 and sensor logic-level compatibility
- [ ] Total weight and thrust suitability
- [ ] Complete budget verification

## 14. Final Selection Record

| Component | Selected Model | Reason | Status |
|---|---|---|---|
| Frame | TBD | Pending comparison | Pending |
| Motors | TBD | Pending comparison | Pending |
| ESC | TBD | Pending comparison | Pending |
| Flight Controller | TBD | Pending comparison | Pending |
| Battery | TBD | Pending comparison | Pending |
| Propellers | TBD | Pending comparison | Pending |
| ESP32 | TBD | Pending confirmation | Pending |
| Sensors | TBD | Pending confirmation | Pending |

---

**Project:** AeroHero-UAV  
**Document:** Component Selection Guide  
**Version:** 1.0
