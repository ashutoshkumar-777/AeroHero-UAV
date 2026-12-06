
# AeroHero-UAV — Working Principle

## 1. Introduction

AeroHero-UAV operates on the principle of controlled thrust generation and flight stabilization.

A quadcopter uses four independently controlled brushless motors to generate lift, maintain balance, and change its direction of movement.

The flight controller continuously processes sensor measurements and adjusts motor outputs to maintain the desired flight attitude.

## 2. Basic Working Principle

The working process can be divided into five stages:

1. Sensor measurement
2. Attitude estimation
3. Flight-control computation
4. Motor signal generation
5. Thrust generation and drone movement

## 3. Sensor Measurement

Sensors provide information about the drone's movement and orientation.

### 3.1 Accelerometer

The accelerometer measures acceleration along three axes:

- X-axis
- Y-axis
- Z-axis

It can help estimate the drone's orientation relative to gravity when the drone is not undergoing significant linear acceleration.

### 3.2 Gyroscope

The gyroscope measures angular velocity around three axes:

- Roll rate
- Pitch rate
- Yaw rate

These measurements help the flight controller understand how quickly the drone is rotating.

### 3.3 Sensor Fusion

Accelerometer and gyroscope measurements have different characteristics.

- The accelerometer provides a gravity reference but can be affected by vibration and linear acceleration.
- The gyroscope provides responsive rotational measurements but accumulates drift over time.

Flight-control systems combine sensor measurements using suitable estimation algorithms.

**Important:** The dedicated flight controller uses its own onboard IMU for flight stabilization. The external ESP32 and MPU6050 are intended for supplementary experiments.

## 4. Flight Stabilization

The flight controller compares the desired attitude or angular rate with the measured state of the drone.

The difference between the desired and measured values is called the error.

A control algorithm processes this error and calculates corrections to the motor outputs.

A commonly used control method is PID control.

### PID Controller

PID stands for:

- Proportional
- Integral
- Derivative

The controller output can be represented as:

u(t) = Kp × e(t) + Ki × ∫e(t)dt + Kd × de(t)/dt

Where:

- e(t) = Error
- Kp = Proportional gain
- Ki = Integral gain
- Kd = Derivative gain
- u(t) = Controller output

The actual controller implementation depends on the selected flight-control firmware.

## 5. Quadrotor Movement

A quadcopter generally uses four motors arranged in an X or plus configuration.

### 5.1 Throttle

Increasing the collective thrust of all four motors increases the total upward force.

Reducing thrust decreases the upward force.

### 5.2 Roll

Roll is rotation around the longitudinal axis.

The flight controller changes the relative thrust of the left and right motor pairs to produce a rolling moment.

### 5.3 Pitch

Pitch is rotation around the lateral axis.

The flight controller changes the relative thrust of the front and rear motor pairs to produce a pitching moment.

### 5.4 Yaw

Yaw is rotation around the vertical axis.

The controller changes the relative reaction torque produced by the clockwise and counterclockwise rotating motor groups.

The exact motor mixing depends on the frame layout and motor rotation directions.

## 6. ESC and Motor Operation

The Electronic Speed Controller (ESC) receives motor commands from the flight controller.

The ESC controls the electrical power delivered to the brushless motor.

A brushless motor uses electronically switched phases to generate rotational motion.

The rotating propeller accelerates air downward, producing an upward reaction force called thrust.

## 7. Role of ESP32

The ESP32 acts as a companion embedded system.

Its planned functions include:

- Reading external sensor measurements.
- Processing experimental data.
- Collecting ultrasonic distance readings.
- Transmitting telemetry to the Ground Control Station.
- Supporting wireless communication experiments.

The ESP32 is not responsible for primary flight stabilization or direct motor control.


## 8. Ground Control Station Operation

The Ground Control Station (GCS) is a custom, mobile-friendly web application accessed through a smartphone browser.

It provides two-way communication between the pilot and the drone through the ESP32 companion system.

### 8.1 Pilot Command Flow

1. The pilot operates the virtual joystick and throttle controls on the smartphone.
2. The web application sends pilot-input requests to the ESP32 using Wi-Fi and WebSocket communication.
3. The ESP32 validates incoming messages and checks communication conditions.
4. Validated inputs are forwarded through the selected, compatible flight-controller interface.
5. The flight controller processes the supported pilot inputs.
6. The flight controller performs stabilization, motor mixing, and motor output generation.

The ESP32 must never directly control individual motors or replace the flight controller.

### 8.2 Telemetry Flow

1. The flight controller generates available flight-status and telemetry data.
2. The ESP32 receives supported data through the selected flight-controller interface.
3. The ESP32 also collects supplementary measurements from external sensors.
4. The ESP32 transmits the available telemetry to the smartphone through Wi-Fi and WebSocket.
5. The GCS displays connection status, sensor readings, and other supported flight information.

### 8.3 Communication and Safety

- The flight-controller communication protocol will be selected after hardware and firmware compatibility checks.
- Incoming commands must be validated before forwarding.
- Arming and disarming requests must follow the flight controller's supported safety mechanisms.
- Communication loss must trigger appropriate, independently configured flight-controller failsafe behaviour.
- An emergency disarm request must be implemented and tested.
- A smartphone Wi-Fi connection must not be treated as a guaranteed or proven flight-safety mechanism.

The GCS is intended to provide both pilot-input functionality and telemetry monitoring. Its suitability for racing must be validated through testing and checked against event rules.


## 9. Complete Working Sequence


```text
Power ON
   |
   v
System Initialization
   |
   v
Flight Controller Self Checks
   |
   v
Arming Safety Checks
   |
   v
Pilot operates Smartphone GCS
   |
   v
Wi-Fi / WebSocket Communication
   |
   v
ESP32 Command Validation
   |
   v
Supported Flight Controller Interface
   |
   v
Flight Controller
   |
   v
Stabilization and Control Algorithm
   |
   v
Motor Output Signals
   |
   v
ESC
   |
   v
Brushless Motors
   |
   v
Propeller Thrust
   |
   v
Drone Movement
```

Telemetry travels in the reverse direction from the flight controller and external sensors through the ESP32 to the smartphone GCS.

The actual communication protocol between the ESP32 and flight controller will be finalized after hardware selection and compatibility verification.


The ESP32 companion system separately collects supplementary sensor data and sends telemetry to the Ground Control Station.

## 10. Safety and Failure Handling

The system must account for possible failures such as:

- Sensor malfunction
- Communication loss
- Low battery voltage
- ESC malfunction
- Motor failure
- Flight-controller errors

The selected flight-control firmware must be configured with appropriate failsafe behavior.

The drone must not rely on a continuous Wi-Fi connection to maintain stable flight.

## 11. Conclusion

AeroHero-UAV combines mechanical, electronic, and software systems to create a functional racing drone.

Understanding the working principle of each subsystem is essential before attempting complete hardware integration and flight testing.

---

**Project:** AeroHero-UAV  
**Document:** Working Principle  
**Version:** 1.0
