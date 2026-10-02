#pragma once
#include <stdint.h>
#include <stddef.h>
#include <avr/pgmspace.h>
class Print {
public:
    virtual size_t write(uint8_t value) = 0;
};
struct FakeSerial {
    int available;
    unsigned writes;
    unsigned begins;
    char text[64];
    void begin(unsigned long) { ++begins; }
    int availableForWrite() const { return available; }
    size_t write(uint8_t c) {
        if (available <= 0) { ++overflows; return 0; }
        text[writes++] = c; --available; return 1;
    }
    size_t write(const uint8_t* data, size_t length) {
        for (size_t i = 0; i < length; ++i) write(data[i]);
        return length;
    }
    unsigned overflows;
};
extern FakeSerial Serial;
