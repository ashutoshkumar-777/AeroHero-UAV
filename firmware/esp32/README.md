# ESP32 Firmware

## 1. Overview

This directory contains the firmware for the ESP32 companion system of AeroHero-UAV.

The ESP32 is a companion computer and communications bridge. Its planned responsibilities are:

- Acquire supplementary data from external sensors.
- Host or support the smartphone-based Web Ground Control Station (Web GCS).
- Receive and validate pilot-input requests from the phone.
- Forward only supported, valid, fresh requests through a verified flight-controller interface.
- Receive available flight-controller telemetry.
- Send telemetry and connection status back to the phone.
- Detect communication faults and avoid forwarding stale pilot inputs.

**The ESP32 is not the flight controller.** The dedicated flight controller (FC) remains responsible for onboard-IMU-based stabilization, arming checks, failsafe behavior, motor mixing, and motor outputs. The ESP32 must never directly drive the propulsion motors or replace these flight-critical functions.

The architecture described here is a development plan. The Web GCS control path and flight-controller interface are not yet implemented or hardware-validated.

## 2. Firmware Objectives

The firmware development aims to achieve:

- MPU6050 external sensor integration for experiments.
- Ultrasonic distance measurement for experiments.
- Combined sensor-data acquisition.
- Sensor calibration and filtering.
- Serial-based debugging and diagnostics.
- Wi-Fi connectivity for the smartphone Web GCS.
- A defined WebSocket message interface for pilot requests and telemetry.
- Input validation, command freshness checks, and connection-state monitoring.
- Communication with a compatible flight controller after its hardware, firmware, and protocol are selected and verified.
- Clear separation between sensor tasks, GCS communication, and flight-controller communication.

## 3. System Boundary and Control Ownership

The planned pilot-command path is:

`Phone browser → Wi-Fi / WebSocket → ESP32 → verified FC interface → Flight Controller`

The telemetry path is:

`Flight Controller / external sensors → ESP32 → Wi-Fi / WebSocket → Phone browser`

Responsibilities are separated as follows:

| Component | Responsibility |
|---|---|
| Smartphone Web GCS | Pilot interface, control requests, telemetry display |
| ESP32 | Web communication, validation, freshness monitoring, external sensors, telemetry bridge |
| Flight controller | Stabilization, arming logic, failsafe, motor mixing, motor outputs |
| ESCs and motors | Propulsion |

The ESP32 may forward only control functions explicitly supported by the selected flight-controller firmware and interface. It must not generate motor commands independently.

The external MPU6050 connected to the ESP32 is for supplementary learning and sensor experiments. The FC's onboard IMU remains the source used by its flight estimator unless a future, separately reviewed design explicitly changes that arrangement.

## 4. Planned Firmware Modules

The integrated firmware should be organized into independent modules. These are architectural responsibilities, not a claim that all modules already exist.

| Module | Responsibility |
|---|---|
| Sensor manager | Initialize and read external sensors |
| Sensor diagnostics | Track sensor validity and faults |
| GCS server | Serve the web interface and manage phone sessions |
| GCS message parser | Parse incoming messages and reject malformed data |
| Command validator | Check allowed command types, ranges, state, and freshness |
| Link monitor | Track phone connection and recent valid pilot input |
| FC interface | Encode/decode the selected FC protocol |
| Telemetry manager | Combine supported FC telemetry and external sensor data |
| Logger | Record state changes, rejected messages, and communication faults |

The implementation should avoid long blocking delays in communication and control-related tasks. Sensor polling must not prevent timely processing of communication state changes.

## 5. Phone Command Handling

The phone sends pilot-input requests to the ESP32. These are requests, not direct motor commands.

Before forwarding a request, the ESP32 must:

1. Confirm that a phone GCS session is connected.
2. Parse the message and verify its structure and message type.
3. Reject missing, malformed, non-finite, or out-of-range values.
4. Verify that the requested function is supported by the selected FC interface.
5. Check that the request is fresh and has not been replayed or superseded.
6. Check that the control source is currently authorized.
7. Forward the validated request through the selected FC interface.
8. Report the resulting communication or rejection status to the GCS.

Exact input ranges, allowed flight modes, message fields, and update rates must be specified only after the FC and its firmware are selected. The ESP32 must not invent support for a command that the FC does not implement.

### Command freshness

The implementation should use a monotonically increasing sequence number or equivalent ordering mechanism for phone control messages. The ESP32 should record its own receive time and reject duplicated, out-of-order, or expired requests according to a timeout selected and tested for the final system.

A phone-provided timestamp alone is not sufficient to establish freshness because the phone clock may be inaccurate or manipulated.

If fresh valid pilot input stops arriving, the ESP32 must stop forwarding old control values as if they were new. It must enter a defined communication-loss state and ensure that the FC is allowed to detect the loss of the required control/GCS input.

## 6. Phone-Link Monitoring and Flight-Controller Failsafe

There are separate communication links to monitor:

- Phone browser ↔ ESP32 over Wi-Fi.
- ESP32 ↔ flight controller over the selected wired or supported interface.

The ESP32 must distinguish a healthy phone link from a healthy FC link. One must not be used as proof of the other.

### Phone disconnect

A phone disconnect may occur because of Wi-Fi loss, browser suspension, phone shutdown, or application failure.

When the phone link or fresh pilot input is lost:

