#pragma once

// Verbose diagnostics are opt-in. Short status messages are enabled separately.
#ifndef POWER_SERIAL_DIAGNOSTICS
#define POWER_SERIAL_DIAGNOSTICS 0
#endif

#ifndef POWER_STATUS_LOG_ENABLED
#define POWER_STATUS_LOG_ENABLED 1
#endif
#if POWER_STATUS_LOG_ENABLED != 0 && POWER_STATUS_LOG_ENABLED != 1
#error POWER_STATUS_LOG_ENABLED must be 0 or 1
#endif

namespace StatusDiagnostics {
    void begin();
    bool writeLine(const char* text);
    bool writeLine_P(const char* flashText);
}

#if POWER_SERIAL_DIAGNOSTICS != 0 && POWER_SERIAL_DIAGNOSTICS != 1
#error POWER_SERIAL_DIAGNOSTICS must be 0 or 1
#endif

#if POWER_SERIAL_DIAGNOSTICS
#include <Arduino.h>
// Detailed logs also never wait for UART space. Overflow drops bytes.
class DiagnosticOutput : public Print {
public:
    void begin(unsigned long baud) { Serial.begin(baud); }
    size_t write(uint8_t value) override {
        if (Serial.availableForWrite() <= 0) return 0;
        return Serial.write(value);
    }
    using Print::write;
};
extern DiagnosticOutput DiagnosticSerial;
#define POWER_LOG(statement) do { statement; } while (0)
#else
// Remove the expression itself, including Serial.begin and argument evaluation.
#define POWER_LOG(statement) do { } while (0)
#endif
