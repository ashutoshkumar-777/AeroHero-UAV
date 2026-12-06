
# AeroHero-UAV — Frame Design

## 1. Introduction

The frame is the primary mechanical structure of AeroHero-UAV.

It supports the motors, flight controller, ESC, battery, embedded electronics, and other onboard components.

The frame must provide sufficient strength, rigidity, and mounting space while keeping the overall drone lightweight.

## 2. Design Objectives

The frame design should prioritize:

- Low structural weight
- Adequate mechanical strength
- Good vibration resistance
- Secure motor mounting
- Proper electronics mounting
- Battery mounting security
- Propeller clearance
- Easy maintenance and repair

## 3. Frame Configuration

### Provisional Frame Recommendation

The current recommended baseline is the **TBS Source One V5.1 5-inch X frame**: 226 mm wheelbase, 6 mm arms, approximately 123.5 g frame weight, and 30.5 × 30.5 mm / 20 × 20 mm stack mounting. It is compatible on paper with the 30.5 × 30.5 mm Holybro Kakute H7 V1.5 candidate. This is a provisional engineering recommendation pending user confirmation and a final stack, ESC, battery and propeller clearance check.

India listing: https://fioparts.com/products/tbs-source-one-v5-1-5-inch-frame-kit

The planned configuration is an X-shaped quadcopter.

It consists of:

- Four arms
- Four motor mounting positions
- A central electronics mounting area
- A battery mounting position
- Landing clearance

The final geometry will depend on the selected frame size and component dimensions.

## 4. Frame Material

Potential materials:

| Material | Advantages | Limitations |
|---|---|---|
| Carbon Fiber | Lightweight and rigid | Expensive; conductive |
| Glass Fiber | Good strength and durability | Heavier than carbon fiber |
| Nylon | Tough and flexible | Can be heavier |
| PLA | Easy to prototype | Limited heat and impact resistance |
| PETG | Easier prototyping with better toughness than PLA | Not equivalent to a flight-rated frame |

### Initial Direction

A suitable commercially manufactured racing-drone frame will be evaluated first.

Custom fabrication may be considered after the initial hardware configuration is finalized.

## 5. Frame Dimensions

The following parameters must be finalized:

| Parameter | Value |
|---|---|
| Frame Configuration | X |
| Wheelbase | Pending |
| Arm Width | Pending |
| Arm Thickness | Pending |
| Motor Mounting Pattern | Pending |
| Flight Controller Mounting Pattern | 30.5 × 30.5 mm target for Kakute H7 V1.5; confirm against final frame |
| Frame Material | Pending |
| Total Frame Weight | Pending |

Wheelbase is the diagonal distance between opposite motor centers.

## 6. Motor Mounting

The frame must provide secure mounting locations for all four motors.

Requirements:

- Correct motor mounting hole pattern
- Appropriate screw length
- Sufficient structural strength
- Secure motor attachment
- No interference with propellers

Motor screws must not extend far enough to contact internal motor windings.

## 7. Electronics Mounting

The central section should provide suitable mounting space for:

- Flight controller
- ESC
- ESP32
- Sensors
- Voltage regulators
- Wiring and connectors

Electronics should be mounted securely and protected from excessive vibration.

The flight controller orientation must match its firmware configuration.

## 8. Battery Mounting

The battery must be securely mounted near the center of gravity.

Requirements:

- Suitable battery strap
- Non-slip mounting surface
- Protection from propeller contact
- Secure connector routing
- Adequate clearance from sharp edges

The battery must not move during acceleration or sudden changes in direction.

## 9. Weight Distribution

Weight distribution affects drone handling and stability.

Design considerations:

- Keep the center of gravity close to the geometric center.
- Avoid unnecessary structural weight.
- Position the battery securely.
- Distribute electronics appropriately.
- Prevent loose wires from shifting during flight.

## 10. Vibration Management

Vibration can affect sensor measurements and flight performance.

Possible measures:

- Rigid motor mounting
- Balanced propellers
- Secure frame assembly
- Appropriate flight-controller mounting
- Proper wire management

Vibration isolation must follow the selected flight controller manufacturer's recommendations.

## 11. Mechanical Inspection Checklist

- [ ] Frame inspected for cracks
- [ ] Arms inspected
- [ ] Motor mounting verified
- [ ] Motor screws checked
- [ ] Electronics mounting verified
- [ ] Battery mounting secured
- [ ] Propeller clearance checked
- [ ] Wiring secured
- [ ] Center of gravity evaluated
- [ ] Overall frame integrity checked

## 12. Future CAD Development

Potential design tools:

- Fusion 360
- FreeCAD
- Onshape

Planned CAD outputs:

- Frame top view
- Frame bottom view
- Motor mounting layout
- Electronics mounting layout
- Battery mounting arrangement
- Complete assembly model

## 13. Final Design Record

| Parameter | Final Selection |
|---|---|
| Frame Model | TBD |
| Frame Material | TBD |
| Wheelbase | TBD |
| Frame Weight | TBD |
| Motor Mounting | TBD |
| FC Mounting | 30.5 × 30.5 mm target; final frame fit pending |
| Battery Position | TBD |
| CAD Model | Pending |

## 14. Conclusion

The frame must provide a reliable mechanical foundation for all drone subsystems.

Final dimensions and material selection will be recorded after component compatibility, frame fit and supplier availability are verified. There is no fixed ₹7,000–₹8,000 budget cap.

---

**Project:** AeroHero-UAV  
**Document:** Frame Design  
**Version:** 1.0
