#include "AdcWindow.h"
void AdcWindow::add(uint16_t value) {
    if (_count == UINT16_MAX) return;
    _raw = value;
    if (value < _min) _min = value;
    if (value > _max) _max = value;
    _sum += value;
    ++_count;
}
void AdcWindow::clear() {
    _sum = 0; _count = 0; _raw = 0; _min = 1023; _max = 0;
}
