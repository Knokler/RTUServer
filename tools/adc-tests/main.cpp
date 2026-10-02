#include <AdcWindow.h>
volatile unsigned testsRun = 0, failures = 0, firstFailureLine = 0;
volatile uint16_t fullScale = 1023;
#define CHECK(c) do { ++testsRun; if (!(c)) { ++failures; if (!firstFailureLine) firstFailureLine = __LINE__; } } while (0)
__attribute__((noinline)) void tests_done() { asm volatile("nop"); }
int main() {
    AdcWindow w;
    CHECK(w.count() == 0 && w.average() == 0 && w.minimum() == 0);
    w.add(0); w.add(fullScale); w.add(300);
    CHECK(w.count() == 3);
    CHECK(w.raw() == 300);
    CHECK(w.minimum() == 0 && w.maximum() == 1023);
    CHECK(w.average() == 441);
    w.clear();
    CHECK(w.count() == 0 && w.raw() == 0 && w.maximum() == 0);
    w.add(205);
    CHECK(w.minimum() == 205 && w.maximum() == 205 && w.average() == 205);
    AdcWindow other; other.add(99);
    CHECK(other.raw() == 99 && w.raw() == 205);
    w.clear();
    for (uint32_t i = 0; i < 65535UL; ++i) w.add(1023);
    CHECK(w.count() == 65535 && w.average() == 1023);
    w.add(0);
    CHECK(w.count() == 65535 && w.average() == 1023 && w.raw() == 1023);
    w.clear(); w.add(100);
    CHECK(w.count() == 1 && w.minimum() == 100 && w.maximum() == 100);
    tests_done();
    for (;;) {}
}
