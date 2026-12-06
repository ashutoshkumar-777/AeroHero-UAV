
# AeroHero-UAV — Component Selection Guide

## 1. Introduction

This document defines the technical requirements and selection criteria for the major components of AeroHero-UAV.

The objective is to select components that provide suitable performance, reliability, compatibility, and safety within the project budget.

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

### Firmware Candidates

- Betaflight: Candidate for racing-focused flight control. External control-input compatibility must be verified for the selected version and hardware.
- ArduPilot: Candidate for evaluating documented MAVLink-based control and telemetry capabilities. Its suitability for the intended racing application must also be evaluated.

These are candidates, not finalized selections.

### Safety Requirements

- Flight stabilization and motor outputs must remain under the flight controller.
- The ESP32 must not directly generate motor-control signals.
- The flight controller must retain independent failsafe behaviour.
- Loss of the smartphone Wi-Fi connection must not result in uncontrolled motor operation.

### Final Selection Status

**Status:** Pending protocol and hardware compatibility verification.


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
