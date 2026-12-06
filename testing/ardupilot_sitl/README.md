# ArduPilot Copter SITL Validation

## Purpose

This folder contains host-side pilot-input validation and an optional
loopback-only integration test for ArduPilot Copter SITL. The tests do not
connect to a physical vehicle or arm a vehicle.

## Axis mapping

ArduPilot documents MANUAL_CONTROL as:

| MAVLink field | Meaning | AeroHero UI source |
|---|---|---|
| x | Pitch, -1000 to +1000 | pitch |
| y | Roll, -1000 to +1000 | roll |
| z | Thrust, 0 to +1000 | throttle |
| r | Yaw, -1000 to +1000 | yaw |

The host-side mapping function and unit tests are in pilot_input.py.

## Run host-side tests

Requires Python 3; no third-party packages are needed:

```bash
python -m unittest discover -s testing/ardupilot_sitl -p "test_*.py" -v
```

## Run the SITL integration test

1. Install ArduPilot Copter SITL and start it locally.
2. Install the optional Python dependency:

```bash
python -m pip install -r testing/ardupilot_sitl/requirements-sitl.txt
```

3. Start SITL with its local TCP MAVLink endpoint (default example: 127.0.0.1:5760).
4. Run:

```bash
python testing/ardupilot_sitl/sitl_manual_control_test.py
```

The script refuses non-loopback endpoints, waits for an ArduPilot heartbeat,
requests RC_CHANNELS telemetry, sends a small positive pitch MANUAL_CONTROL
input for up to two seconds, verifies that the configured pitch RC channel
changes, then returns the simulated input to neutral. It does not arm, take
off, or send any disarm/flight-mode command.

The SITL parameter MAV_GCS_SYSID should match the test sender system ID 255.
Review MAV_OPTIONS and the RC channel mapping. The script reports these values
when SITL exposes them. Do not copy SITL parameter changes blindly to physical
hardware.

## Next simulation stage

After this message-acceptance test passes, validate the GCS heartbeat-loss
failsafe, input expiry, RC backup takeover and recovery behavior using the
exact ArduPilot Copter version and parameter set selected for the project.

## Important limitation

The Python mapping tests and SITL script do not prove that the ESP32 firmware
is correctly wired or that the ESP32-to-flight-controller UART implementation
works. The ESP32 MAVLink adapter and flight-control forwarding remain locked
until the exact FC board, UART, logic levels, message IDs, source arbitration
and failsafe behavior are verified.

## References

- https://docs.ardupilot.org/dev/docs/mavlink-rcinput.html
- https://docs.ardupilot.org/copter/docs/gcs-failsafe.html
- https://docs.ardupilot.org/copter/docs/common-gcs-only-operation.html
- https://mavlink.io/en/index.html
