
# AeroHero-UAV — Propeller Configuration

## 1. Introduction

AeroHero-UAV is planned as a four-motor quadcopter using an X-frame configuration.

The four motors are mounted at the ends of the frame arms. Each motor drives a propeller to generate thrust.

The relative thrust produced by the four motors allows the drone to control:

- Throttle
- Roll
- Pitch
- Yaw

## 2. X-Frame Configuration

The planned mechanical arrangement is an X-shaped quadcopter.

```text
                  FRONT

             Motor 1     Motor 2
                \           /
                 \         /
                  \       /
                   \     /
                    \   /
                     \ /
                      X
                     / \
                    /   \
                   /     \
                  /       \
                 /         \
                /           \
             Motor 4     Motor 3

                  REAR
```

**Note:** This diagram illustrates the physical layout only. Motor numbering and rotation assignments must follow the selected flight controller's configuration diagram.

## 3. Motor Arrangement

The drone uses four brushless motors.

| Position | Motor | Rotation |
|---|---|---|
| Front Left | M1 | To be finalized |
| Front Right | M2 | To be finalized |
| Rear Right | M3 | To be finalized |
| Rear Left | M4 | To be finalized |

Two motors rotate clockwise (CW), and two rotate counterclockwise (CCW).

The exact assignment depends on the selected flight controller and firmware configuration.

## 4. Propeller Rotation

Propellers must match their motor rotation direction.

Two propeller types are required:

- Clockwise propellers
- Counterclockwise propellers

The propeller must be installed in the correct orientation to generate downward airflow and upward thrust.

Incorrect propeller installation can prevent the drone from generating the expected thrust.

## 5. Thrust Generation

Each rotating propeller accelerates air downward.

According to Newton's Third Law, the resulting reaction force generates upward thrust.

The combined thrust of all four motors allows the drone to lift off.

The flight controller adjusts individual motor outputs to control the drone's movement.

## 6. Flight Movement

### 6.1 Throttle

All four motors increase or decrease their thrust together to control the total lift.

### 6.2 Roll

The relative thrust between the left and right sides changes to create roll.

### 6.3 Pitch

The relative thrust between the front and rear sides changes to create pitch.

### 6.4 Yaw

The relative reaction torque of the clockwise and counterclockwise motor groups changes to create yaw.

## 7. Provisional 5-inch Racing Baseline

The current proposed baseline is a 5-inch X-frame quadcopter using 5-inch tri-blade propellers, 2207/2306-class motors intended for a 6S battery, and a 3S–6S-compatible 4-in-1 ESC rated at 45 A or higher after motor-current verification. The TBS Source One V5.1 frame and Holybro Kakute H7 V1.5 are the current frame/FC candidates.

This is not a final propulsion selection. Motor KV, propeller pitch, ESC rating, battery capacity and current limits must be finalized from the actual all-up weight, motor thrust tables, ESC specifications and measured bench results. The proposed 5-inch baseline is pending user confirmation.

## 8. Propeller Selection Criteria

The following parameters must be considered:

| Parameter | Description |
|---|---|
| Diameter | Overall propeller size |
| Pitch | Distance the propeller theoretically advances per revolution |
| Blade Count | Number of blades |
| Material | Propeller construction material |
| Rotation | CW or CCW |
| Compatibility | Motor and frame compatibility |

The final propeller selection must be based on motor specifications, battery voltage, ESC ratings, and manufacturer thrust data.

## 9. Mechanical Installation Requirements

- Mount motors securely.
- Use suitable motor mounting screws.
- Ensure propellers have sufficient frame clearance.
- Check for damaged or unbalanced propellers.
- Verify propeller orientation.
- Ensure no wires can contact rotating propellers.
- Inspect all mounting points before testing.

## 10. Motor and Propeller Verification

Before flight testing:

1. Confirm the flight controller's motor numbering.
2. Verify each motor's physical position.
3. Check the configured motor rotation direction.
4. Verify the propeller type and orientation.
5. Test motor outputs without propellers.
6. Conduct controlled verification according to the flight controller's instructions.

Never use a generic motor-numbering diagram as a substitute for the selected firmware's actual motor layout.

## 11. Configuration Record

| Parameter | Selected Configuration |
|---|---|
| Frame Type | X Configuration |
| Number of Motors | 4 |
| Motor Type | Brushless DC |
| Propeller Type | CW and CCW |
| Frame Size | 5-inch (proposed; pending confirmation) |
| Propeller Size | 5-inch tri-blade (proposed; pitch pending) |
| Motor KV | Pending thrust/weight and 6S motor selection |
| Motor Numbering | Pending |
| Rotation Assignment | Pending |

## 12. Future Improvements

Potential mechanical improvements include:

- Custom frame design
- Improved vibration isolation
- Lightweight structural components
- Better electronics mounting
- Propeller performance comparison
- Frame durability testing

## 13. Conclusion

Correct motor positioning, propeller orientation, and mechanical installation are essential for safe and stable quadcopter operation.

The final configuration will be documented after the proposed 5-inch frame is confirmed and the motors, ESC, battery and flight controller are finalized.

---

**Project:** AeroHero-UAV  
**Document:** Propeller Configuration  
**Version:** 1.0
