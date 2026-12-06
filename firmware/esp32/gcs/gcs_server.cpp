#include "gcs_server.h"

#include <ArduinoJson.h>
#include <LittleFS.h>
#include <WiFi.h>
#include <math.h>
#include <string.h>
#include "gcs_config.h"

GcsServer *GcsServer::activeInstance = nullptr;

bool GcsServer::begin() {
    activeInstance = this;

    WiFi.mode(WIFI_AP);
    accessPointReady = WiFi.softAP(GCS_AP_SSID, GCS_AP_PASSWORD);

    filesystemReady = LittleFS.begin(false);

    httpServer.on("/", HTTP_GET, [this]() { handleRoot(); });
    httpServer.onNotFound([this]() { handleNotFound(); });
    httpServer.begin();

    websocketServer.begin();
    websocketServer.onEvent(GcsServer::onWebSocketEvent);

    // Flight control remains disabled until an exact FC and protocol are verified.
    flightController.begin();

    return accessPointReady;
}

void GcsServer::loop() {
    httpServer.handleClient();
    websocketServer.loop();
    flightController.pollTelemetry();

    const uint32_t now = millis();
    if (pilotSessionActive && lastPhoneHeartbeatMs != 0 &&
        (uint32_t)(now - lastPhoneHeartbeatMs) > GCS_PHONE_SESSION_TIMEOUT_MS) {
        sendJson(pilotClientId, "{\"type\":\"error\",\"reason\":\"PILOT_SESSION_EXPIRED\"}");
        pilotSessionActive = false;
        phonePilotInputFresh = false;
        lastValidPilotInputMs = 0;
        lastPhoneHeartbeatMs = 0;
        havePilotSequence = false;
    }

    phonePilotInputFresh =
        lastValidPilotInputMs != 0 &&
        (uint32_t)(now - lastValidPilotInputMs) <= GCS_PILOT_INPUT_FRESHNESS_MS;
}

void GcsServer::updateTelemetry(const SensorData &data, const SensorHealth &health) {
    latestSensorData = data;
    latestSensorHealth = health;

    const uint32_t now = millis();
    if ((uint32_t)(now - lastTelemetryBroadcast) >= GCS_TELEMETRY_INTERVAL_MS) {
        lastTelemetryBroadcast = now;
        broadcastTelemetry();
    }
}

void GcsServer::onWebSocketEvent(
    uint8_t clientId,
    WStype_t type,
    uint8_t *payload,
    size_t length
) {
    if (activeInstance != nullptr) {
        activeInstance->handleWebSocketEvent(clientId, type, payload, length);
    }
}

void GcsServer::handleWebSocketEvent(
    uint8_t clientId,
    WStype_t type,
    uint8_t *payload,
    size_t length
) {
    switch (type) {
        case WStype_CONNECTED:
            // Permit one pilot UI session at a time; reject competing browser tabs.
            if (pilotSessionActive) {
                sendJson(clientId, "{\"type\":\"error\",\"reason\":\"PILOT_SESSION_BUSY\"}");
                break;
            }
            pilotSessionActive = true;
            pilotClientId = clientId;
            havePilotSequence = false;
            lastPilotSequence = 0;
            lastValidPilotInputMs = 0;
            lastPhoneHeartbeatMs = millis();
            phonePilotInputFresh = false;
            sendJson(clientId, "{\"type\":\"hello\",\"pilot_session\":true,\"control_enabled\":false,\"reason\":\"FC_NOT_CONFIGURED_CONTROL_LOCKED\"}");
            break;

        case WStype_TEXT:
            handleMessage(clientId, payload, length);
            break;

        case WStype_DISCONNECTED:
            if (pilotSessionActive && pilotClientId == clientId) {
                pilotSessionActive = false;
                phonePilotInputFresh = false;
                lastValidPilotInputMs = 0;
                lastPhoneHeartbeatMs = 0;
                havePilotSequence = false;
            }
            // Never send a substitute heartbeat to the FC after phone loss.
            break;

        default:
            break;
    }
}

