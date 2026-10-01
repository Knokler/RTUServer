#pragma once

#include <stdint.h>

#define POWER_BOARD_NANO_RELAY8 1
#define POWER_BOARD_UNO_RELAY4 2

#ifndef POWER_BOARD_PROFILE
#define POWER_BOARD_PROFILE POWER_BOARD_NANO_RELAY8
#endif

namespace BoardProfile
{
    constexpr uint8_t EthernetCsPin = 10;
    constexpr uint8_t InvalidPin = 255;
    // Keep the existing eight-channel wire protocol. Unwired channels retain
    // software coil state only, until physical hardware is added.
    constexpr uint8_t ChannelCount = 8;

#if POWER_BOARD_PROFILE == POWER_BOARD_NANO_RELAY8
    constexpr bool RelayActiveLow = true;
    constexpr uint8_t RelayCount = 8;
    constexpr uint8_t relayPin(uint8_t channel)
    {
        return channel >= 1 && channel <= RelayCount ? channel + 1 : InvalidPin;
    }
#elif POWER_BOARD_PROFILE == POWER_BOARD_UNO_RELAY4
    constexpr bool RelayActiveLow = false;
    // R1..R4 = D7,D6,D5,D4. Ethernet Shield SD slot MUST remain empty:
    // D4 is also its SD chip-select and cannot be held HIGH independently.
    constexpr uint8_t RelayCount = 4;
    constexpr uint8_t relayPin(uint8_t channel)
    {
        return channel >= 1 && channel <= RelayCount ? 8 - channel : InvalidPin;
    }
#else
#error Unsupported POWER_BOARD_PROFILE
#endif
}
