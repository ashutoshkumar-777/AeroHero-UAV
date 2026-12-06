#ifndef AEROHERO_GCS_CONFIG_H
#define AEROHERO_GCS_CONFIG_H

// Change these before using the ESP32 access point outside a controlled lab.
#define GCS_AP_SSID "AeroHero-GCS"
#define GCS_AP_PASSWORD "ChangeThis-1234"

#define GCS_HTTP_PORT 80
#define GCS_WEBSOCKET_PORT 81
#define GCS_TELEMETRY_INTERVAL_MS 250UL
#define GCS_MAX_MESSAGE_LENGTH 256
// UI diagnostic only; this is NOT an FC failsafe timeout.
#define GCS_PILOT_INPUT_FRESHNESS_MS 500UL
#define GCS_PHONE_HEARTBEAT_INTERVAL_MS 1000UL
#define GCS_PHONE_SESSION_TIMEOUT_MS 3500UL

// Keep FC telemetry disabled until exact board, UART pins and logic levels are verified.
#define AEROHERO_ENABLE_FC_MAVLINK_TELEMETRY 0
#define GCS_FC_UART_RX_PIN -1
#define GCS_FC_UART_TX_PIN -1
#define GCS_FC_UART_BAUD 115200UL
#define GCS_FC_SYSTEM_ID 1
#define GCS_FC_ATTITUDE_STALE_MS 1500UL
#define GCS_FC_POSITION_STALE_MS 3000UL
#define GCS_FC_BATTERY_STALE_MS 5000UL

#endif
