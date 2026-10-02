#pragma once
#include <stdint.h>

// Bounded integer accumulation; no sample buffer or dynamic allocation.
class AdcWindow {
public:
    void add(uint16_t value);
    void clear();
    uint16_t count() const { return _count; }
    uint16_t raw() const { return _raw; }
    uint16_t minimum() const { return _count ? _min : 0; }
    uint16_t maximum() const { return _max; }
    uint16_t average() const { return _count ? _sum / _count : 0; }
private:
    uint32_t _sum = 0;
    uint16_t _count = 0, _raw = 0, _min = 1023, _max = 0;
};
