#include "SerialDiagnostics.h"
#if POWER_STATUS_LOG_ENABLED
#include <Arduino.h>
#include <string.h>
#endif

#if POWER_SERIAL_DIAGNOSTICS
DiagnosticOutput DiagnosticSerial;
#endif

void StatusDiagnostics::begin() {
#if POWER_STATUS_LOG_ENABLED
    Serial.begin(9600);
#endif
}

bool StatusDiagnostics::writeLine(const char* text) {
#if POWER_STATUS_LOG_ENABLED
    if (!text) return false;
    const size_t length = strlen(text);
    // Only enqueue a complete line when the UART buffer already has room.
    // No waiting, flush, host handshake or extra RAM queue. ISR only frees space.
    const int available = Serial.availableForWrite();
    if (available < 2 || length > static_cast<size_t>(available - 2)) return false;
    Serial.write(reinterpret_cast<const uint8_t*>(text), length);
    Serial.write('\r');
    Serial.write('\n');
    return true;
#else
    (void)text;
    return false;
#endif
}

bool StatusDiagnostics::writeLine_P(const char* text) {
#if POWER_STATUS_LOG_ENABLED
    if (!text) return false;
    const size_t length = strlen_P(text);
    const int available = Serial.availableForWrite();
    if (available < 2 || length > static_cast<size_t>(available - 2)) return false;
    for (size_t i = 0; i < length; ++i) Serial.write(pgm_read_byte(text + i));
    Serial.write('\r');
    Serial.write('\n');
    return true;
#else
    (void)text;
    return false;
#endif
}
