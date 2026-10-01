#include "GpioRelayHardware.h"
#include <BoardProfile.h>

void GpioRelayHardware::begin()
{
    _coilMask = 0;

    for (uint8_t channel = 1; channel <= BoardProfile::RelayCount; channel++)
    {
        const uint8_t pin = BoardProfile::relayPin(channel);
        // Active LOW: сначала задаём OFF, затем включаем выход.
        digitalWrite(pin, BoardProfile::RelayActiveLow ? HIGH : LOW);
        pinMode(pin, OUTPUT);
    }
}

void GpioRelayHardware::setCoil(
    uint8_t channelNumber,
    bool coilOn)
{
    if (channelNumber < 1 || channelNumber > BoardProfile::ChannelCount)
    {
        return;
    }

    const uint8_t bitMask =
        static_cast<uint8_t>(1U << (channelNumber - 1));

    if (channelNumber <= BoardProfile::RelayCount)
    {
        const uint8_t pin = BoardProfile::relayPin(channelNumber);
        digitalWrite(pin, (coilOn == BoardProfile::RelayActiveLow) ? LOW : HIGH);
    }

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
    if (channelNumber < 1 || channelNumber > BoardProfile::ChannelCount)
    {
        return false;
    }

    const uint8_t bitMask =
        static_cast<uint8_t>(1U << (channelNumber - 1));

    return (_coilMask & bitMask) != 0;
}
