# AeroHero-UAV — Safety Guidelines

## 1. Introduction

Safety is a fundamental requirement throughout the design, assembly, configuration, testing, and operation of AeroHero-UAV.

This project combines high-speed rotating propellers, high-current electrical components, LiPo batteries, wireless communication, an ESP32 companion controller, and a dedicated flight controller (FC). A failure in any of these systems can cause injury or property damage.

The project will be tested in two stages:

1. **RC baseline testing:** use an available compatible transmitter and receiver to validate the flight controller, ESCs, motors, configuration, and failsafe behavior.
2. **Web GCS development and evaluation:** develop and validate the smartphone browser-based Ground Control Station (GCS) as the planned primary pilot-control interface.

The RC test arrangement does not replace the project's Web GCS objective. It provides a way to establish and compare a baseline before phone-based control is evaluated.

No stage may proceed until the relevant safety checks have passed.

## 2. General Safety Rules

- Never operate the drone near people, animals, roads, buildings, or other hazards.
- Use a suitable, open, controlled test area and keep spectators well away.
- Do not conduct indoor flight tests unless the aircraft and test environment are specifically designed for that purpose.
- Inspect the frame, wiring, fasteners, battery, motors, and electronics before each powered test.
- Keep a suitable fire-safety arrangement available, and follow the battery manufacturer's emergency guidance.
- Never leave a powered drone or charging battery unattended.
- Keep hands, hair, clothing, tools, and loose objects away from propellers and motors.
- Do not work on exposed powered circuitry unless the procedure requires it and appropriate precautions are in place.
- Stop testing immediately if the aircraft behaves unexpectedly, a component overheats, a battery is damaged, or control/telemetry becomes unreliable.
- Follow applicable Indian drone regulations and site-specific restrictions.

## 3. Propeller Safety

Drone propellers can cause serious injuries, including when a motor starts unexpectedly.

1. Remove **all propellers** during initial electronics integration, firmware development, motor-output checks, communication tests, and configuration work.
2. Keep propellers removed while testing arming/disarming commands, Web GCS inputs, stale-command rejection, and communication-loss behavior on the bench.
3. Never touch a rotating propeller or attempt to stop a motor by hand.
4. Inspect propellers for cracks, chips, deformation, and damaged mounting holes.
5. Confirm propeller orientation, motor order, and rotation direction using a safe propeller-off procedure before any flight.
6. Install propellers only for a planned flight test after all required bench checks have passed.
7. Keep everyone clear of the aircraft whenever the propulsion system is powered.

**Important:** Initial motor and ESC testing must be performed with propellers removed. A software disarm command is not a substitute for physically removing propellers during bench work.

## 4. LiPo Battery Safety

Lithium-polymer batteries can deliver very high current and can catch fire if damaged, short-circuited, charged incorrectly, or misused.

### Safe handling

- Use a battery whose cell count, voltage range, connector, and current capability are compatible with the complete power system.
- Verify polarity before connecting the battery.
- Never short-circuit, puncture, crush, bend, or expose a battery to excessive heat.
- Never use a swollen, punctured, leaking, unusually hot, or otherwise damaged battery.
- Do not leave a battery connected when it is not needed for the test.
- Inspect battery leads, connectors, and insulation before use.

### Charging and storage

- Use a compatible LiPo balance charger and the battery manufacturer's specified settings.
- Charge on a suitable non-flammable surface in an appropriate location.
- Never leave a charging battery unattended.
- Do not charge a damaged battery.
- Follow the manufacturer's storage-voltage and temperature guidance.
- Store batteries in a suitable fire-resistant location, away from combustible materials.
- If a battery becomes hot, swollen, emits an unusual smell, vents, or smokes, move away and follow appropriate battery emergency procedures. Do not handle a venting or smoking battery.

## 5. Electrical and Logic-Level Safety

Before connecting electronic components:

- Verify supply-voltage and current requirements for every module.
- Check positive and negative polarity.
- Inspect solder joints, connectors, insulation, and wire condition.
- Check for short circuits before applying power.
- Measure regulator output voltage before connecting sensitive electronics.
- Use wire and connectors rated for the expected current.
- Ensure grounds and signal references are connected as required by the selected interface.
- Do not assume two devices use compatible logic levels simply because they share a connector type.

Never connect a component to a voltage above its rated input. In particular, verify the ESP32 GPIO voltage limits and the output levels of every sensor and serial device before connecting signals.

