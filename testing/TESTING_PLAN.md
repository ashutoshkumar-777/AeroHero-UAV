# AeroHero-UAV — Drone Testing Plan

**Document:** Testing Plan  
**Version:** 1.0  
**Status:** Initial testing strategy

## 1. Purpose

This document defines the staged testing procedure for AeroHero-UAV.

Testing will begin with an arranged conventional RC remote to establish that the drone's hardware and flight controller operate correctly.

After baseline testing, we will develop and integrate our own smartphone-based Web Ground Control Station (Web GCS) to control the drone.

**Important project decision:** The RC remote is intended for initial testing and backup during development. The final project objective remains controlling the drone through our custom smartphone web application.

## 2. Overall Testing Strategy

We will follow two major testing stages:

### Stage A — Conventional RC Baseline Testing

Use an arranged, compatible RC transmitter and receiver to:

- Verify the flight controller configuration.
- Check ESC and motor operation.
- Verify motor order and rotation direction.
- Test stabilization and arming behavior.
- Validate the configured failsafe.
- Establish a controlled baseline for the drone's flight performance.

### Stage B — Custom Smartphone Web GCS Testing

After the baseline tests:

- Develop the mobile-friendly web interface.
- Establish communication between the phone and ESP32.
- Integrate the ESP32 with the flight controller through a verified protocol.
- Implement joystick, throttle, arming and disarming requests.
- Display telemetry and connection status.
- Validate communication-loss behavior.
- Gradually test the web controller, retaining an independent safety backup where appropriate.

## 3. Phase 0 — Pre-Test Inspection

Before powering the complete drone:

- Inspect the frame and motor mounts.
- Check wiring, solder joints and connectors.
- Verify battery voltage and compatibility.
- Check ESC and flight-controller power requirements.
- Verify ESP32 and sensor voltage compatibility.
- Check that the flight controller and firmware are compatible with the intended control architecture.

**Pass criteria:** No visible damage, wiring faults, polarity errors or unresolved electrical compatibility issues.

## 4. Phase 1 — Flight Controller and RC Bench Testing

Use the arranged RC equipment with the compatible flight controller.

**All propellers must be removed.**

Tests:

1. Power on the flight controller.
2. Verify that the RC receiver is detected.
3. Verify the transmitter's control channels.
4. Check arming and disarming behavior.
5. Verify ESC detection and configuration.
6. Check motor order and rotation direction.
7. Verify that the flight controller reports sensor and configuration errors correctly.
8. Test the configured RC-loss failsafe using an appropriate bench procedure.

**Pass criteria:** Correct channel mapping, reliable receiver connection, correct motor configuration and verified failsafe behavior.

## 5. Phase 2 — Controlled RC Flight Baseline

This phase is permitted only after successful bench testing.

Requirements:

- Use an appropriate open testing area.
- Follow applicable flight regulations and operating restrictions.
- Have an experienced pilot supervise and operate the initial flights.
- Inspect the battery, frame, propellers and electronics before each flight.
- Keep spectators away from the operating area.
- Confirm that the configured failsafe is appropriate and tested.

Record:

- Flight stability.
- Control responsiveness.
- Battery behavior.
- Motor and ESC behavior.
- Unexpected vibrations or heating.
- Any connection or configuration problems.

**Pass criteria:** The drone demonstrates predictable, stable operation under the conventional RC control setup.

No racing or aggressive manoeuvres are part of this baseline phase.

## 6. Phase 3 — Web GCS Development and Bench Testing

Once the baseline setup is established, begin development of our custom phone remote.

Planned features:

- Mobile-friendly browser interface.
- Virtual joystick.
- Throttle control.
- Arm and disarm requests.
- Supported flight-mode selection.
- Battery and telemetry display.
- Connection status.
- Emergency disarm request.
- Communication diagnostics.

Communication architecture:

Smartphone Web GCS → Wi-Fi/WebSocket → ESP32 → Verified flight-controller interface → Flight Controller

Testing requirements:

1. Verify that the phone can connect to the ESP32.
2. Verify that the web interface sends valid commands.
3. Reject invalid, malformed or out-of-range inputs.
4. Detect stale commands and smartphone disconnection.
5. Confirm that the ESP32 does not keep forwarding old control values.
6. Verify telemetry reception and display.
7. Test communication-loss behavior.
8. Test arming and disarming restrictions.

**All initial motor and command-integration tests must be performed with propellers removed.**

## 7. Phase 4 — Web GCS Control Validation

Before any phone-controlled flight:

- Confirm that the selected flight controller supports the intended external pilot-input method.
- Verify the communication protocol and firmware configuration.
- Validate command limits and input mapping.
- Verify arming checks and emergency procedures.
- Test communication-loss and recovery behavior.
- Verify the flight controller's independent failsafe.
- Run the loopback-only ArduPilot SITL `MANUAL_CONTROL` acceptance test and confirm the configured pitch RC channel changes in `RC_CHANNELS`.
- Verify GCS heartbeat-loss failsafe behavior and recovery in SITL.
- Verify MAVLink-input timeout and conventional RC takeover behavior in SITL.
- Test the complete control pathway in simulation and controlled bench conditions.

Only one pilot-control source should be active at a time unless a properly designed and verified control-arbitration system is implemented.

During initial evaluation of web control, the arranged RC equipment should remain available as an independent backup where compatible.

**No phone-controlled flight is permitted until all required safety checks have passed.**

## 8. Phase 5 — Controlled Web-Controlled Flight Evaluation

After successful simulation and bench validation:

- Conduct initial tests in an appropriate controlled area.
- Have an experienced pilot supervise.
- Keep the compatible RC backup available for takeover.
- Begin with conservative control limits.
- Verify responsiveness and communication stability.
- Monitor telemetry, battery and failsafe behavior.
- Stop testing if unexpected behavior occurs.

Do not attempt racing performance tests until the web-control system has demonstrated reliable and repeatable operation.

## 9. Safety Rules

- Never install propellers during initial electronics and motor testing.
- Never approach rotating propellers.
- Never rely on Wi-Fi connectivity alone for flight safety.
- Never allow stale joystick or throttle values to remain active after communication loss.
- Never bypass flight-controller arming checks or failsafes.
- Use a compatible LiPo balance charger and follow battery manufacturer instructions.
- Do not perform uncontrolled live-flight communication-loss experiments.
- Follow applicable Indian drone regulations and airspace restrictions.

## 10. Test Record

For every test, record:

| Field | Details |
|---|---|
| Test ID | |
| Date | |
| Testing phase | |
| Hardware configuration | |
| Firmware version | |
| Test objective | |
| Expected result | |
| Actual result | |
| Pass / Fail | |
| Problems observed | |
| Corrective action | |

## 11. Completion Criteria

The project testing process will be considered complete only when:

- The drone passes its RC baseline tests.
- The smartphone Web GCS communicates reliably with the ESP32.
- The ESP32 communicates correctly with the selected flight controller.
- Pilot inputs are correctly mapped and validated.
- Telemetry is displayed correctly.
- Communication-loss behavior is verified.
- Independent failsafe behavior is verified.
- Controlled phone-based flight evaluation is successful.
- The complete system is documented and repeatably testable.

---

**Project:** AeroHero-UAV  
**Primary Control Goal:** Custom Smartphone Web GCS  
**Initial Testing Method:** Arranged RC Transmitter and Receiver
