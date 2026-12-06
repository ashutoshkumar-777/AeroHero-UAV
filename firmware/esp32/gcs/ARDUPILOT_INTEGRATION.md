# AeroHero-UAV — ArduPilot Copter Integration Plan

## 1. Decision

**Flight firmware selected: ArduPilot Copter.**

ArduPilot is the selected flight-control platform for this project. The exact flight-controller board and hardware revision are still pending final procurement verification.

The ESP32 remains a companion computer and Wi-Fi bridge. It is not a flight controller and must never generate motor outputs.

## 2. Intended architecture

```text
Smartphone browser (Web GCS)
          |
       Wi-Fi
          |
ESP32 WebSocket / validation layer
          |
      UART / MAVLink
          |
ArduPilot Copter flight controller
          |
     ESC outputs
          |
        Motors
```

ArduPilot owns attitude estimation, stabilization, arming checks, flight modes, failsafes, motor mixing, and motor outputs. The phone UI sends pilot intent; it does not perform stabilization.

## 3. MAVLink pilot-input approach

ArduPilot's developer documentation describes two MAVLink pilot-input mechanisms:

- `MANUAL_CONTROL`: normalized pitch, roll, thrust, and yaw axes. This is the preferred message to evaluate for the phone joystick because it avoids PWM channel scaling and channel mapping.
- `RC_CHANNELS_OVERRIDE`: channel-value override. This is an alternative only if the selected firmware, receiver setup, channel mapping, and override timeout are explicitly configured and tested.

ArduPilot's current developer documentation states that MAVLink pilot-input messages are filtered using the sender system ID and the GCS identity configuration. Verify `MAV_GCS_SYSID` and `MAV_OPTIONS` for the selected firmware; if the GCS-ID filter is enabled, the ESP32's MAVLink source system ID must be in the accepted range. Do not guess IDs or parameter values.

ArduPilot documents that MAVLink pilot input generally overrides a regular RC input while active, then falls back to the regular RC input after the configured `RC_OVERRIDE_TIME` when MAVLink input stops. It also documents an RC Override Enable auxiliary switch that can let the conventional RC pilot forcibly disable MAVLink overrides. The exact behavior must be tested in SITL and on the selected hardware before relying on RC takeover.

Do not assume that sending a syntactically valid MAVLink packet means the autopilot accepted or acted on it.

Axis mapping must be reviewed carefully: MAVLink MANUAL_CONTROL uses x for pitch, y for roll, z for thrust, and r for yaw. The browser UI's roll/pitch convention must be translated deliberately and tested with propellers removed.

Official references:
- https://ardupilot.org/dev/docs/mavlink-rcinput.html
- https://ardupilot.org/dev/docs/mavlink-basics.html

## 4. Link and failsafe design

ArduPilot Copter provides a GCS failsafe based on loss of MAVLink HEARTBEAT messages. The action is configured through the Copter failsafe parameters. The documented default timeout is five seconds, but the final project must verify the selected firmware's actual parameter values and behavior rather than relying on defaults.

Critical rules for our bridge:

1. The ESP32 must distinguish phone-WebSocket health from its own UART/MAVLink health.
2. The ESP32 must not keep sending a healthy GCS heartbeat after the phone session expires or the 20 Hz pilot-input stream becomes stale. The 1 Hz browser session ping is not valid pilot input.
3. Pilot-input messages must have freshness checks and a bounded command age.
4. On phone disconnect or stale pilot input, stop MANUAL_CONTROL and GCS heartbeat; no old joystick or throttle value may be replayed.
5. Reconnection must not automatically arm or resume a previous command.
6. The configured ArduPilot GCS failsafe action must be appropriate for the actual test environment and verified in SITL before hardware testing.
7. RC baseline and phone GCS must not simultaneously command the aircraft unless an explicit, tested source-selection policy exists.

Official reference: https://ardupilot.org/copter/docs/gcs-failsafe.html

A GCS failsafe is not a substitute for radio, battery, EKF, geofence, or other relevant failsafes. The final failsafe configuration must be reviewed as a complete system.

## 5. Flight-controller board evaluation

The following boards are documented by ArduPilot and are candidates for this project. They are not yet purchased or finally selected.

| Candidate | Why it is relevant | Points to verify |
|---|---|---|
| Holybro Kakute H7 V1.5 | Current Kakute H7 variant; STM32H743, ICM-42688-P, SPA06 barometer, 8 motor outputs + LED, 6 UARTs (UART2 used internally for Bluetooth), 3S–8S input and 30.5 × 30.5 mm mounting | Confirm ArduPilot `KakuteH7` target/version, exact UART1 pinout/baud, frame mounting, ESC connector, current-sensor wiring and external compass needs |
| Holybro Pixhawk 6C Mini | H7 Pixhawk-class controller with redundant IMUs and a smaller form factor than standard 6C | Dimensions/weight, fewer ports than standard 6C, connector and ESC integration, mounting and vibration isolation |