void GcsServer::handleMessage(uint8_t clientId, const uint8_t *payload, size_t length) {
    if (!pilotSessionActive || pilotClientId != clientId) {
        sendJson(clientId, "{\"type\":\"error\",\"reason\":\"NO_PILOT_SESSION\"}");
        return;
    }

    if (payload == nullptr || length == 0 || length > GCS_MAX_MESSAGE_LENGTH) {
        sendJson(clientId, "{\"type\":\"error\",\"reason\":\"INVALID_MESSAGE_LENGTH\"}");
        return;
    }

    JsonDocument document;
    const DeserializationError error = deserializeJson(document, payload, length);
    if (error) {
        sendJson(clientId, "{\"type\":\"error\",\"reason\":\"INVALID_JSON\"}");
        return;
    }

    const char *messageType = document["type"] | "";
    if (strcmp(messageType, "ping") == 0) {
        lastPhoneHeartbeatMs = millis();
        sendJson(clientId, "{\"type\":\"pong\"}");
        return;
    }

    if (strcmp(messageType, "pilot_input") == 0) {
        if (!document["seq"].is<uint32_t>() ||
            !document["roll"].is<float>() ||
            !document["pitch"].is<float>() ||
            !document["yaw"].is<float>() ||
            !document["throttle"].is<float>()) {
            sendJson(clientId, "{\"type\":\"command_rejected\",\"reason\":\"MISSING_OR_INVALID_FIELDS\"}");
            return;
        }

        PilotInput input;
        input.sequence = document["seq"].as<uint32_t>();
        input.roll = document["roll"].as<float>();
        input.pitch = document["pitch"].as<float>();
        input.yaw = document["yaw"].as<float>();
        input.throttle = document["throttle"].as<float>();

        const bool valuesInRange =
            isfinite(input.roll) && isfinite(input.pitch) &&
            isfinite(input.yaw) && isfinite(input.throttle) &&
            input.roll >= -1.0f && input.roll <= 1.0f &&
            input.pitch >= -1.0f && input.pitch <= 1.0f &&
            input.yaw >= -1.0f && input.yaw <= 1.0f &&
            input.throttle >= 0.0f && input.throttle <= 1.0f;

        if (!valuesInRange) {
            sendJson(clientId, "{\"type\":\"command_rejected\",\"reason\":\"VALUE_OUT_OF_RANGE\"}");
            return;
        }

        if (havePilotSequence && (int32_t)(input.sequence - lastPilotSequence) <= 0) {
            sendJson(clientId, "{\"type\":\"command_rejected\",\"reason\":\"DUPLICATE_OR_OLD_SEQUENCE\"}");
            return;
        }

        havePilotSequence = true;
        lastPilotSequence = input.sequence;
        lastValidPilotInputMs = millis();
        phonePilotInputFresh = true;

        // Deliberately do not forward commands: ArduPilot hardware and MAVLink setup
        // are not yet verified; the FC adapter remains safety locked.
        if (!flightController.isConfigured() || !flightController.forwardPilotInput(input)) {
            sendJson(clientId, "{\"type\":\"command_rejected\",\"reason\":\"FC_NOT_CONFIGURED_CONTROL_LOCKED\"}");
            return;
        }

        sendJson(clientId, "{\"type\":\"command_status\",\"status\":\"forwarded\"}");
        return;
    }

    if (strcmp(messageType, "arm") == 0 || strcmp(messageType, "disarm") == 0) {
        // Neither command is sent until a documented FC-specific adapter exists.
        sendJson(clientId, "{\"type\":\"command_rejected\",\"reason\":\"FC_NOT_CONFIGURED_CONTROL_LOCKED\"}");
        return;
    }

    sendJson(clientId, "{\"type\":\"error\",\"reason\":\"UNKNOWN_MESSAGE_TYPE\"}");
}

void GcsServer::sendJson(uint8_t clientId, String message) {
    websocketServer.sendTXT(clientId, message);
}

void GcsServer::broadcastTelemetry() {
    String payload = buildTelemetryJson();
    websocketServer.broadcastTXT(payload);
}

