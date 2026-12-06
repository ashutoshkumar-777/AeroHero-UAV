# AeroHero-UAV — ArduPilot Copter Integration Plan

## 1. Decision

**Flight firmware selected: ArduPilot Copter.**

ArduPilot is the selected flight-control platform for this project. **Flight-controller board selected for the project: Holybro Kakute H7 V2.** Confirm the exact product revision and pinout against the purchased unit before wiring or flashing.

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

The integration implementation must use the current ArduPilot message definition and the selected Copter firmware's documented behavior. Do not assume that sending a syntactically valid MAVLink packet means the autopilot accepted or acted on it.

Axis mapping must be reviewed carefully: MAVLink MANUAL_CONTROL uses x for pitch, y for roll, z for thrust, and r for yaw. The browser UI's roll/pitch convention must be translated deliberately and tested with propellers removed.

Official reference: https://ardupilot.org/dev/docs/mavlink-rcinput.html

## 4. Link and failsafe design

ArduPilot Copter provides a GCS failsafe based on loss of MAVLink HEARTBEAT messages. The action is configured through the Copter failsafe parameters. The documented default timeout is five seconds, but the final project must verify the selected firmware's actual parameter values and behavior rather than relying on defaults.

Critical rules for our bridge:

1. The ESP32 must distinguish phone-WebSocket health from its own UART/MAVLink health.
2. The ESP32 must not keep sending a healthy GCS heartbeat after the phone pilot link has disappeared.
3. Pilot-input messages must have freshness checks and a bounded command age.
4. On phone disconnect, stale pilot input must stop; no old joystick or throttle value may be replayed.
5. Reconnection must not automatically arm or resume a previous command.
6. The configured ArduPilot GCS failsafe action must be appropriate for the actual test environment and verified in SITL before hardware testing.
7. RC baseline and phone GCS must not simultaneously command the aircraft unless an explicit, tested source-selection policy exists.

Official reference: https://ardupilot.org/copter/docs/gcs-failsafe.html

A GCS failsafe is not a substitute for radio, battery, EKF, geofence, or other relevant failsafes. The final failsafe configuration must be reviewed as a complete system.

## 5. Flight-controller board evaluation

The following boards are documented by ArduPilot. We have selected the compact Holybro Kakute H7 V2 as the project design target; the Pixhawk 6C Mini is retained as an alternative only if the selected frame, wiring, or supply situation makes the Kakute unsuitable.

| Candidate | Why it is relevant | Points to verify |
|---|---|---|
| Holybro Kakute H7 V2 | Compact H7-based controller; ArduPilot Copter documentation lists 8 motor/servo PWM outputs, 6 UARTs, battery voltage/current inputs and a 2S–8S input range | Exact hardware revision, board availability, ESC connector/pinout, current-sensor wiring, vibration isolation, GPS/compass needs |
| Holybro Pixhawk 6C Mini | H7 Pixhawk-class controller with redundant IMUs and a smaller form factor than standard 6C | Dimensions/weight, fewer ports than standard 6C, connector and ESC integration, mounting and vibration isolation |

**Project board decision: Holybro Kakute H7 V2.** It is a compact H7-based board with eight motor-capable outputs, six UARTs, 2S–8S input support, an onboard BMI270 IMU and barometer, and an external current-monitor input. It has no built-in compass, so an external compass/GPS module is required if the selected flight modes and navigation/failsafe plan need those sensors. Pixhawk 6C Mini remains the documented alternative, not the current design selection.

Official board references:
- https://ardupilot.org/copter/docs/common-holybro-kakuteh7-v2.html
- https://ardupilot.org/copter/docs/common-holybro-pixhawk6C.html
- https://ardupilot.org/plane/docs/common-autopilots.html

## 6. Hardware interface requirements

For the Kakute H7 V2 design, UART1 (Telem1) is the planned ESP32-to-flight-controller MAVLink connection. The board documentation maps SERIAL1 to UART1 and exposes T1/R1 pins on the VTX connector. The UART protocol, baud rate, flow control, pin mapping, and logic voltage must still be configured and verified from the exact board revision. UART6 is the board's default RC input path, allowing an arranged receiver to be used during the RC baseline stage. Do not connect the ESP32 until the exact pinout and 3.3 V electrical levels have been checked.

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
- Validate MAVLink connection, telemetry parsing, pilot-input axis mapping, mode reporting, and rejection of stale commands in simulation.
- Exercise GCS disconnect and recovery behavior.
- Verify configured failsafe behavior before any hardware control test.

### Stage 3 — ESP32 MAVLink transport
- Add a dedicated UART/MAVLink transport module.
- Parse heartbeat, system status, attitude, GPS (when available), battery, and flight-mode telemetry.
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
| Flight controller | Holybro Kakute H7 V2 selected; verify exact purchased revision | Design selected; hardware not yet acquired |
| ESP32 web GCS and WebSocket transport | Initial implementation committed |
| MAVLink UART transport | Not implemented (UART1 / Telem1 planned) |
| MAVLink telemetry decoder | Not implemented |
| MANUAL_CONTROL input adapter | Not implemented; design target |
| Arming/disarming integration | Locked |
| ArduPilot failsafe configuration | Not configured or tested |
| SITL validation | Pending |
| Hardware validation | Pending |
| Phone-controlled flight | Not enabled; not flight-ready |

**Safety lock:** The current `FlightControllerInterface` must remain locked. Do not enable forwarding, arm, or disarm commands until the exact board, firmware, MAVLink port configuration, source arbitration, and failsafe behavior have been verified and tested.
