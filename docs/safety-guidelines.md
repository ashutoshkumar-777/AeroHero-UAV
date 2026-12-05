
# AeroHero-UAV — Safety Guidelines

## 1. Introduction

Safety is a fundamental requirement throughout the development, assembly, testing, and operation of AeroHero-UAV.

A racing drone contains high-speed rotating propellers, high-current electrical components, and rechargeable lithium-polymer batteries.

All development and testing activities must follow appropriate safety procedures.

## 2. General Safety Rules

- Never operate the drone near people or animals.
- Keep the testing area clear.
- Do not operate the drone indoors unless it is specifically designed and prepared for safe indoor testing.
- Inspect all hardware before powering the system.
- Keep a suitable fire-safety arrangement available.
- Never leave a powered drone unattended.
- Follow applicable local drone regulations.

## 3. Propeller Safety

Drone propellers can cause serious injuries.

Safety precautions:

1. Remove propellers during initial electronics testing.
2. Never touch rotating propellers.
3. Inspect propellers for cracks or deformation.
4. Ensure propellers are securely installed before flight.
5. Verify motor rotation direction and propeller orientation.
6. Keep hands and loose objects away from the propulsion system.

**Important:** Initial motor and ESC testing must be conducted without propellers attached.

## 4. LiPo Battery Safety

Lithium-polymer batteries can deliver high current and require careful handling.

### Safe Handling

- Use a battery compatible with the ESC and power system.
- Verify cell count and voltage requirements.
- Never short-circuit battery terminals.
- Do not puncture, crush, or physically damage the battery.
- Never use swollen or damaged batteries.
- Avoid excessive charging and discharging.
- Never leave a charging battery unattended.

### Charging

- Use a compatible LiPo balance charger.
- Follow the battery manufacturer's charging specifications.
- Charge on a suitable non-flammable surface.
- Keep the battery away from heat and flammable materials.
- Never charge a damaged battery.

### Storage

- Follow the manufacturer's recommended storage voltage.
- Store batteries in a suitable fire-resistant location.
- Keep batteries away from direct sunlight and extreme temperatures.
- Inspect batteries regularly.

## 5. Electrical Safety

Before connecting electronic components:

- Verify voltage compatibility.
- Check positive and negative polarity.
- Inspect solder joints.
- Check for short circuits.
- Confirm regulator output voltage.
- Ensure suitable wire thickness and current ratings.
- Avoid loose electrical connections.

Never connect an electronic component to a voltage higher than its rated input.

## 6. ESC and Motor Safety

Before testing:

1. Confirm ESC compatibility with the battery.
2. Check motor wiring.
3. Verify motor mounting.
4. Confirm the flight controller configuration.
5. Remove all propellers.
6. Keep the testing area clear.

Never attempt motor calibration or testing with propellers attached unless a specific procedure explicitly requires it and appropriate safeguards are in place.

## 7. ESP32 and Sensor Safety

The ESP32 and external sensors require suitable power supplies.

Precautions:

- Verify ESP32 operating voltage requirements.
- Check sensor logic-level compatibility.
- Use appropriate voltage regulation.
- Avoid incorrect GPIO connections.
- Confirm I2C wiring before powering the circuit.
- Check ultrasonic sensor echo voltage compatibility with ESP32 GPIO.
- Avoid powering multiple modules from an overloaded regulator.

## 8. Flight Testing Safety

Before any flight:

- Inspect the frame.
- Inspect motors and propellers.
- Verify battery condition.
- Check ESC connections.
- Verify flight controller configuration.
- Confirm motor order and rotation direction.
- Test failsafe behavior.
- Confirm arming and disarming behavior.
- Select a suitable open testing location.
- Keep spectators at a safe distance.

Initial flight testing should be performed in a controlled environment with appropriate supervision.

## 9. Emergency Procedures

### Battery Damage

If a battery becomes swollen, unusually hot, or damaged:

- Stop using it.
- Disconnect it only if safe to do so.
- Move away from the battery if it is heating, smoking, or venting.
- Follow appropriate battery emergency procedures.
- Never reuse a damaged battery.

### Loss of Communication

The flight controller must have an appropriately configured failsafe.

The drone must not depend on continuous Wi-Fi connectivity from a phone to maintain stable flight.

### Unexpected Motor Behavior

- Keep clear of the drone.
- Do not approach rotating propellers.
- Use the established disarming or emergency procedure when safe.
- Disconnect power only when it is safe to do so.

## 10. Testing Checklist

Before electronics testing:

- [ ] Propellers removed
- [ ] Wiring inspected
- [ ] Polarity verified
- [ ] Voltage compatibility checked
- [ ] Power supply checked
- [ ] Testing area cleared

Before flight testing:

- [ ] Frame inspected
- [ ] Propellers inspected
- [ ] Motor direction verified
- [ ] ESC configuration checked
- [ ] Flight controller configured
- [ ] Failsafe tested
- [ ] Battery inspected
- [ ] Testing area secured
- [ ] Local operating requirements checked

## 11. Regulatory Compliance

All outdoor flight operations must follow applicable Indian drone regulations and restrictions.

Before flying, verify the relevant airspace permissions, operational requirements, and restrictions using official government resources.

## 12. Conclusion

Safe development requires careful planning, testing, and inspection.

No experiment or performance improvement should take priority over the safety of people, property, and equipment.

---

**Project:** AeroHero-UAV  
**Document:** Safety Guidelines  
**Version:** 1.0
