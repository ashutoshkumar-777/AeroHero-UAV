# ArduPilot Copter SITL Validation

## Purpose

This folder contains host-side tests for the phone-GCS pilot-input schema and the
ArduPilot `MANUAL_CONTROL` axis mapping. These tests do not arm or control a
physical aircraft. The ESP32 FC adapter remains locked.

## Axis mapping

ArduPilot documents `MANUAL_CONTROL` as:

| MAVLink field | Meaning | AeroHero UI source |
|---|---|---|
| `x` | Pitch, -1000 to +1000 | `pitch` |
| `y` | Roll, -1000 to +1000 | `roll` |
| `z` | Thrust, 0 to +1000 | `throttle` |
| `r` | Yaw, -1000 to +1000 | `yaw` |

The mapping is intentionally kept in a small host-side reference module so
axis inversions and bounds can be tested before a MAVLink adapter is enabled.

## Run automated tests

Requires Python 3; no third-party packages are needed:

```bash
python -m unittest discover -s testing/ardupilot_sitl -p "test_*.py" -v
```

## Next simulation stage

1. Install ArduPilot SITL and MAVProxy following the official ArduPilot SITL instructions.
2. Start Copter SITL with the documented simulator defaults.
3. Connect a GCS and confirm heartbeat, vehicle system ID, mode and status telemetry.
4. Verify the selected firmware's `MAV_GCS_SYSID`, `MAV_OPTIONS`, `SERIALx_PROTOCOL`, baud rate and GCS failsafe settings against the official documentation.
5. In a dedicated simulation-only harness, validate pilot-input reception, axis direction, input expiry, and GCS-loss failsafe.
6. Record the SITL firmware version, parameter file, test output and result in the test log.

Do not copy simulation parameter changes blindly to the physical aircraft.

## Important limitation

The Python mapping tests are not an end-to-end SITL test and do not prove that
ArduPilot accepts a message from the ESP32. The official ArduPilot developer
documentation states that MAVLink pilot input is subject to sender system-ID
and `MAV_OPTIONS` configuration, and that telemetry-link lag can affect
responsiveness. Real control forwarding remains disabled until the exact
flight-controller board, firmware, serial port, control-source arbitration and
failsafe behavior are verified.

References:
- https://docs.ardupilot.org/dev/docs/mavlink-rcinput.html
- https://docs.ardupilot.org/copter/docs/gcs-failsafe.html
- https://docs.ardupilot.org/copter/docs/common-gcs-only-operation.html
