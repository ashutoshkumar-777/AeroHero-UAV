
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
| Frame | TBS Source One V5.1 5-inch X frame, 226 mm wheelbase, 30.5 × 30.5 mm stack | Recommended baseline; user confirmation pending |
| Flight controller board | Holybro Kakute H7 V1.5 recommended compact-racing candidate; Pixhawk 6C Mini alternative for Pixhawk-class redundancy | Compatible mounting target; final board/revision confirmation pending |
| Smartphone Web GCS | Primary project control interface | Planned |
| ESP32 communication | MAVLink over UART | Planned; exact UART configuration pending |
| Arranged RC transmitter and receiver | Initial testing and backup | To be arranged |
| Pilot input | MAVLink MANUAL_CONTROL preferred for evaluation | Not implemented; SITL validation pending |

**Budget decision:** There is no fixed ₹7,000–₹8,000 cap now. Select hardware based on compatibility, safety and performance.

**Board recommendation:** Holybro Kakute H7 V1.5 is the preferred compact-racing candidate to evaluate first. The current manufacturer specification lists an STM32H743 at 480 MHz, ICM-42688-P IMU, SPA06 barometer, eight motor outputs plus an LED output, six UARTs (UART2 is used internally for Bluetooth), 3S–8S battery input, and a 30.5 × 30.5 mm mounting pattern. The board has no onboard compass; an external compass is available over I2C if the selected navigation setup requires one. Holybro lists an ArduPilot firmware target named `KakuteH7` (4.2.0 and newer). The V2 variant appears out of stock in the Indian listings checked, while V1.5 is listed by Indian distributors; stock and price must be reconfirmed before purchase.

Pixhawk 6C Mini remains the alternative if Pixhawk-class redundancy and vibration isolation are prioritized over compactness. The proposed frame baseline is the TBS Source One V5.1: 5-inch prop class, 226 mm wheelbase, 30.5 × 30.5 mm and 20 × 20 mm stack mounting, 6 mm arms and approximately 123.5 g frame weight. It physically matches the Kakute H7 V1.5's 30.5 × 30.5 mm pattern on paper. This 5-inch frame/FC pairing is a recommendation pending user confirmation and a final frame/stack clearance check, not a purchase.

Frame listing (India): https://fioparts.com/products/tbs-source-one-v5-1-5-inch-frame-kit
Official references:
- https://holybro.com/collections/fpv-electronics/products/kakute-h7
- https://ardupilot.org/copter/docs/common-holybro-kakuteh7.html
- https://ardupilot.org/copter/docs/common-holybro-pixhawk6C.html

India availability snapshots (not a guarantee of current stock):
- https://shop.vebixautomation.com/categories/holybro-fpv-electronics
- https://fioparts.com/shop/holybro-pixhawk-flight-controllers

Do not purchase flight-critical hardware until the frame mounting pattern, ESC, power wiring, UART pinout and safety requirements have been checked.