## 6. Flight Controller, ESC, and Motor Safety

The dedicated flight controller is responsible for flight-critical functions, including onboard-IMU-based stabilization, arming logic, failsafe behavior, motor mixing, and motor-control outputs.

The ESP32 is a companion controller and wireless/communications bridge. **It must not directly drive the propulsion motors or replace the flight controller's stabilization and motor-control functions.**

Before ESC or motor testing:

1. Confirm ESC, motor, battery, and flight-controller compatibility.
2. Verify wiring, connector polarity, and power-distribution ratings.
3. Secure the frame and motor mounts.
4. Confirm the flight-controller firmware and configuration.
5. Remove all propellers.
6. Verify motor order and rotation direction using the flight controller's documented propeller-off procedure.
7. Confirm that arming and disarming work as expected.
8. Keep the battery disconnected while changing wiring.

Do not assume that a protocol, connector, firmware feature, or control method is supported until it has been checked against the exact selected hardware and firmware versions.

## 7. ESP32, Sensors, and Communication Safety

The ESP32 is intended to provide Wi-Fi connectivity, host the smartphone Web GCS interface, validate incoming control requests, exchange supported commands and telemetry with the flight controller, and read external experimental sensors.

- Verify ESP32 supply voltage and regulator capacity.
- Check every sensor's supply and signal-level requirements.
- Confirm I2C wiring and pin assignments before powering the circuit.
- Check ultrasonic sensor Echo voltage compatibility; use appropriate level shifting or a divider where required by the sensor and ESP32 specifications.
- Confirm UART voltage levels, baud rate, pin mapping, and protocol compatibility before connecting the ESP32 to the flight controller.
- Do not allow sensor faults or a blocked communication task to prevent safety-critical command handling.
- Treat external MPU6050 and ultrasonic readings as supplementary experiments. The flight controller's own supported onboard IMU and estimator remain responsible for flight stabilization.
- Log communication errors and reject malformed, out-of-range, or stale control inputs.

### Wireless control precautions

The phone-to-ESP32 link may experience latency, interference, packet loss, browser suspension, Wi-Fi disconnection, or phone power loss.

The system must therefore be designed and tested so that:

- Missing or delayed phone commands are detected.
- Stale control values are not held indefinitely as if they were fresh pilot input.
- The ESP32 does not continue sending apparently healthy pilot-input or GCS-heartbeat messages after the phone link has been lost.
- The flight controller can independently detect loss of its required control/GCS input and execute its configured failsafe.
- Reconnection does not automatically arm the aircraft or unexpectedly resume an old command.
- Only one pilot-control source is active at a time unless a deliberate control-arbitration design has been implemented and validated.

The exact watchdog timeouts and failsafe actions must be selected for the final flight-controller firmware and communication architecture, then verified in simulation and propeller-off tests. Do not assume that a generic timeout value is safe for every configuration.

## 8. Stage A — RC Baseline Testing

An available compatible RC transmitter and receiver may be used to establish the initial baseline. The project does not require replacing its planned smartphone Web GCS with a conventional RC-only control system.

Before powering the aircraft:

- Verify that the receiver, flight controller, firmware, channel mapping, and failsafe configuration are compatible.
- Confirm that arming, disarming, throttle behavior, and required flight modes are correctly configured.
- Remove propellers for all initial configuration and bench tests.
- Test receiver signal-loss behavior using the flight controller's documented procedure.
- Confirm the configured failsafe action is appropriate for the aircraft and test environment.
- Verify that no unexpected control source can arm or command the aircraft.

A controlled RC baseline flight may be considered only after the aircraft has passed the required propeller-off checks, failsafe tests, configuration checks, and pre-flight inspection. Use an appropriate open site, suitable supervision, and applicable permissions.

Record the firmware version, configuration, battery, test conditions, observed behavior, and any issues. Do not proceed to Web GCS flight evaluation merely because the RC baseline succeeded.

## 9. Stage B — Smartphone Web GCS Testing

The planned Web GCS will run in a phone browser and provide the intended pilot interface, including supported virtual-stick/throttle inputs, arming/disarming requests, supported mode selection, connection status, telemetry, and diagnostics.

The intended control path is:

**Phone browser → Wi-Fi → ESP32 → verified flight-controller interface → flight controller → ESCs → motors**

The flight controller remains responsible for stabilization, arming checks, failsafe actions, motor mixing, and motor outputs.

