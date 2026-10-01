#pragma once
#include <Arduino.h>
struct IPAddress { IPAddress(byte, byte, byte, byte) {} };
struct EthernetClient {
    bool open = false;
    uint16_t timeout = 0;
    void setConnectionTimeout(uint16_t value) { timeout = value; }
    void stop() { open = false; }
};