The Kakute H7 V1.5 is the preferred compact-racing candidate for further evaluation. The older V2 revision appears out of stock in the Indian listings checked; V1.5 is the current manufacturer variant and is listed with an ArduPilot `KakuteH7` target. Pixhawk 6C Mini remains the more conventional Pixhawk-class alternative. The final choice must be made against the actual frame, ESC, battery, GPS/compass and mounting plan.

Official board references:
- https://ardupilot.org/copter/docs/common-holybro-kakuteh7.html
- https://holybro.com/collections/fpv-electronics/products/kakute-h7
- https://ardupilot.org/copter/docs/common-holybro-pixhawk6C.html
- https://ardupilot.org/plane/docs/common-autopilots.html

## 6. Hardware interface requirements

Before connecting the ESP32 to the flight controller, record and verify:

- Exact flight-controller model and hardware revision.
- ArduPilot Copter firmware version and board target.
- UART port selected for MAVLink and its SERIALx_PROTOCOL configuration.
- TX-to-RX and RX-to-TX wiring, common ground, connector pinout, and logic voltage levels.
- Baud rate and flow-control requirements.
- MAVLink system/component IDs and message routing.
- Which component is allowed to send pilot input and heartbeat messages.
- Behavior when the phone, ESP32, UART, or flight controller restarts.

Never connect a 5 V UART signal directly to a 3.3 V-only ESP32 pin. Verify the electrical specifications of both exact boards.

## 7. Implementation stages

### Stage 1 — Documentation and board selection
- Confirm the exact flight-controller board and revision.
- Confirm ArduPilot Copter firmware availability for that board.
- Finalize UART and power wiring from official pinout documentation.

### Stage 2 — ArduPilot SITL
- Install and run ArduPilot Copter SITL.
- Run the loopback-only `testing/ardupilot_sitl/sitl_manual_control_test.py` acceptance test to verify that ArduPilot SITL reflects `MANUAL_CONTROL` in `RC_CHANNELS`.
- Validate MAVLink connection, telemetry parsing, pilot-input axis mapping, mode reporting, and rejection of stale commands in simulation.
- Exercise GCS disconnect and recovery behavior.
- Verify configured failsafe behavior before any hardware control test.

### Stage 3 — ESP32 MAVLink transport
- Use the receive-only UART/MAVLink transport and decoder now present in `ardupilot_mavlink.*`.
- Keep `AEROHERO_ENABLE_FC_MAVLINK_TELEMETRY` disabled until the exact board, UART pins, logic levels and baud rate are confirmed.
- Validate heartbeat, system status, attitude, global position and battery telemetry after enabling the telemetry-only link.
- Implement bounded input freshness, session ownership, sequence handling, and explicit command acknowledgements.
- Keep arm/disarm disabled until the complete safety review and tests pass.

### Stage 4 — Propeller-off hardware validation
- Configure the FC with the selected ArduPilot firmware.
- Verify UART telemetry first.
- Verify pilot-input reception and axis direction with all propellers removed.
- Verify source arbitration, arming checks, and all communication-loss cases.
- Record evidence and test results.

### Stage 5 — Controlled flight evaluation
- Proceed only after simulation and bench tests pass, the airframe is inspected, and a qualified operator/test environment is available.
- Start with a conservative, documented test plan and a validated independent failsafe.
- Do not treat Wi-Fi phone control as inherently reliable or suitable for flight until its performance has been measured.

## 8. Current implementation status

| Item | Status |
|---|---|
| ArduPilot Copter selected as firmware platform | Selected |
| Exact FC board and revision | Pending |
| ESP32 web GCS and WebSocket transport | Implemented; phone/hardware test pending |
| MAVLink UART telemetry transport | Implemented receive-only; compile-time disabled pending board/UART verification |
| MAVLink heartbeat/attitude/battery/position decoder | Implemented receive-only; hardware verification pending |
| MANUAL_CONTROL input transmitter | Not implemented; design target and safety-locked |
| Arming/disarming integration | Locked |
| ArduPilot failsafe configuration | Not configured or tested |
| Host-side mapping/unit tests | Implemented; CI passed on previous commit |
| Loopback-only SITL MANUAL_CONTROL harness | Added; not yet executed against SITL |
| End-to-end SITL validation | Pending |
| Hardware validation | Pending |
| Phone-controlled flight | Not enabled; not flight-ready |

**Safety lock:** The current `FlightControllerInterface` must remain locked. Do not enable forwarding, arm, or disarm commands until the exact board, firmware, MAVLink port configuration, source arbitration, and failsafe behavior have been verified and tested.
