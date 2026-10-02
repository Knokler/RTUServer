#include <Arduino.h>
#include <SerialDiagnostics.h>
#include <string.h>
FakeSerial Serial = {};
volatile unsigned testsRun = 0, failures = 0, firstFailureLine = 0;
#define CHECK(test) do { ++testsRun; if (!(test)) { ++failures; if (!firstFailureLine) firstFailureLine = __LINE__; } } while (0)
__attribute__((noinline)) void tests_done() { asm volatile("nop"); }
int main() {
    StatusDiagnostics::begin();
    CHECK(Serial.begins == 1);
    // A full buffer with no receiver must not call write or wait for it to drain.
    CHECK(!StatusDiagnostics::writeLine("MQTT CONNECTED"));
    CHECK(Serial.writes == 0);
    Serial.available = 15; // Message + CRLF requires 16 bytes.
    CHECK(!StatusDiagnostics::writeLine("MQTT CONNECTED"));
    CHECK(Serial.writes == 0);
    Serial.available = 16;
    CHECK(StatusDiagnostics::writeLine("MQTT CONNECTED"));
    CHECK(Serial.writes == 16 && Serial.available == 0);
    CHECK(memcmp(Serial.text, "MQTT CONNECTED\r\n", 16) == 0);
    CHECK(!StatusDiagnostics::writeLine("MQTT DISCONNECTED"));
    CHECK(!StatusDiagnostics::writeLine(nullptr));
    CHECK(Serial.overflows == 0);
    CHECK(!StatusDiagnostics::writeLine_P(PSTR("MQTT CONNECTED")));
    Serial.writes = 0;
    Serial.available = 16;
    CHECK(StatusDiagnostics::writeLine_P(PSTR("MQTT CONNECTED")));
    CHECK(memcmp(Serial.text, "MQTT CONNECTED\r\n", 16) == 0);
    CHECK(Serial.overflows == 0);
    CHECK(DiagnosticSerial.write('X') == 0);
    CHECK(Serial.writes == 16);
    Serial.available = 1;
    CHECK(DiagnosticSerial.write('X') == 1);
    CHECK(Serial.overflows == 0);
    tests_done();
    return failures;
}
