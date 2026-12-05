# ESP32 MPU6050 and Ultrasonic Sensor Integration

## 1. Purpose

This document describes the integration of two sensors with the ESP32 companion system:

1. MPU6050 — motion and acceleration measurement.
2. Ultrasonic sensor — close-range distance measurement.

The objective is to collect data from both sensors using a single ESP32 and make it available for monitoring and future telemetry development.

## 2. System Overview

```text
              ESP32
                |
        +-------+-------+
        |               |
      I2C            GPIO Signals
        |               |
     MPU6050       Ultrasonic Sensor
        |               |
  Motion Data      Distance Data
        |               |
        +-------+-------+
                |
          Data Processing
                |
          Serial Monitoring
```

## 3. Required Components

| Component | Quantity |
|---|---:|
| ESP32 development board | 1 |
| MPU6050 module | 1 |
| HC-SR04-compatible ultrasonic sensor | 1 |
| Echo voltage-level converter | 1 |
| Jumper wires | As required |

## 4. Combined Pin Mapping

The following assignments are proposed for a typical ESP32 DevKit board.

| Component | Pin | ESP32 Connection |
|---|---|---|
| MPU6050 | SDA | GPIO 21 |
| MPU6050 | SCL | GPIO 22 |
| MPU6050 | VCC | 3.3V, if supported |
| MPU6050 | GND | GND |
| Ultrasonic | TRIG | GPIO 5 |
| Ultrasonic | ECHO | GPIO 18 through voltage-level conversion |
| Ultrasonic | VCC | Suitable 5V supply, if required |
| Ultrasonic | GND | GND |

Verify the actual board pinout and sensor specifications before connecting.

## 5. Combined Connection Diagram

```text
                     ESP32
               +----------------+
               |                |
               | GPIO 21 <----->| SDA
               | GPIO 22 <----->| SCL
               |                |
               | GPIO 5  ------>| TRIG
               | GPIO 18 <------| ECHO
               |                  through
               |                  level shifter
               |                |
               | 3.3V --------->| MPU6050 VCC
               | GND ---------->| Common GND
               +----------------+
                     |       |
                     |       |
                 MPU6050   Ultrasonic
```

The diagram is conceptual. The ultrasonic sensor may require a separate regulated 5V supply. Confirm its power requirements and the grounding arrangement before wiring.

## 6. Communication Interfaces

### MPU6050

The MPU6050 communicates through I2C.

- SDA: GPIO 21
- SCL: GPIO 22
- Typical I2C address: `0x68` or `0x69`, depending on AD0 configuration.

### Ultrasonic Sensor

The ultrasonic sensor uses two digital signals.

- TRIG: ESP32 sends a trigger pulse.
- ECHO: Sensor returns a pulse whose duration represents the measured travel time.

The Echo signal must be voltage-compatible with the ESP32.

## 7. Combined Testing Code

The following program reads both sensors.

```cpp
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

#define TRIG_PIN 5
#define ECHO_PIN 18

Adafruit_MPU6050 mpu;

void setup() {
  Serial.begin(115200);

  Wire.begin(21, 22);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);

  if (!mpu.begin()) {
    Serial.println("MPU6050 not detected!");
    while (1) {
      delay(10);
    }
  }

  Serial.println("MPU6050 Connected Successfully!");
  Serial.println("Ultrasonic Sensor Initialized!");
}

void loop() {

  // Read MPU6050
  sensors_event_t accel;
  sensors_event_t gyro;
  sensors_event_t temp;

  mpu.getEvent(&accel, &gyro, &temp);

  // Read Ultrasonic Sensor
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(
    ECHO_PIN,
    HIGH,
    30000
  );

  Serial.println("----- SENSOR DATA -----");

  Serial.print("Acceleration X: ");
  Serial.println(accel.acceleration.x);

  Serial.print("Acceleration Y: ");
  Serial.println(accel.acceleration.y);

  Serial.print("Acceleration Z: ");
  Serial.println(accel.acceleration.z);

  Serial.print("Gyroscope X: ");
  Serial.println(gyro.gyro.x);

  Serial.print("Gyroscope Y: ");
  Serial.println(gyro.gyro.y);

  Serial.print("Gyroscope Z: ");
  Serial.println(gyro.gyro.z);

  if (duration == 0) {
    Serial.println("Distance: No echo detected");
  } else {
    float distance = duration * 0.0343 / 2.0;

    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");
  }

  Serial.println("-----------------------");

  delay(300);
}
```

## 8. Software Requirements

Install the following Arduino IDE libraries:

- Adafruit MPU6050
- Adafruit Unified Sensor
- Adafruit BusIO, if required

Select the correct ESP32 board and COM port before uploading.

## 9. Expected Output

Example output:

```text
MPU6050 Connected Successfully!
Ultrasonic Sensor Initialized!

----- SENSOR DATA -----
Acceleration X: 0.12
Acceleration Y: 0.08
Acceleration Z: 9.74

Gyroscope X: 0.01
Gyroscope Y: 0.02
Gyroscope Z: 0.00

Distance: 42.56 cm
-----------------------
```

Values above are illustrative, not actual sensor measurements.

## 10. Troubleshooting

| Problem | Possible Cause |
|---|---|
| MPU6050 not detected | Incorrect I2C wiring or address |
| Ultrasonic gives no reading | Incorrect wiring or object outside sensor range |
| ESP32 restarts | Insufficient or unstable power |
| Distance fluctuates | Sensor noise or reflective surface |
| Both sensors fail together | Power or grounding issue |
| ESP32 GPIO damage | Possible 5V Echo connection without protection |

## 11. Testing Procedure

1. Verify all power and signal connections.
2. Confirm Echo voltage protection.
3. Upload the combined program.
4. Open Serial Monitor at 115200 baud.
5. Move the MPU6050 gently and observe acceleration and gyroscope readings.
6. Place an object at different distances and observe ultrasonic readings.
7. Test both sensors simultaneously.
8. Record any errors or unstable measurements.

Perform these tests with propellers removed and the propulsion system disconnected.

## 12. Limitations and Future Development

This integration is an initial sensor-monitoring subsystem.

Future improvements may include:

- Sensor calibration.
- Data filtering.
- Structured telemetry packets.
- Wi-Fi-based sensor monitoring.
- Ground Control Station integration.
- Sensor-data logging.

The ESP32 sensor subsystem must remain separate from flight-critical stabilization and motor control. A dedicated flight controller is responsible for actual flight stabilization.

**Document status:** Combined sensor integration reference — hardware verification pending.
