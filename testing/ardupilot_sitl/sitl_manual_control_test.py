"""Loopback-only ArduPilot Copter SITL MANUAL_CONTROL acceptance test.

This script refuses non-loopback endpoints. It never arms the vehicle.
"""
import argparse
import sys
import time

from pymavlink import mavutil


def parse_args():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--connection", default="tcp:127.0.0.1:5760")
    parser.add_argument("--pitch", type=int, default=250,
                        help="Small positive MANUAL_CONTROL pitch test value (default: 250)")
    parser.add_argument("--duration", type=float, default=2.0)
    return parser.parse_args()


def require_loopback(connection):
    allowed = ("tcp:127.0.0.1:", "udp:127.0.0.1:", "tcp:localhost:", "udp:localhost:")
    if not connection.startswith(allowed):
        raise ValueError("Safety guard: this test only permits a localhost SITL connection.")


def read_parameter(master, name, timeout=2.0):
    master.mav.param_request_read_send(
        master.target_system, master.target_component, name.encode("ascii"), -1
    )
    message = master.recv_match(type="PARAM_VALUE", blocking=True, timeout=timeout)
    if message is None:
        return None
    param_id = message.param_id
    if isinstance(param_id, bytes):
        param_id = param_id.decode("ascii", errors="ignore")
    if str(param_id).rstrip("\x00") != name:
        return None
    return message.param_value


def send_gcs_heartbeat(master):
    master.mav.heartbeat_send(
        mavutil.mavlink.MAV_TYPE_GCS,
        mavutil.mavlink.MAV_AUTOPILOT_INVALID,
        0,
        0,
        mavutil.mavlink.MAV_STATE_ACTIVE,
    )


def main():
    args = parse_args()
    require_loopback(args.connection)
    if not 1 <= args.pitch <= 500:
        raise ValueError("--pitch must be between 1 and 500 for this low-range SITL check.")
    if not 0.5 <= args.duration <= 5.0:
        raise ValueError("--duration must be between 0.5 and 5 seconds.")

    master = mavutil.mavlink_connection(
        args.connection, source_system=255, source_component=190
    )
    heartbeat = master.wait_heartbeat(timeout=15)
    if heartbeat is None:
        print("FAIL: No SITL heartbeat received.", file=sys.stderr)
        return 1
    if heartbeat.autopilot != mavutil.mavlink.MAV_AUTOPILOT_ARDUPILOTMEGA:
        print("FAIL: Connected endpoint is not reporting ArduPilot.", file=sys.stderr)
        return 1

    target_system = master.target_system
    target_component = master.target_component
    print(f"Connected to ArduPilot SITL system={target_system}, component={target_component}")

    gcs_sysid = read_parameter(master, "MAV_GCS_SYSID")
    mav_options = read_parameter(master, "MAV_OPTIONS")
    pitch_channel = read_parameter(master, "RCMAP_PITCH")
    if gcs_sysid is not None:
        print(f"MAV_GCS_SYSID={gcs_sysid:g}; this should match sender system ID 255.")
    if mav_options is not None:
        print(f"MAV_OPTIONS={mav_options:g}; review its GCS source-ID filter.")
        if (int(mav_options) & 1) and gcs_sysid is not None and int(gcs_sysid) != 255:
            print("FAIL: MAV_OPTIONS enables GCS ID filtering but MAV_GCS_SYSID is not 255.", file=sys.stderr)
            return 1
    pitch_channel = int(pitch_channel) if pitch_channel else 2
    if not 1 <= pitch_channel <= 18:
        print("FAIL: RCMAP_PITCH returned an invalid channel.", file=sys.stderr)
        return 1

    master.mav.command_long_send(
        target_system, target_component,
        mavutil.mavlink.MAV_CMD_SET_MESSAGE_INTERVAL, 0,
        mavutil.mavlink.MAVLINK_MSG_ID_RC_CHANNELS, 100000, 0, 0, 0, 0, 0
    )
    baseline = master.recv_match(type="RC_CHANNELS", blocking=True, timeout=5)
    if baseline is None:
        print("FAIL: No RC_CHANNELS telemetry. Check SITL stream configuration.", file=sys.stderr)
        return 1
    field = f"chan{pitch_channel}_raw"
    baseline_value = getattr(baseline, field, 0)
    print(f"Pitch input channel {pitch_channel} baseline: {baseline_value}")

    end_time = time.monotonic() + args.duration
    latest = None
    while time.monotonic() < end_time:
        send_gcs_heartbeat(master)
        master.mav.manual_control_send(
            target_system, args.pitch, 0, 0, 0, 0
        )
        latest = master.recv_match(type="RC_CHANNELS", blocking=False) or latest
        time.sleep(0.05)

    deadline = time.monotonic() + 3
    while time.monotonic() < deadline:
        message = master.recv_match(type="RC_CHANNELS", blocking=True, timeout=0.25)
        if message is not None:
            latest = message
            value = getattr(latest, field, 0)
            if abs(value - baseline_value) >= 25:
                break

    if latest is None:
        print("FAIL: No RC_CHANNELS update after MANUAL_CONTROL.", file=sys.stderr)
        return 1
    result_value = getattr(latest, field, 0)

    # Return the simulated pitch input to neutral. No arm or takeoff command is sent.
    neutral_deadline = time.monotonic() + 0.5
    while time.monotonic() < neutral_deadline:
        send_gcs_heartbeat(master)
        master.mav.manual_control_send(target_system, 0, 0, 0, 0, 0)
        time.sleep(0.05)

    print(f"Pitch input channel {pitch_channel} after MANUAL_CONTROL: {result_value}")
    if abs(result_value - baseline_value) < 25:
        print(
            "FAIL: RC input did not visibly change. Check MAV_GCS_SYSID, MAV_OPTIONS, "
            "MAVLink routing, RC mapping and SITL message acceptance.",
            file=sys.stderr,
        )
        return 1

    print("PASS: ArduPilot SITL reflected the MANUAL_CONTROL pitch input in RC_CHANNELS.")
    print("No arming, takeoff, or physical-vehicle connection was attempted.")
    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except (ValueError, OSError) as error:
        print(f"ERROR: {error}", file=sys.stderr)
        raise SystemExit(2)
