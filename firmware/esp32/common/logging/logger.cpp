
#include "logger.h"

void Logger::begin(unsigned long baudRate) {
    Serial.begin(baudRate);
    Serial.println();
    Serial.println("================================");
    Serial.println("       AeroHero-UAV Logger");
    Serial.println("================================");
}

void Logger::log(LogLevel level, const char *message) {
    switch (level) {
        case LOG_INFO:
            Serial.print("[INFO] ");
            break;

        case LOG_WARNING:
            Serial.print("[WARNING] ");
            break;

        case LOG_ERROR:
            Serial.print("[ERROR] ");
            break;

        case LOG_DEBUG:
            Serial.print("[DEBUG] ");
            break;

        default:
            Serial.print("[UNKNOWN] ");
            break;
    }

    Serial.println(message);
}

void Logger::info(const char *message) {
    log(LOG_INFO, message);
}

void Logger::warning(const char *message) {
    log(LOG_WARNING, message);
}

void Logger::error(const char *message) {
    log(LOG_ERROR, message);
}

void Logger::debug(const char *message) {
    log(LOG_DEBUG, message);
}
