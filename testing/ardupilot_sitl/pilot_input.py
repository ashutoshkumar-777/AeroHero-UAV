"""Pure pilot-input validation and ArduPilot MANUAL_CONTROL axis mapping.

This module is a host-side reference/test helper. It does not connect to or
control a vehicle. The ESP32 flight-control adapter remains locked.
"""
from math import isfinite


def validate_pilot_input(roll, pitch, yaw, throttle):
    values = (roll, pitch, yaw, throttle)
    if any(isinstance(v, bool) for v in values):
        raise ValueError("boolean values are not valid pilot inputs")
    if not all(isinstance(v, (int, float)) and isfinite(v) for v in values):
        raise ValueError("pilot inputs must be finite numbers")
    if not all(-1.0 <= v <= 1.0 for v in (roll, pitch, yaw)):
        raise ValueError("roll, pitch and yaw must be within [-1, 1]")
    if not 0.0 <= throttle <= 1.0:
        raise ValueError("throttle must be within [0, 1]")


def to_manual_control(roll, pitch, yaw, throttle):
    """Return ArduPilot MANUAL_CONTROL axes (x=pitch, y=roll, z=thrust, r=yaw)."""
    validate_pilot_input(roll, pitch, yaw, throttle)
    return {
        "x": round(pitch * 1000),
        "y": round(roll * 1000),
        "z": round(throttle * 1000),
        "r": round(yaw * 1000),
    }


def is_newer_sequence(candidate, previous):
    """Unsigned 32-bit wrap-safe sequence comparison."""
    delta = (candidate - previous) & 0xFFFFFFFF
    return 0 < delta < 0x80000000
