# AeroHero-UAV — Engineering Status

**Project goal:** Build an engineering-focused racing quadcopter whose primary intended pilot interface is a custom smartphone Web Ground Control Station (Web GCS).

## Locked architecture decisions

- Flight firmware: ArduPilot Copter.
- Phone interface: mobile browser Web GCS.
- Companion controller: ESP32.
- Planned FC link: MAVLink over UART.
- Planned pilot-input message: MAVLink MANUAL_CONTROL, subject to SITL and board-specific validation.
- Flight controller owns stabilization, arming checks, failsafes, motor mixing and ESC outputs.
- ESP32 is a companion bridge and sensor controller; it must never generate motor outputs.
- An arranged RC transmitter/receiver is for initial baseline tests and backup during early evaluation, not a replacement for the smartphone-control project objective.
- No fixed ₹7,000–₹8,000 budget cap remains. Select safe, compatible hardware first.

## Software currently in the repository

| Area | Current state |
|---|---|
| Project architecture and engineering documentation | Implemented |
| ESP32 sensor acquisition foundation | Implemented; hardware validation pending |
| ESP32 Wi-Fi access point and HTTP server | Implemented |
| LittleFS-hosted mobile Web GCS | Implemented |
| WebSocket telemetry and JSON parser | Implemented |
| Single active browser pilot session | Implemented |
| Browser keepalive and ESP32 session expiry | Implemented; hardware test pending |
| Pilot input bounds and sequence checks | Implemented |
| ArduPilot MANUAL_CONTROL host-side mapping reference | Implemented |
| Host-side pilot-input unit tests | Passed in CI at commit `c20d26f` |
| Loopback-only ArduPilot SITL MANUAL_CONTROL harness | Syntax passed in CI; execution against SITL pending |
| Web GCS JavaScript syntax check in CI | Passed at commit `c20d26f`; UI reset and Copter-mode display passed in CI at commit `39eff50`; BATTERY_STATUS decoder passed in CI at commit `0d89bf8` |
| ESP32 receive-only MAVLink UART telemetry transport | Implemented behind a default-disabled compile-time gate; pins pending |
| MAVLink heartbeat, attitude, battery and position decoder | Implemented; hardware verification pending |
| Flight-controller command forwarding | Deliberately locked |
| Arm/disarm and mode commands | Deliberately locked |
| ArduPilot SITL end-to-end validation | Not completed; local loopback test harness added |
| Physical FC, ESC, motor and sensor validation | Not completed |

## Provisional mechanical baseline

The proposed frame is the TBS Source One V5.1 5-inch X frame (226 mm wheelbase, 30.5 × 30.5 mm stack pattern, approximately 123.5 g). It matches the mounting pattern of the preferred Kakute H7 V1.5 candidate on paper. This 5-inch pairing is provisional and awaits user confirmation plus a final stack/ESC/battery clearance review.

## Flight-controller candidate evaluation

Holybro Kakute H7 V1.5 is the preferred compact-racing candidate to evaluate. Holybro lists an STM32H743, ICM-42688-P IMU, SPA06 barometer, eight motor outputs plus LED, six UARTs (UART2 used internally for Bluetooth), 3S–8S input and a 30.5 × 30.5 mm mounting pattern. Holybro lists the ArduPilot KakuteH7 target. Pixhawk 6C Mini is the alternative if Pixhawk-class redundancy and vibration isolation are prioritized over compactness.

**Neither board is marked as finally selected or purchased.** The X-frame wheelbase, mounting pattern, ESC, battery, and actual board availability must be confirmed before final selection.

## Safety locks

- No FC control command is transmitted by the current firmware.
- The ESP32 must not send an FC GCS heartbeat after the phone pilot session expires.
- The browser sends a session ping every second; the ESP32 expires the session after 3.5 seconds without a ping.
- The 500 ms phone-input freshness field is a UI diagnostic, not a flight failsafe.
- No flight command forwarding, arming, or disarming until the exact FC board, firmware, UART wiring/logic levels, MAVLink IDs, control-source arbitration and failsafe configuration have been reviewed and tested.
- Keep propellers removed during all initial electronics and command-path bench tests.

## Verification status

GitHub Actions run [47646031085](https://github.com/ashutoshkumar-777/AeroHero-UAV/actions/runs/47646031085) passed Web GCS JavaScript syntax validation, Python test/SITL-script syntax checks, host-side mapping unit tests, ESP32 firmware compilation and LittleFS build at commit `c20d26f7d20cd148ffef7ec1c47fe979b1683180`, including the receive-only MAVLink parser, telemetry JSON and stale-data validity checks. The latest ESP32 firmware, LittleFS, JavaScript syntax, Python syntax and host-side mapping tests passed in [GitHub Actions run 47646571182](https://github.com/ashutoshkumar-777/AeroHero-UAV/actions/runs/47646571182). The optional ArduPilot SITL integration script has not yet been executed against a running SITL instance.

## Remaining engineering work

1. Confirm the proposed 5-inch Source One V5.1 frame baseline; then finalize the Kakute H7 V1.5 board and stack fit.
2. Record exact FC hardware revision, ArduPilot firmware target, UART port, connector pinout, voltage levels and baud rate.
3. Implement a MAVLink transport and telemetry decoder behind a default-disabled safety gate.
4. Run ArduPilot Copter SITL tests for telemetry, MANUAL_CONTROL acceptance, axis direction, link loss and failsafe recovery.
5. Test ESP32 ↔ FC UART telemetry with propellers removed.
6. Verify control-source arbitration, arming checks and all failsafes on the actual hardware.
7. Perform controlled flight evaluation with an experienced pilot and an independent backup control path.

**Repository software completion is not the same as a flight-ready aircraft.** The final physical test stages require the actual hardware and cannot be certified from GitHub alone.
