#include "GpioRelayHardware.h"

void GpioRelayHardware::begin()
{
    _coilMask = 0;

    for (uint8_t pin = 2; pin <= 9; pin++)
    {
        // Active LOW: сначала задаём OFF, затем включаем выход.
        digitalWrite(pin, HIGH);
        pinMode(pin, OUTPUT);
    }
}

void GpioRelayHardware::setCoil(
    uint8_t channelNumber,
    bool coilOn)
{
    if (channelNumber < 1 || channelNumber > 8)
    {
        return;
    }

    const uint8_t pin = channelNumber + 1;
    const uint8_t bitMask =
        static_cast<uint8_t>(1U << (channelNumber - 1));

    digitalWrite(pin, coilOn ? LOW : HIGH);

    if (coilOn)
    {
        _coilMask |= bitMask;
    }
    else
    {
        _coilMask &= static_cast<uint8_t>(~bitMask);
    }
}

bool GpioRelayHardware::getCoil(uint8_t channelNumber) const
{
    if (channelNumber < 1 || channelNumber > 8)
    {
        return false;
    }

    const uint8_t bitMask =
        static_cast<uint8_t>(1U << (channelNumber - 1));

    return (_coilMask & bitMask) != 0;
}