### Required propeller-off tests

Before any phone-controlled flight is considered:

1. Verify that the phone connects to the correct Web GCS and that connection state is displayed accurately.
2. Verify that valid commands reach the ESP32 and are checked before forwarding.
3. Verify that malformed, out-of-range, delayed, and stale commands are rejected.
4. Disconnect Wi-Fi or close/suspend the phone browser and confirm that loss of the phone link is detected.
5. Confirm that the ESP32 does not mask phone-link loss by continuing to send misleading healthy pilot-input or heartbeat messages.
6. Test ESP32 restart, flight-controller communication loss, and recovery behavior.
7. Confirm that reconnecting does not automatically arm the aircraft or replay old commands.
8. Verify arming, disarming, throttle/joystick mapping, and supported mode requests with propellers removed.
9. Verify the flight controller's independent failsafe behavior for the selected control architecture.
10. Confirm that the system does not accept conflicting pilot inputs from the RC receiver and Web GCS at the same time.

### Before any Web GCS-controlled flight

- Complete the propeller-off tests above.
- Validate the control and failsafe design in an appropriate simulator or hardware-in-the-loop setup where available.
- Review logs for latency, packet loss, stale commands, resets, and unexpected state changes.
- Confirm the flight controller's failsafe configuration and recovery behavior.
- Conduct a controlled evaluation with a conservative test plan, suitable supervision, and a safe test area.
- Stop immediately if command latency, link quality, telemetry, or failsafe behavior is uncertain.

A phone interface displaying connected status is not proof that the complete control path is safe. Do not fly using Web GCS until the end-to-end control path and loss-of-communication behavior have been demonstrated and reviewed.

## 10. Flight Testing Safety

Before any flight, whether using the RC baseline or the Web GCS:

- Inspect the frame, fasteners, motor mounts, and landing structure.
- Inspect propellers and confirm correct installation and orientation.
- Verify motor order and rotation direction.
- Check battery condition, connectors, and power distribution.
- Confirm the flight-controller configuration and firmware version.
- Verify arming and disarming behavior.
- Test the applicable control-link and flight-controller failsafes.
- Confirm the selected control source and ensure other sources cannot issue conflicting commands.
- Check the weather, site conditions, airspace restrictions, and emergency landing area.
- Keep spectators and uninvolved people outside the test area.
- Have a clear abort procedure and a responsible person supervising the test.

Initial flights must be conservative and conducted only in a suitable controlled environment. Do not attempt racing maneuvers during baseline or first Web GCS evaluation flights.

## 11. Emergency Procedures

### Battery damage or overheating

- Stop the test.
- Do not handle a battery that is smoking, venting, or dangerously hot.
- Move people away and follow appropriate battery emergency procedures.
- Disconnect power only if it is safe to do so.
- Never reuse a damaged battery.

### Loss of RC or Web GCS communication

- The flight controller must have an independently configured and tested failsafe appropriate to the selected firmware and operating conditions.
- Do not rely on the phone, browser, Wi-Fi router, or ESP32 alone to recover a lost control link.
- The ESP32 must not conceal a disconnected phone by continuing to report a healthy pilot-control link.
- Follow the documented failsafe response and keep people clear of the aircraft.
- Do not attempt to resume control by sending old or queued commands after reconnection.

### Unexpected motor behavior

- Keep clear of the aircraft and propellers.
- Use the established disarm or emergency procedure when it is safe to do so.
- Do not approach the aircraft until all motors have stopped and the system is safe.
- Disconnect the battery only when it is safe to do so.
- Investigate the cause with propellers removed before powering the system again.

## 12. Testing Checklists

### A. Electronics and communication bench test

- [ ] All propellers removed
- [ ] Frame and motors secured
- [ ] Wiring and polarity inspected
- [ ] Supply voltages measured and verified
- [ ] Regulator capacity checked
- [ ] Sensor and UART logic levels verified
- [ ] Flight-controller firmware and configuration recorded
- [ ] Motor outputs checked using a documented propeller-off procedure
- [ ] Arming and disarming behavior checked
- [ ] RC receiver signal-loss behavior checked, if used
- [ ] Phone disconnect and Wi-Fi loss behavior checked
- [ ] ESP32 restart and FC communication-loss behavior checked
- [ ] Stale and malformed commands rejected
- [ ] FC independent failsafe verified
- [ ] No conflicting pilot-control sources

