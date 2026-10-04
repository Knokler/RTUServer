#pragma once

#include <stdint.h>

#define POWER_BOARD_NANO_RELAY8 1
#define POWER_BOARD_UNO_RELAY4 2
#define POWER_BOARD_BLUEPILL_RELAY4 3

#if defined(ARDUINO_ARCH_STM32)
#include <Arduino.h>
#endif

#ifndef POWER_BOARD_PROFILE
#define POWER_BOARD_PROFILE POWER_BOARD_NANO_RELAY8
#endif

namespace BoardProfile
{
#if POWER_BOARD_PROFILE == POWER_BOARD_BLUEPILL_RELAY4
    constexpr uint8_t EthernetCsPin = PA4;
#else
    constexpr uint8_t EthernetCsPin = 10;
#endif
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
#elif POWER_BOARD_PROFILE == POWER_BOARD_BLUEPILL_RELAY4
    constexpr bool RelayActiveLow = false;
    constexpr uint8_t RelayCount = 4;
    constexpr uint8_t relayPin(uint8_t channel)
    {
        return channel == 1 ? PB12 : channel == 2 ? PB13 :
               channel == 3 ? PB14 : channel == 4 ? PB15 : InvalidPin;
    }
#else
#error Unsupported POWER_BOARD_PROFILE
#endif

#if defined(ARDUINO_ARCH_STM32)
    // Keep ADC inputs away from SPI1 (PA4..PA7), USART1 and relay outputs.
    constexpr uint8_t AdcCount = 6;
    constexpr uint8_t adcPin(uint8_t channel)
    {
        return channel == 0 ? PA0 : channel == 1 ? PA1 : channel == 2 ? PA2 :
               channel == 3 ? PA3 : channel == 4 ? PB0 : channel == 5 ? PB1 : InvalidPin;
    }
#endif
}