String GcsServer::buildTelemetryJson() const {
    JsonDocument document;
    const uint32_t telemetryNow = millis();
    document["type"] = "telemetry";
    document["uptime_ms"] = telemetryNow;
    document["wifi_clients"] = WiFi.softAPgetStationNum();
    document["phone_session_active"] = pilotSessionActive;
    document["phone_input_received_recently"] = phonePilotInputFresh;
    document["fc_interface_configured"] = flightController.isConfigured();
    document["mavlink_connected"] = flightController.telemetryConnected();
    document["control_enabled"] = false;
    document["control_status"] = flightController.status();
    document["sensor_timestamp_ms"] = latestSensorData.timestampMs;

    const ArduPilotTelemetry &fcData = flightController.telemetry();
    JsonObject fcHeartbeat = document["fc_heartbeat"].to<JsonObject>();
    fcHeartbeat["valid"] = flightController.telemetryConnected();
    fcHeartbeat["vehicle_type"] = fcData.vehicleType;
    fcHeartbeat["autopilot_type"] = fcData.autopilotType;
    fcHeartbeat["system_status"] = fcData.systemStatus;
    fcHeartbeat["custom_mode"] = fcData.customMode;
    if (fcData.heartbeatValid) {
        fcHeartbeat["age_ms"] = static_cast<uint32_t>(telemetryNow - fcData.heartbeatReceivedMs);
    } else {
        fcHeartbeat["age_ms"] = nullptr;
    }

    JsonObject fcAttitude = document["fc_attitude"].to<JsonObject>();
    const uint32_t attitudeAgeMs = static_cast<uint32_t>(telemetryNow - fcData.attitudeReceivedMs);
    fcAttitude["valid"] = fcData.attitudeValid && attitudeAgeMs <= GCS_FC_ATTITUDE_STALE_MS;
    fcAttitude["age_ms"] = fcData.attitudeValid ? attitudeAgeMs : 0;
    fcAttitude["roll_rad"] = fcData.rollRad;
    fcAttitude["pitch_rad"] = fcData.pitchRad;
    fcAttitude["yaw_rad"] = fcData.yawRad;

    JsonObject fcBattery = document["fc_battery"].to<JsonObject>();
    const uint32_t batteryAgeMs = static_cast<uint32_t>(telemetryNow - fcData.batteryReceivedMs);
    fcBattery["valid"] = fcData.batteryValid && batteryAgeMs <= GCS_FC_BATTERY_STALE_MS;
    fcBattery["age_ms"] = fcData.batteryValid ? batteryAgeMs : 0;
    fcBattery["voltage_v"] = fcData.batteryVoltageV;
    fcBattery["current_a"] = fcData.batteryCurrentA;
    fcBattery["remaining_percent"] = fcData.batteryRemainingPercent;

    JsonObject fcPosition = document["fc_position"].to<JsonObject>();
    const uint32_t positionAgeMs = static_cast<uint32_t>(telemetryNow - fcData.positionReceivedMs);
    fcPosition["valid"] = fcData.positionValid && positionAgeMs <= GCS_FC_POSITION_STALE_MS;
    fcPosition["age_ms"] = fcData.positionValid ? positionAgeMs : 0;
    fcPosition["latitude_deg"] = fcData.latitudeDeg;
    fcPosition["longitude_deg"] = fcData.longitudeDeg;
    fcPosition["relative_altitude_m"] = fcData.relativeAltitudeM;
    fcPosition["velocity_north_mps"] = fcData.velocityNorthMps;
    fcPosition["velocity_east_mps"] = fcData.velocityEastMps;
    fcPosition["velocity_down_mps"] = fcData.velocityDownMps;
    fcPosition["heading_deg"] = fcData.headingDeg;

    JsonObject imu = document["mpu6050"].to<JsonObject>();
    imu["valid"] = latestSensorData.mpu6050.valid;
    imu["ax"] = latestSensorData.mpu6050.accelerationX;
    imu["ay"] = latestSensorData.mpu6050.accelerationY;
    imu["az"] = latestSensorData.mpu6050.accelerationZ;
    imu["gx"] = latestSensorData.mpu6050.gyroscopeX;
    imu["gy"] = latestSensorData.mpu6050.gyroscopeY;
    imu["gz"] = latestSensorData.mpu6050.gyroscopeZ;
    imu["temperature_c"] = latestSensorData.mpu6050.temperature;

    JsonObject ultrasonic = document["ultrasonic"].to<JsonObject>();
    ultrasonic["valid"] = latestSensorData.ultrasonic.valid;
    ultrasonic["distance_cm"] = latestSensorData.ultrasonic.distanceCm;

    JsonObject sensorHealth = document["sensor_health"].to<JsonObject>();
    sensorHealth["mpu6050"] = latestSensorHealth.mpu6050Healthy;
    sensorHealth["ultrasonic"] = latestSensorHealth.ultrasonicHealthy;
    sensorHealth["system"] = latestSensorHealth.systemHealthy;

    document["message"] = "ArduPilot telemetry is receive-only and disabled by default; flight control remains locked";

    String output;
    serializeJson(document, output);
    return output;
}

void GcsServer::handleRoot() {
    if (!filesystemReady) {
        httpServer.send(503, "text/plain", "Web interface filesystem is not available. Upload the LittleFS web assets.");
        return;
    }

    File file = LittleFS.open("/index.html", "r");
    if (!file) {
        httpServer.send(404, "text/plain", "GCS interface file not found. Upload the LittleFS web assets.");
        return;
    }

    httpServer.streamFile(file, "text/html");
    file.close();
}

void GcsServer::handleNotFound() {
    httpServer.send(404, "text/plain", "Not found");
}