- Mark the GCS control link as unavailable.
- Stop forwarding stale pilot inputs.
- Do not silently substitute neutral, maximum, or previously stored control values unless a specifically reviewed FC protocol requires a defined safe representation.
- Do not automatically arm or resume control when the phone reconnects.
- Do not replay queued commands after reconnection.
- Ensure that any FC-side heartbeat or GCS-link indication does not falsely claim that the pilot link is healthy.

**Critical heartbeat rule:** The ESP32 must not keep sending a healthy GCS/pilot heartbeat to the FC after the phone has disconnected or fresh pilot input has expired. Otherwise, the FC may believe the pilot-control link is still available and fail to trigger its configured failsafe.

### Flight-controller communication loss

If the ESP32 loses communication with the FC:

- Mark FC telemetry and command forwarding as unavailable.
- Stop treating the FC as responsive.
- Do not claim that a command was accepted or executed.
- Do not automatically arm or resume control after reconnection.
- Preserve the FC's independent safety mechanisms.

The selected FC must be configured and tested to handle the relevant loss-of-control or GCS communication condition independently. The correct timeout and action depend on the chosen FC firmware and control method; they must not be guessed in this document.

The ESP32 watchdog and the FC failsafe serve different purposes. The ESP32 detects and reports companion/link faults; the FC remains responsible for flight-critical failsafe action.

## 7. Arming, Disarming, and Control-Source Rules

- Arming requests must be passed only through a documented FC-supported mechanism.
- The FC must enforce its own arming checks.
- The ESP32 must not treat a successful WebSocket send as proof that the aircraft armed or disarmed.
- Disarm requests should be forwarded promptly when supported, but a phone-based emergency disarm request is not a substitute for independent failsafe behavior.
- Reconnection must never cause automatic arming or restoration of a previous throttle/joystick value.
- Only one pilot-control source should be active at a time unless an explicit control-arbitration design is implemented and validated.
- The active source and control state should be visible to the pilot.

The RC transmitter/receiver may be used for the initial baseline stage. The smartphone Web GCS remains the planned primary control interface. The exact transition and source-selection mechanism must be decided after FC selection.

## 8. Telemetry Handling

The ESP32 should forward only data that it actually receives and can identify.

Potential telemetry includes:

- FC connection and system status.
- Supported attitude, altitude, and flight-mode data.
- Battery voltage or other battery data when supplied by compatible hardware.
- External MPU6050 measurements.
- External ultrasonic distance measurements.
- GCS connection state and communication diagnostics.

Telemetry should include validity or availability information where needed. Missing or stale data must not be displayed as current valid measurements.

The Web GCS should distinguish at least:
- Phone-to-ESP32 connection state.
- ESP32-to-FC connection state.
- Availability and freshness of telemetry.
- Active pilot-control source, when known.

## 9. Security and Network Boundaries

The Web GCS is intended for controlled local testing, not unrestricted public internet access.

- Do not expose the drone control endpoint to the public internet.
- Do not hard-code reusable passwords, tokens, or private credentials into source code.
- Restrict control access to the intended pilot session and network.
- Validate every received command even if it comes from an apparently trusted browser.
- Reject unexpected message types and oversized or malformed payloads.
- Avoid logging secrets or credentials.
- Define authentication and session protection before enabling real control commands.

A Wi-Fi password alone does not replace application-level command validation and safety checks.

## 10. Development and Validation Order

The following stages keep the implementation incremental:

1. Continue sensor firmware development and verify existing sensor modules.
2. Define and test the phone-to-ESP32 message format without connecting it to motor control.
3. Implement the Web GCS server and connection-state reporting.
4. Implement message parsing, range checks, sequence handling, and stale-command rejection.
5. Test phone disconnect, browser suspension, Wi-Fi loss, and ESP32 restart with propellers removed.
6. Select the FC only after comparing hardware, firmware, and supported interfaces.
7. Document the exact FC protocol, supported commands, telemetry, and failsafe behavior.
8. Implement the FC interface and telemetry parser.
9. Verify FC communication loss and ensure the ESP32 cannot mask loss of the phone link.
10. Validate the complete control path in simulation and propeller-off bench tests before considering controlled flight evaluation.

No flight-control integration should be considered complete merely because the ESP32 can exchange serial data or the web page displays a connected indicator.

## 11. Current Implementation Status

| Capability | Status |
|---|---|
| External sensor acquisition modules | Present in source; hardware validation pending |
| Sensor diagnostics and logging | Present in source; integration/build verification pending |
| Wi-Fi GCS server | Planned |
| Phone command parser and validator | Planned |
| Stale-command and phone-link monitor | Planned |
| Flight-controller interface | Pending FC and protocol selection |
| FC telemetry bridge | Planned |
| End-to-end Web GCS control | Not implemented |
| Simulation and communication-loss validation | Pending |

The current `main.cpp` initializes the sensor manager, reads external sensor data, updates diagnostics, and logs readings. It does not yet implement the Web GCS or flight-controller command path.

## 12. Safety Boundary

- Keep propellers removed during firmware, communication, and motor-output bench tests.
- Do not connect motors directly to ESP32 GPIO pins.
- Do not use the ESP32 as a substitute flight controller.
- Do not rely on Wi-Fi alone to maintain safe flight.
- Keep the FC's independent failsafe operational and test it using the selected firmware's documented procedure.
- Do not perform phone-controlled flight until simulation, propeller-off integration, communication-loss tests, and a controlled evaluation plan have been completed.

---

**Project:** AeroHero-UAV  
**Document:** ESP32 Firmware Architecture  
**Version:** 1.0  
**Status:** Planned architecture; implementation pending
