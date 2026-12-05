```cpp
/*
 * Project: AeroHero-UAV
 * Module: Combined Sensor Integration
 * Board: ESP32
 *
 * Sensors:
 * 1. MPU6050 - Accelerometer and Gyroscope
 * 2. Ultrasonic - Distance Measurement
 */

#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

// MPU6050 I2C pins
#define SDA_PIN 21
#define SCL_PIN 22

// Ultrasonic pins
#define TRIG_PIN 5
#define ECHO_PIN 18

#define SOUND_SPEED 0.0343

Adafruit_MPU6050 mpu;

unsigned long previousMillis = 0;
const unsigned long interval = 300;

void setup() {

  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("================================");
  Serial.println("         AEROHERO-UAV");
  Serial.println("    COMBINED SENSOR TEST");
  Serial.println("================================");

  // Initialize I2C
  Wire.begin(SDA_PIN, SCL_PIN);

  // Initialize ultrasonic sensor
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);

  // Initialize MPU6050
  if (!mpu.begin()) {

    Serial.println("ERROR: MPU6050 not detected!");

    while (true) {
      delay(100);
    }
  }

  Serial.println("MPU6050 Connected Successfully!");
  Serial.println("Ultrasonic Sensor Initialized!");

  mpu.setAccelerometerRange(
    MPU6050_RANGE_8_G
  );

  mpu.setGyroRange(
    MPU6050_RANGE_500_DEG
  );

  mpu.setFilterBandwidth(
    MPU6050_BAND_21_HZ
  );

  Serial.println("System Initialization Complete!");
  Serial.println("--------------------------------");
}

void loop() {

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {

    previousMillis = currentMillis;

    readMPU6050();
    readUltrasonic();
  }
}

void readMPU6050() {

  sensors_event_t accel;
  sensors_event_t gyro;
  sensors_event_t temp;

  mpu.getEvent(&accel, &gyro, &temp);

  Serial.println("----- MPU6050 DATA -----");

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

  Serial.print("Temperature: ");
  Serial.print(temp.temperature);
  Serial.println(" C");
}

void readUltrasonic() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(
    ECHO_PIN,
    HIGH,
    30000
  );

  Serial.println("----- ULTRASONIC DATA -----");

  if (duration == 0) {

    Serial.println("No echo detected!");

  } else {

    float distance = duration * SOUND_SPEED / 2.0;

    Serial.print("Distance: ");
    Serial.print(distance, 2);
    Serial.println(" cm");
  }

  Serial.println("============================");
}
```
