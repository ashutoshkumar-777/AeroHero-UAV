
# AeroHero-UAV — ESP32 Pin Mapping

## 1. Introduction

This document defines the planned GPIO connections for the ESP32 companion subsystem.

The initial electronics setup includes:

- ESP32 development board
- MPU6050 IMU module
- Ultrasonic distance sensor
- Regulated power supply

The pin assignments below are proposed for an ESP32 DevKit-style board. They must be verified against the exact board variant before wiring.

## 2. ESP32 Pin Assignment

| ESP32 GPIO | Connected Component | Function |
|---|---|---|
| GPIO 21 | MPU6050 SDA | I2C Data |
| GPIO 22 | MPU6050 SCL | I2C Clock |
| GPIO 5 | Ultrasonic TRIG | Trigger Signal |
| GPIO 18 | Ultrasonic ECHO | Echo Input (through level shifting) |
| 3V3 | MPU6050 VCC | 3.3V Supply, if supported by module |
| GND | Common Ground | Ground Reference |

**Note:** These are proposed assignments, not confirmed physical connections.

## 3. MPU6050 Connections

The MPU6050 communicates with ESP32 through I2C.

| MPU6050 Pin | ESP32 Pin |
|---|---|
| VCC | Compatible supply |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |
| AD0 | Default address selection |
| INT | Optional |

### I2C Address

Common MPU6050 I2C addresses:

- 0x68 when AD0 is LOW
- 0x69 when AD0 is HIGH

The actual address should be verified using an I2C scanner.

## 4. Ultrasonic Sensor Connections

The ultrasonic sensor uses trigger and echo signals.

| Ultrasonic Pin | ESP32 Connection |
|---|---|
| VCC | Compatible supply |
| GND | GND |
| TRIG | GPIO 5 |
| ECHO | GPIO 18 through voltage level conversion |

### Important Voltage Warning

Some ultrasonic modules operate at 5V and produce a 5V ECHO signal.

ESP32 GPIO pins are not 5V tolerant.

A suitable voltage divider or logic-level converter must be used before connecting ECHO to the ESP32.

Do not connect a 5V ECHO signal directly to an ESP32 GPIO.

## 5. Power and Ground Connections

All interconnected electronic modules must have a compatible power arrangement and a common ground reference.

The power supply must be checked for:

- Correct output voltage
- Adequate current capacity
- Voltage stability
- Correct polarity
- Safe wiring

Do not assume that every sensor module accepts 3.3V or 5V interchangeably.

## 6. Wiring Verification Checklist

### ESP32
- [ ] Board model identified
- [ ] GPIO assignments checked
- [ ] Supply voltage verified
- [ ] Ground connection verified

### MPU6050
- [ ] VCC compatibility verified
- [ ] GND connected
- [ ] SDA connected
- [ ] SCL connected
- [ ] I2C address detected

### Ultrasonic Sensor
- [ ] Module model identified
- [ ] Supply voltage verified
- [ ] TRIG connected
- [ ] ECHO level conversion installed
- [ ] Measurement tested

## 7. Testing Sequence

The recommended testing sequence is:

1. Verify ESP32 power and USB connection.
2. Test MPU6050 independently.
3. Test ultrasonic sensor independently.
4. Integrate both sensors.
5. Check serial output.
6. Validate readings under different conditions.
7. Document any wiring changes.

## 8. Final Wiring Record

| Component | Pin | Actual ESP32 GPIO | Verified |
|---|---|---|---|
| MPU6050 SDA | SDA | TBD | No |
| MPU6050 SCL | SCL | TBD | No |
| Ultrasonic TRIG | TRIG | TBD | No |
| Ultrasonic ECHO | ECHO | TBD | No |

Update this table after physically verifying the connections.

## 9. Future Expansion

Possible future connections:

- UART communication with the ArduPilot flight controller (receive-only MAVLink telemetry module exists but is disabled by default)
- GPS module
- Additional I2C sensors
- Buzzer
- Telemetry peripherals

The ESP32 UART RX/TX GPIO numbers are intentionally not assigned yet. If the Holybro Kakute H7 V1.5 is selected, UART1 / ArduPilot SERIAL1 (Telem1) is the first FC port to evaluate for MAVLink. Confirm the exact board-revision connector pinout and `SERIAL1_PROTOCOL` / `SERIAL1_BAUD` settings from the ArduPilot documentation before wiring. Finalize ESP32 pins only after identifying the exact ESP32 DevKit variant and the selected FC UART port. For a full-duplex link, FC TX connects to ESP32 RX and ESP32 TX connects to FC RX, with a verified common ground. Confirm both sides' logic levels before connecting. Do not enable `AEROHERO_ENABLE_FC_MAVLINK_TELEMETRY` until the board pinout, baud rate, UART protocol setting and wiring are confirmed.

All future connections must be checked for GPIO conflicts and electrical compatibility.

---

**Project:** AeroHero-UAV  
**Document:** ESP32 Pin Mapping  
**Version:** 1.0
