# AeroHero-UAV Web GCS Message Protocol

## 1. Scope

This document describes the initial phone-browser ↔ ESP32 WebSocket message format.

The current implementation supports connection status, telemetry, JSON validation, numeric bounds, sequence checking, and a single active pilot-browser session. ArduPilot Copter is the selected flight firmware, but FC command forwarding remains locked pending board, UART and failsafe verification. The flight-controller adapter is a locked placeholder. **No pilot command is currently forwarded to a flight controller.**

## 2. Network Endpoints

| Service | Endpoint |
|---|---|
| GCS web page | `http://192.168.4.1/` |
| WebSocket | `ws://192.168.4.1:81/` |
| Wi-Fi access point | `AeroHero-GCS` |

The SSID and example password are defined in `gcs/gcs_config.h`. Change the example password before using the access point in a shared environment.

## 3. Browser-to-ESP32 Messages

Messages are UTF-8 JSON text frames. The ESP32 rejects empty messages and messages larger than the configured maximum length.

### 3.1 Ping

```json
{"type":"ping"}
```

The browser sends this keepalive once per second while it owns the pilot session. Separately, it streams the current joystick/throttle state at 20 Hz while the session is active. The 20 Hz pilot-input stream is currently accepted only for parser/freshness testing and is still rejected before the FC interface. The ESP32 expires the session after 3.5 seconds without a ping, clears pilot-input freshness, and rejects subsequent messages from that session. This heartbeat represents browser-session liveness only; it is not an ArduPilot MAVLink heartbeat.

Response:

```json
{"type":"pong"}
```

### 3.2 Pilot-input test message

```json
{
  "type": "pilot_input",
  "seq": 1,
  "roll": 0.0,
  "pitch": 0.0,
  "yaw": 0.0,
  "throttle": 0.0
}
```

Bounds enforced by the current parser:

| Field | Accepted range |
|---|---:|
| `seq` | Unsigned 32-bit sequence number |
| `roll` | -1.0 to +1.0 |
| `pitch` | -1.0 to +1.0 |
| `yaw` | -1.0 to +1.0 |
| `throttle` | 0.0 to 1.0 |

The parser rejects missing/invalid fields, non-finite values, out-of-range values, and duplicate or older sequence numbers. Only the first connected browser session is granted the pilot-session role; competing sessions are rejected. The browser sends a ping every 1 second; the ESP32 expires the session after 3.5 seconds without a ping. Disconnecting or expiring the active session clears pilot freshness, heartbeat and sequence state.

**Current response:** `command_rejected` with reason `FC_NOT_CONFIGURED_CONTROL_LOCKED`. This is intentional. A validly shaped message is not an accepted flight command.

### 3.3 ArduPilot axis mapping reference

The planned ArduPilot `MANUAL_CONTROL` mapping is `x=pitch`, `y=roll`, `z=throttle/thrust` (0 to +1000), and `r=yaw`. A host-side reference mapping and unit tests live in `testing/ardupilot_sitl/`. This mapping is not yet transmitted by the ESP32.

## 3.4 Arm and disarm requests

The frontend keeps these buttons disabled. If such a message is manually sent, the ESP32 responds with:

```json
{"type":"command_rejected","reason":"FC_NOT_CONFIGURED_CONTROL_LOCKED"}
```

No arming or disarming action is performed.

## 4. ESP32-to-Browser Telemetry

The ESP32 broadcasts a telemetry JSON object periodically while the WebSocket connection is active. The current payload includes:

- ESP32 uptime and number of connected Wi-Fi clients.
- Whether a valid-shaped pilot-input test message arrived within the 500 ms UI freshness window. This is a UI diagnostic only; it is not an FC heartbeat or failsafe indicator. Phone-session liveness is tracked separately through browser pings.
- FC interface-configuration placeholder state and control-lock status. This field is not a live heartbeat or connection indicator.
- `mavlink_connected`, which becomes true only when the optional receive-only ArduPilot decoder sees a fresh heartbeat from the configured FC system ID. The UART decoder is compile-time disabled by default until board pins and logic levels are verified.
- `fc_heartbeat`, `fc_attitude`, `fc_battery`, and `fc_position` objects containing decoded ArduPilot telemetry when available. Each object has a `valid` flag; absent data must not be interpreted as zero.
- The current decoder is receive-only. It does not transmit GCS heartbeats, MANUAL_CONTROL, arm/disarm or flight-mode commands.
- External MPU6050 accelerometer, gyroscope, temperature, and validity.
- External ultrasonic distance and validity.
- Sensor-health flags and last sensor-update time.

A missing or invalid sensor reading must be interpreted as unavailable, not as a real zero measurement.

## 5. Error Responses

| Reason | Meaning |
|---|---|
| `INVALID_MESSAGE_LENGTH` | Empty or oversized frame |
| `INVALID_JSON` | JSON parsing failed |
| `MISSING_OR_INVALID_FIELDS` | Required pilot-input field missing or wrong type |
| `VALUE_OUT_OF_RANGE` | A control value is outside its allowed numeric range |
| `DUPLICATE_OR_OLD_SEQUENCE` | Sequence number is not newer |
| `FC_NOT_CONFIGURED_CONTROL_LOCKED` | Message parsed but no flight command is permitted |
| `UNKNOWN_MESSAGE_TYPE` | Unsupported message type |

## 6. Safety and Versioning

- This protocol is currently for UI, telemetry, and parser testing.
- It is not a flight-ready control protocol.
- Do not add FC forwarding until the exact FC, firmware, supported external-control mechanism, wiring, and failsafe behavior are verified.
- Future protocol changes must include versioning, session ownership, authentication, freshness handling, and explicit control-source arbitration.
- The ESP32 must never maintain an FC heartbeat that conceals loss of the phone pilot link.
- The FC must retain independent flight-critical failsafe responsibility.

---

**Project:** AeroHero-UAV  
**Document:** Web GCS Message Protocol  
**Version:** 0.2  
**Status:** Initial test protocol; flight-control integration locked
