# AeroHero-UAV — ESP32 Firmware Communication Architecture

## 1. Purpose and Status

This document defines the planned software boundary between the smartphone Web Ground Control Station (Web GCS), the ESP32 companion controller, and the dedicated flight controller (FC).

It is a design specification, not evidence of an implemented or flight-tested control system. ArduPilot Copter and MAVLink over UART are selected; the exact FC board, UART configuration, firmware version, command rates and failsafe parameters remain to be verified.

## 2. System Responsibilities

The planned communication path is:

`Phone browser ⇄ Wi-Fi / WebSocket ⇄ ESP32 ⇄ verified FC interface ⇄ Flight Controller`

The responsibilities are deliberately separated:

- **Phone Web GCS:** pilot interface and display of connection state and telemetry.
- **ESP32:** web communication, command parsing and validation, freshness monitoring, external sensor acquisition, and telemetry bridging.
- **Flight controller:** flight estimation, stabilization, arming checks, configured failsafe actions, motor mixing, and motor outputs.
- **ESCs and motors:** propulsion, commanded by the FC through its supported outputs.

The ESP32 must not directly drive motors, generate motor outputs, or replace the FC's flight-control functions.

## 3. Logical Communication Channels

| Channel | Direction | Purpose |
|---|---|---|
| Web GCS session | Phone ⇄ ESP32 | Session and connection state |
| Pilot-input messages | Phone → ESP32 | Validated pilot requests |
| GCS telemetry | ESP32 → Phone | FC telemetry, external sensors, diagnostics |
| FC command interface | ESP32 → FC | Only commands supported by selected FC |
| FC telemetry interface | FC → ESP32 | FC status and available telemetry |

The phone-to-ESP32 link is planned to use Wi-Fi and WebSocket for continuous communication. HTTP may serve the web interface and configuration endpoints. ArduPilot Copter is the selected flight firmware. The exact flight-controller board, UART pinout, baud rate, system IDs and failsafe parameters remain to be verified before the MAVLink adapter is enabled.

MAVLink over UART is the selected integration protocol for ArduPilot Copter. A receive-only MAVLink parser now decodes heartbeat, attitude, system/battery status and global position. It is compile-time disabled until the exact FC board, UART pins, logic levels and baud rate are verified. The planned pilot-input message is `MANUAL_CONTROL`; its transmitter and all flight-command forwarding remain unimplemented and locked.

## 4. Phone Message Validation

Every phone-originated message must be treated as untrusted input, even when it arrives over the expected Wi-Fi network.

Before forwarding a pilot request, the ESP32 should:

1. Verify that the intended GCS session is active.
2. Parse the message using a defined schema.
3. Reject malformed, incomplete, oversized, or unknown message types.
4. Reject NaN, infinity, and values outside the configured limits.
5. Confirm that the requested function is supported by the selected FC interface.
6. Check message sequence and freshness.
7. Check that the GCS control link and FC link are both in an acceptable state.
8. Apply the active control-source policy.
9. Forward only the validated request.
10. Report rejection or communication status to the GCS.

The exact schema, value limits, update rates, and allowed modes must be derived from the selected FC documentation and verified configuration. They must not be guessed before hardware selection.

### 4.1 Message Ordering and Freshness

The planned protocol should include a monotonically increasing sequence number for pilot-input messages.

The ESP32 should use its own local receive time to determine how recently a valid message arrived. A phone timestamp may be useful for diagnostics, but must not be the sole freshness check because phone clocks can be inaccurate.

The current implementation enforces one active browser pilot session, rejects duplicate/out-of-order sequence numbers, expires sessions after missed keepalives, resets browser axes/throttle to neutral on disconnect or session loss, and reports pilot-input freshness. The browser sends a session ping every 1 second; the ESP32 expires the session after 3.5 seconds without a ping. The 500 ms pilot-input freshness value is a UI diagnostic only and is not a flight failsafe. All pilot commands are still rejected because the FC adapter is locked. A future forwarding implementation must reject expired commands and must never continue forwarding an old joystick or throttle value as fresh pilot input.

The final timeout must be selected and validated for the actual control protocol, FC firmware, and test setup.

## 5. Separate Link-Health States

The ESP32 must track the phone link and FC link separately. A healthy FC serial connection does not prove that the phone pilot is connected; a connected phone does not prove that the FC is responding.

The minimum conceptual states are:

- **GCS disconnected:** no active phone session.
- **GCS connected, no fresh input:** session exists but pilot-input freshness requirement is not met.
- **GCS active:** session is active and valid pilot input is arriving within the configured freshness limit.
- **FC disconnected:** expected FC communication is unavailable or timed out.
- **FC connected:** expected FC communication is available and valid.
- **Control unavailable:** any required link or safety condition is not satisfied.

The implementation should expose these states clearly to the Web GCS. A single generic “connected” indicator is insufficient.

## 6. Phone Disconnect and Heartbeat Rules

A phone link can fail because of Wi-Fi interference, browser suspension, phone shutdown, or loss of network connectivity. The current Web GCS sends a ping every 1 second; the ESP32 expires the pilot session after 3.5 seconds without a ping.

When the phone session closes, its keepalive expires, or the 20 Hz pilot-input stream becomes stale, the ESP32 must:

- Mark the GCS pilot link unavailable.
- Stop forwarding stale pilot commands.
- Discard queued commands that are no longer fresh.
- Avoid automatically substituting a previously stored throttle or joystick value.
- Avoid automatically arming or restoring control on reconnection.
- Stop sending GCS heartbeat when the 20 Hz pilot-input stream is stale; the 1 Hz browser session ping is not a substitute for fresh pilot input.
- Ensure the FC can detect loss of the required GCS/pilot input.

