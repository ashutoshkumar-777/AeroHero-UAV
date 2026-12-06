#ifndef AEROHERO_GCS_SERVER_H
#define AEROHERO_GCS_SERVER_H

#include <Arduino.h>
#include <WebServer.h>
#include <WebSocketsServer.h>
#include "../common/configuration/sensor_data.h"
#include "../common/diagnostics/sensor_diagnostics.h"
#include "fc_interface.h"
#include "gcs_config.h"

class GcsServer {
public:
    bool begin();
    void loop();
    void updateTelemetry(const SensorData &data, const SensorHealth &health);

private:
    WebServer httpServer{GCS_HTTP_PORT};
    WebSocketsServer websocketServer{GCS_WEBSOCKET_PORT};
    FlightControllerInterface flightController;

    SensorData latestSensorData;
    SensorHealth latestSensorHealth;

    bool filesystemReady = false;
    bool accessPointReady = false;
    uint32_t lastTelemetryBroadcast = 0;
    uint32_t lastPilotSequence = 0;
    uint32_t lastValidPilotInputMs = 0;
    uint32_t lastPhoneHeartbeatMs = 0;
    bool havePilotSequence = false;
    bool phonePilotInputFresh = false;
    bool pilotSessionActive = false;
    uint8_t pilotClientId = 0;

    static GcsServer *activeInstance;
    static void onWebSocketEvent(uint8_t clientId, WStype_t type, uint8_t *payload, size_t length);
    void handleWebSocketEvent(uint8_t clientId, WStype_t type, uint8_t *payload, size_t length);
    void handleMessage(uint8_t clientId, const uint8_t *payload, size_t length);
    void sendJson(uint8_t clientId, String message);
    void broadcastTelemetry();
    String buildTelemetryJson() const;
    void handleRoot();
    void handleNotFound();
};

#endif
