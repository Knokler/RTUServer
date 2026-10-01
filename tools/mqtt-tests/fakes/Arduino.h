#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
typedef uint8_t byte;
extern unsigned long testMillis;
inline unsigned long millis() { return testMillis; }
#define F(text) text
struct TestSerial {
    template<class T> void print(T) {}
    template<class T> void println(T) {}
};
extern TestSerial Serial;
