# ESP32 and Ultrasonic Sensor Wiring

## 1. Purpose

This document describes the connection between an ESP32 development board and an ultrasonic distance sensor.

The sensor estimates distance by transmitting ultrasonic sound waves and measuring the time taken for the reflected signal to return.

In AeroHero-UAV, it is intended for close-range distance measurement and experimental obstacle detection.

It is not intended to replace a dedicated navigation or collision-avoidance system on a high-speed racing drone.

## 2. Required Components

| Component | Quantity |
|---|---:|
| ESP32 development board | 1 |
| HC-SR04-compatible ultrasonic sensor | 1 |
| Voltage divider or suitable logic-level shifter | 1 |
| Jumper wires | As required |

**Note:** Confirm the exact ultrasonic sensor model before following this wiring reference.

## 3. Proposed Pin Mapping

For a typical ESP32 DevKit board:

| Ultrasonic Pin | ESP32 Connection | Function |
|---|---|---|
| VCC | 5V supply, if required by the sensor | Power |
| GND | Common GND | Ground |
| TRIG | GPIO 5 | Trigger signal |
| ECHO | GPIO 18 through voltage-level conversion | Echo signal |

These GPIO assignments are provisional and must be checked against the actual ESP32 board.

## 4. Important: Echo Voltage Protection

Many HC-SR04-compatible sensors provide a 5V Echo output.

ESP32 GPIO pins are not 5V tolerant.

Therefore, **never connect a 5V Echo output directly to an ESP32 GPIO pin.**

Use a suitable logic-level shifter or a correctly calculated resistor voltage divider.

### Example resistor-divider concept

```text
Ultrasonic ECHO
       |
       |
      R1
       |
       +----------> ESP32 GPIO 18
       |
      R2
       |
      GND
```

The output voltage is determined by:

Vout = Vin × R2 / (R1 + R2)

Choose resistor values that bring the Echo signal into a safe ESP32 input-voltage range. Verify the actual sensor output voltage and ESP32 specifications before connecting.

## 5. Connection Diagram

```text
     Ultrasonic Sensor             ESP32
     +---------------+          +-----------+
     |               |          |           |
     | VCC           |--------->| 5V supply |
     | GND           |--------->| GND       |
     | TRIG          |<---------| GPIO 5    |
     | ECHO          |--[Level]-->| GPIO 18  |
     |               |          |           |
     +---------------+          +-----------+
```

The sensor supply must match its datasheet. The Echo connection must include suitable voltage-level protection.

## 6. Working Principle

1. ESP32 sends a short trigger pulse.
2. The ultrasonic sensor transmits an ultrasonic burst.
3. The sound wave reflects from an object.
4. The Echo signal indicates the travel time.
5. ESP32 calculates an estimated distance.

The approximate distance formula is:

Distance (cm) = Echo time (microseconds) × 0.0343 / 2

The division by two accounts for the sound travelling to the object and returning.

## 7. Basic Testing Code

```cpp
#define TRIG_PIN 5
#define ECHO_PIN 18

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);
}

void loop() {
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

  if (duration == 0) {
    Serial.println("No echo detected");
  } else {
    float distance = duration * 0.0343 / 2.0;

    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");
  }

  delay(200);
}
```

## 8. Expected Output

Example Serial Monitor output:

```text
Distance: 45.32 cm
Distance: 44.91 cm
Distance: 46.10 cm
No echo detected
```

Actual readings depend on the sensor, object surface, distance, and surrounding conditions.

## 9. Limitations

Ultrasonic sensors have limitations:

- Soft materials may absorb sound.
- Angled surfaces may reflect sound away from the sensor.
- Environmental conditions can affect measurements.
- Measurement range and update rate are limited.
- Vibration and propeller airflow may affect practical installation.

A single ultrasonic sensor cannot provide reliable all-direction obstacle detection.

## 10. Testing Checklist

- [ ] Confirm the sensor model.
- [ ] Verify its supply voltage.
- [ ] Install Echo voltage protection.
- [ ] Verify ESP32 GPIO assignments.
- [ ] Test readings at different distances.
- [ ] Record measurement errors.
- [ ] Check for unstable readings.
- [ ] Document the final physical wiring.

## 11. Safety Note

Do not connect a 5V Echo output directly to an ESP32 GPIO.

Perform initial testing with the drone's propellers removed and the propulsion system disconnected.

**Document status:** Initial wiring reference — physical hardware verification pending.
