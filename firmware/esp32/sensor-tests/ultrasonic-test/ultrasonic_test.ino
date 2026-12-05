```cpp
/*
 * Project: AeroHero-UAV
 * Module: Ultrasonic Sensor Test
 * Board: ESP32
 *
 * Purpose:
 * Measure distance using an ultrasonic sensor.
 */

#define TRIG_PIN 5
#define ECHO_PIN 18

#define SOUND_SPEED 0.0343

void setup() {

  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("================================");
  Serial.println("       AEROHERO-UAV");
  Serial.println("     ULTRASONIC TEST");
  Serial.println("================================");

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);

  Serial.println("Ultrasonic Sensor Initialized!");
}

void loop() {

  // Ensure trigger starts LOW
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  // Generate 10 microsecond trigger pulse
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Measure Echo pulse duration
  unsigned long duration = pulseIn(
    ECHO_PIN,
    HIGH,
    30000
  );

  if (duration == 0) {

    Serial.println("No echo detected!");

  } else {

    // Calculate distance in centimetres
    float distance = duration * SOUND_SPEED / 2.0;

    Serial.print("Distance: ");
    Serial.print(distance, 2);
    Serial.println(" cm");
  }

  delay(200);
}
```
