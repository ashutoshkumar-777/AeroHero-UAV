# AeroHero-UAV ESP32 Firmware and Mobile GCS

## 1. Overview

The ESP32 is the companion computer for external sensors and the smartphone-based Web Ground Control Station (Web GCS). The phone opens the GCS in a browser; the ESP32 serves the interface over its local Wi-Fi access point and exchanges live status using WebSocket.

**The ESP32 is not the flight controller.** A dedicated FC remains responsible for onboard-IMU-based stabilization, arming checks, configured failsafe behavior, motor mixing, and motor outputs.

The mobile interface and ESP32 communication backend are now present as an initial telemetry and command-validation implementation. **Flight-control forwarding remains deliberately locked** until the exact FC board, UART wiring, MAVLink identity, control-source policy, and failsafe behavior are verified.

## 2. Current Software Layout

```text
firmware/esp32/
├── main.cpp
├── gcs/
│   ├── gcs_config.h
│   ├── gcs_server.h
│   ├── gcs_server.cpp
│   ├── fc_interface.h
│   └── fc_interface.cpp
├── web/
│   └── index.html
└── common/
    ├── configuration/
    ├── diagnostics/
    ├── logging/
    └── sensors/
```

The detailed communication requirements are in [COMMUNICATION_ARCHITECTURE.md](COMMUNICATION_ARCHITECTURE.md).

## 3. Implemented in This Stage

- ESP32 Wi-Fi access point for local phone connection.
- HTTP hosting of the mobile GCS page from LittleFS.
- WebSocket server for live status and incoming test messages.
- Mobile-responsive dashboard with joystick and throttle UI.
- Sensor telemetry fields for MPU6050 and ultrasonic measurements.
- JSON parsing, message-size checks, numeric range checks, and sequence checks.
- Explicit FC adapter stub that rejects all flight commands.
- Receive-only ArduPilot MAVLink decoder for heartbeat, attitude, battery and position telemetry; compile-time disabled by default until board/UART wiring is verified.
- One active browser pilot session, 1 Hz session keepalive, 3.5 second session expiry, and 20 Hz pilot-input test stream.

The joystick and throttle currently test the user interface and message path only. Arm/disarm buttons are disabled. No motor command is generated or forwarded.

## 4. Connecting a Phone for Interface Testing

1. Build and upload the ESP32 firmware.
2. Upload the LittleFS filesystem image containing `web/index.html`.
3. Power the ESP32 from a suitable regulated USB/power source for bench testing.
4. On the phone, connect to Wi-Fi network `AeroHero-GCS`.
5. Use the password configured in `gcs/gcs_config.h`. Change the example password before using the access point in any shared environment.
6. Open `http://192.168.4.1` in the phone browser.
7. Confirm that the page shows ESP32 connected and flight control locked.

If the page reports that the filesystem is unavailable, upload the LittleFS image. The firmware and filesystem are separate upload operations.

## 5. PlatformIO Dependencies

PlatformIO installs the following libraries from `platformio.ini`:

- Adafruit MPU6050
- Adafruit Unified Sensor
- Adafruit BusIO
- ArduinoJson
- WebSockets by Links2004
- MAVLink v2 C library (ArduPilotMega dialect)

The board target `esp32dev` is provisional and must be confirmed against the actual ESP32 board.

## 6. Build and Upload

From the repository root:

- Compile firmware: `pio run -e esp32dev`
- Upload firmware: `pio run -e esp32dev -t upload`
- Upload web filesystem: `pio run -e esp32dev -t uploadfs`
- Open serial monitor: `pio device monitor -b 115200`

The root `platformio.ini` sets the web folder as the LittleFS data directory.

## 7. Control-Safety Boundary

The current FC adapter returns `NOT_CONFIGURED_CONTROL_LOCKED`. The optional receive-only MAVLink telemetry decoder is separate and remains disabled by default. This is intentional.

Do not remove the lock or claim that the mobile remote flies the aircraft until all of the following are established:

- Exact flight-controller model and firmware version.
- Supported external pilot-input protocol and physical interface.
- Correct UART/logic-level wiring and serial configuration, if applicable.
- Supported command mapping and update-rate limits.
- Correct arming and control-source policy.
- Independent FC failsafe for loss of phone input and ESP32/FC communication.
- Simulation and propeller-off integration tests.

The phone-to-ESP32 heartbeat must never be allowed to conceal loss of the actual phone pilot link from the FC. The ESP32 must not directly drive ESCs or motors.

## 8. Verification Status

GitHub Actions run [47646031085](https://github.com/ashutoshkumar-777/AeroHero-UAV/actions/runs/47646031085) passed PlatformIO firmware compilation, LittleFS build, JavaScript syntax validation and host-side tests with the receive-only MAVLink decoder and telemetry freshness checks. The UI reset and Copter-mode display changes passed CI at commit `39eff50`; the BATTERY_STATUS decoder also passed in [CI run 47646571182](https://github.com/ashutoshkumar-777/AeroHero-UAV/actions/runs/47646571182). ArduPilot SITL execution and physical hardware tests remain pending. Filesystem upload, phone connection, sensor test, ArduPilot SITL execution, and hardware test remain pending until recorded results are available.