### B. RC baseline flight readiness

- [ ] RC equipment and channel mapping verified
- [ ] Receiver failsafe configured and tested
- [ ] Flight-controller configuration reviewed
- [ ] Motor order and rotation direction verified
- [ ] Propellers inspected and correctly installed
- [ ] Battery and power system inspected
- [ ] Arming/disarming checked
- [ ] Test area and emergency plan prepared
- [ ] Applicable permissions and restrictions checked
- [ ] Test conditions and responsible supervision confirmed

### C. Web GCS flight evaluation readiness

- [ ] All RC baseline and general pre-flight checks completed
- [ ] Phone-to-ESP32-to-FC command path verified
- [ ] Command freshness and range validation verified
- [ ] Phone/browser disconnect behavior verified
- [ ] ESP32 does not mask phone-link loss
- [ ] FC independent failsafe verified
- [ ] Reconnection cannot replay old commands or auto-arm
- [ ] Single active pilot-control source confirmed
- [ ] Simulation and propeller-off validation completed
- [ ] Logs reviewed and unresolved faults addressed
- [ ] Conservative test plan and abort procedure prepared
- [ ] Suitable site, supervision, and permissions confirmed

## 13. Regulatory Compliance

All outdoor flight operations must comply with applicable Indian drone regulations, airspace restrictions, and site-specific requirements.

Before flying, verify current requirements and permissions using official government resources. Project testing approval, a clear test area, or successful bench tests do not automatically authorize outdoor flight.

## 14. Conclusion

Safe development requires deliberate design, staged validation, careful inspection, and independent failsafe behavior.

The RC baseline is an initial testing stage; the smartphone Web GCS remains the planned primary pilot-control interface. Neither a successful RC flight nor a connected phone interface alone proves that the complete system is safe.

No experiment, feature, or performance improvement should take priority over the safety of people, property, and equipment.

---

**Project:** AeroHero-UAV  
**Document:** Safety Guidelines  
**Version:** 2.0


## 12. ArduPilot-specific GCS failsafe requirements

ArduPilot Copter is the selected flight firmware. When the smartphone GCS is the pilot-control source, the GCS failsafe must be configured and tested for the exact Copter firmware and vehicle setup.

- Review the official ArduPilot Copter GCS failsafe documentation before configuring the aircraft.
- Review `FS_GCS_ENABLE`, `FS_GCS_TIMEOUT`, and `FS_OPTIONS` in the exact firmware version's parameter documentation. Do not copy generic parameter values without evaluating the airframe, flight modes, GPS availability, test area, and intended loss-of-link behavior.
- Verify `MAV_GCS_SYSID` and `MAV_OPTIONS`. If the GCS source-ID filter is enabled, the ESP32 MAVLink sender system ID must be inside the configured accepted range.
- If an RC backup is connected, test the documented MAVLink-input precedence and `RC_OVERRIDE_TIME` fallback. Evaluate the ArduPilot RC Override Enable auxiliary function as a deliberate pilot-takeover mechanism. Do not assume takeover works until tested with the selected receiver, firmware and switch configuration.
- The ESP32 must not continue transmitting a healthy MAVLink GCS heartbeat after the phone pilot session expires or the 20 Hz pilot-input stream becomes stale. A 1 Hz browser keepalive ping is not evidence of fresh pilot input. Otherwise, the autopilot may not recognize loss of the actual pilot-control link.
- Stop forwarding stale joystick/throttle inputs and stop the GCS heartbeat, require a fresh control session after reconnection, and never auto-arm or replay the previous command.
- Verify the chosen failsafe action in ArduPilot SITL first, then repeat communication-loss tests with propellers removed.
- Keep all other applicable ArduPilot failsafes and pre-arm checks enabled unless a documented engineering review establishes otherwise. Do not bypass arming checks just to make GCS-only operation work.
- GCS-only operation is supported by ArduPilot Copter documentation, but ArduPilot generally recommends an RC system as the primary control method. Our arranged RC equipment is for baseline tests and early backup evaluation; the custom phone GCS remains the project's intended primary interface.

Official references:
- https://ardupilot.org/copter/docs/common-gcs-only-operation.html
- https://ardupilot.org/copter/docs/parameters.html
- https://ardupilot.org/dev/docs/mavlink-rcinput.html
- https://ardupilot.org/dev/docs/mavlink-basics.html
