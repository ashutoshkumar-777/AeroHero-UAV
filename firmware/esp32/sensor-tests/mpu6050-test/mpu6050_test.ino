/*
 * Project: AeroHero-UAV
 * Module: MPU6050 Sensor Test
 * Board: ESP32
 *
 * Purpose:
 * Read accelerometer, gyroscope and temperature
 * data from the MPU6050 using I2C.
 */

#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

// I2C pins for the typical ESP32 DevKit
#define SDA_PIN 21
#define SCL_PIN 22

Adafruit_MPU6050 mpu;

void setup() {

  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("================================");
  Serial.println("       AEROHERO-UAV");
  Serial.println("       MPU6050 TEST");
  Serial.println("================================");

  // Initialize I2C
  Wire.begin(SDA_PIN, SCL_PIN);

  // Initialize MPU6050
  if (!mpu.begin()) {

    Serial.println("ERROR: MPU6050 not detected!");

    while (true) {
      delay(100);
    }
  }

  Serial.println("MPU6050 Connected Successfully!");

  // Configure accelerometer
  mpu.setAccelerometerRange(
    MPU6050_RANGE_8_G
  );

  // Configure gyroscope
  mpu.setGyroRange(
    MPU6050_RANGE_500_DEG
  );

  // Configure filter bandwidth
  mpu.setFilterBandwidth(
    MPU6050_BAND_21_HZ
  );

  Serial.println("Sensor Configuration Complete!");
  Serial.println("--------------------------------");
}

void loop() {

  sensors_event_t accel;
  sensors_event_t gyro;
  sensors_event_t temp;

  // Read sensor data
  mpu.getEvent(&accel, &gyro, &temp);

  Serial.println("----- MPU6050 DATA -----");

  // Accelerometer readings
  Serial.print("Acceleration X: ");
  Serial.print(accel.acceleration.x);
  Serial.println(" m/s^2");

  Serial.print("Acceleration Y: ");
  Serial.print(accel.acceleration.y);
  Serial.println(" m/s^2");

  Serial.print("Acceleration Z: ");
  Serial.print(accel.acceleration.z);
  Serial.println(" m/s^2");

  // Gyroscope readings
  Serial.print("Gyroscope X: ");
  Serial.print(gyro.gyro.x);
  Serial.println(" rad/s");

  Serial.print("Gyroscope Y: ");
  Serial.print(gyro.gyro.y);
  Serial.println(" rad/s");

  Serial.print("Gyroscope Z: ");
  Serial.print(gyro.gyro.z);
  Serial.println(" rad/s");

  // Temperature reading
  Serial.print("Temperature: ");
  Serial.print(temp.temperature);
  Serial.println(" °C");

  Serial.println("------------------------");

  delay(500);
}
