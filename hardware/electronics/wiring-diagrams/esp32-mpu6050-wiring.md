# ESP32 and MPU6050 Wiring

## 1. Purpose

This document describes the I2C connection between the ESP32 development board and the MPU6050 sensor module.

The MPU6050 provides:
- 3-axis accelerometer measurements
- 3-axis gyroscope measurements
- Motion and orientation-related data

In AeroHero-UAV, it is initially used for sensor experiments and monitoring through the ESP32 companion system.

**Important:** This connection is not a substitute for a dedicated flight controller's flight-stabilization sensors.

## 2. Required Components

| Component | Quantity |
|---|---:|
| ESP32 development board | 1 |
| MPU6050 module | 1 |
| Jumper wires | As required |
| USB cable or suitable regulated supply | 1 |

## 3. I2C Connection

The following pin mapping is a proposed configuration for a typical ESP32 DevKit board.

| MPU6050 Pin | ESP32 Pin | Function |
|---|---|---|
| VCC | 3.3V, if supported by the module | Power |
| GND | GND | Ground |
| SDA | GPIO 21 | I2C data |
| SCL | GPIO 22 | I2C clock |

**Note:** Confirm the exact MPU6050 breakout-board voltage requirements. Some modules include voltage regulation and level shifting, while others do not.

## 4. Connection Diagram

```text
       ESP32 DevKit                  MPU6050
      +-----------+                +---------+
      |           |                |         |
      | 3.3V      |--------------->| VCC     |
      | GND       |--------------->| GND     |
      | GPIO 21   |<-------------->| SDA     |
      | GPIO 22   |<-------------->| SCL     |
      |           |                |         |
      +-----------+                +---------+
```

This diagram represents the basic I2C connection. Verify the voltage and pull-up requirements of the actual modules before connecting them.

## 5. Understanding I2C

I2C is a two-wire communication protocol.

- SDA carries data between the ESP32 and MPU6050.
- SCL provides the clock signal.
- Both devices require a compatible logic voltage.
- I2C devices use addresses to communicate.

The commonly used MPU6050 I2C address is `0x68`. It can be `0x69` depending on the AD0 pin configuration.

## 6. Software Requirements

Install these Arduino IDE libraries:

- Adafruit MPU6050
- Adafruit Unified Sensor
- Adafruit BusIO, if required by the library installation

The ESP32 board package must also be installed and the correct board selected in Arduino IDE.

## 7. Basic Connection Test

After checking the wiring, upload this test program.

```cpp
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

Adafruit_MPU6050 mpu;

void setup() {
  Serial.begin(115200);

  Wire.begin(21, 22);

  if (!mpu.begin()) {
    Serial.println("MPU6050 not detected!");
    while (1) {
      delay(10);
    }
  }

  Serial.println("MPU6050 Connected Successfully!");

  mpu.setAccelerometerRange(
    MPU6050_RANGE_8_G
  );

  mpu.setGyroRange(
    MPU6050_RANGE_500_DEG
  );

  mpu.setFilterBandwidth(
    MPU6050_BAND_21_HZ
  );
}

void loop() {
  sensors_event_t accel, gyro, temp;

  mpu.getEvent(&accel, &gyro, &temp);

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

  Serial.println("----------------------");

  delay(500);
}
```

## 8. Expected Output

When the connection is successful, the Serial Monitor should display:

```text
MPU6050 Connected Successfully!

Acceleration X: ...
Acceleration Y: ...
Acceleration Z: ...

Gyroscope X: ...
Gyroscope Y: ...
Gyroscope Z: ...
```

Keep the Serial Monitor baud rate at `115200`.

The readings should change when the sensor is moved or rotated.

## 9. Troubleshooting

| Problem | Possible Cause |
|---|---|
| MPU6050 not detected | Incorrect SDA/SCL wiring |
| No Serial output | Incorrect baud rate or board selection |
| Unstable readings | Loose wires or electrical noise |
| Incorrect readings | Sensor orientation or calibration |
| Sensor not powering up | Incorrect supply voltage |

## 10. Pending Verification

- Confirm the exact ESP32 board model.
- Confirm the MPU6050 breakout-board voltage requirements.
- Verify the I2C address.
- Test sensor readings.
- Record the actual pin mapping used in the assembled hardware.

## 11. Safety and Design Note

The MPU6050 connected to the ESP32 is intended for companion-system experiments and sensor-data processing.

The racing drone must use a suitable dedicated flight controller for real-time stabilization and motor control.

**Document status:** Initial wiring reference — physical hardware verification pending.