**Critical requirement:** If the selected FC uses a heartbeat or GCS failsafe, the ESP32 must not continue sending a healthy pilot/GCS heartbeat after the phone link is lost or pilot input has expired. A companion process that keeps a heartbeat alive can accidentally conceal the loss of the actual pilot.

The FC's independent failsafe must be configured and tested using the selected firmware's documented procedure. Its timeout and action depend on the final FC and control architecture; this document does not prescribe a universal value.

The ESP32's link monitor is not a replacement for the FC failsafe.

## 7. FC Communication Loss

If communication between ESP32 and FC is lost:

- Mark FC telemetry unavailable or stale.
- Stop forwarding commands and report the link fault.
- Do not claim a command was accepted or executed merely because it was sent.
- Do not automatically arm or restore control after reconnection.
- Keep the FC's own safety mechanisms operational.

The final implementation must define how FC message validity, timeout, and recovery are detected using the selected protocol. It must also test that a restarted ESP32 cannot accidentally restore an old command stream.

## 8. Arming, Disarming, and Control Source

Arming and mode changes are high-consequence requests.

- The ESP32 may forward only documented FC-supported requests.
- The FC must enforce its own arming checks.
- A WebSocket acknowledgement is not proof that the FC accepted or executed a request.
- A disarm request should be forwarded promptly when supported, but a phone-based emergency disarm request is not a substitute for an independent failsafe.
- Reconnection must not auto-arm or replay previous pilot inputs.
- Only one pilot-control source may be active at a time unless a deliberate source-arbitration design has been implemented and validated.

An arranged RC transmitter/receiver may be used for the initial baseline tests. The smartphone Web GCS remains the planned primary interface. The exact RC-to-GCS transition and source-selection method must be decided after FC selection.

## 9. Telemetry Path

The ESP32 may send the phone only telemetry that it actually receives and can identify.

Potential data includes:

- FC connection and system status.
- Supported attitude, altitude, mode, and battery data.
- External MPU6050 measurements.
- External ultrasonic measurements.
- Sensor validity and diagnostics.
- GCS and FC communication health.

Data should include validity or freshness information where appropriate. Missing or stale measurements must not be presented as current valid readings.

The Web GCS should separately show:
- Phone-to-ESP32 session state.
- ESP32-to-FC communication state.
- Freshness/availability of telemetry.
- Active pilot-control source, when known.

## 10. Network and Application Security

The control interface is intended for controlled local testing, not unrestricted public internet exposure.

- Do not expose the drone control endpoint to the public internet.
- Do not hard-code reusable credentials or tokens in source code.
- Restrict control access to the intended pilot session and network.
- Validate all incoming commands regardless of their apparent origin.
- Reject unexpected message types and oversized payloads.
- Do not log credentials or secrets.
- Define session authentication and access protection before enabling real control commands.

A Wi-Fi password alone does not replace application-level validation and flight-controller safety checks.

## 11. Planned Verification Sequence

All initial integration and motor-command tests must be performed with propellers removed.

1. Test phone-to-ESP32 connection and session-state reporting without FC control.
2. Test message parsing, type/range checks, sequence handling, and stale-message rejection.
3. Test browser suspension, phone shutdown, Wi-Fi loss, and reconnect behavior.
4. Verify that old commands are discarded and reconnection cannot auto-arm.
5. Test ESP32 restart and FC communication loss.
6. Select the FC and verify its exact firmware and documented control/telemetry interface.
7. Verify the receive-only MAVLink telemetry decoder on the selected board, then implement the separate MANUAL_CONTROL transmitter behind a safety gate.
8. Verify that the ESP32 cannot mask loss of the phone pilot link through an FC heartbeat.
9. Test the FC's independent failsafe using its documented procedure.
10. Validate the end-to-end system in simulation and propeller-off bench tests before considering controlled flight evaluation.

A connected web page, successful serial transmission, or received heartbeat alone does not demonstrate that the control path is safe.

## 12. Implementation Status

| Item | Status |
|---|---|
| Sensor acquisition and diagnostics | Source modules present; full build/hardware verification pending |
| Wi-Fi access point and HTTP GCS hosting | Initial implementation committed; hardware test pending |
| Mobile Web GCS frontend | Initial UI committed; phone-browser test pending |
| WebSocket message parser and range/sequence checks | Implemented; host-side input mapping tests pass in CI |
| Sensor telemetry serialization | Initial implementation committed; hardware test pending |
| Phone/FC link monitoring | Phone keepalive implemented; FC heartbeat decoder available but disabled pending UART verification |
| ArduPilot MAVLink telemetry | Receive-only heartbeat, attitude, battery and position decoder implemented; disabled by default |
| FC pilot-command adapter | Locked stub; exact board/UART/control-source/failsafe configuration pending |
| End-to-end flight-control forwarding | Not implemented and intentionally disabled |
| Single active browser pilot session | Implemented in WebSocket backend |
| ArduPilot MANUAL_CONTROL host mapping tests | Implemented; CI passed |
| Web GCS JavaScript syntax validation | Passed in CI at commit `c20d26f`; UI reset and Copter-mode display passed at commit `39eff50`; latest BATTERY_STATUS decoder change pending rerun |
| Loopback-only ArduPilot SITL MANUAL_CONTROL test | Harness added; SITL execution pending |
| Python SITL harness syntax | Passed in CI at commit `3f73b1d`; SITL execution pending |
| ESP32 firmware and LittleFS build | Passed in CI at commit `c20d26f`; latest UI changes pending rerun |
| Physical hardware validation | Pending |

---

**Project:** AeroHero-UAV  
**Document:** ESP32 Firmware Communication Architecture  
**Version:** 1.3  
**Status:** Design specification with initial Web GCS implementation; FC integration and hardware validation pending
