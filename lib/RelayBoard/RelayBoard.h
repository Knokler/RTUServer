#pragma once

#include <Arduino.h>

class RelayBoard
{
    private: 
        static const uint8_t RelayCount = 4;
        uint8_t _pins [RelayCount];
        bool _activeLow;
        void writeRelayPin(uint8_t relayIndex, bool state);

    public:
        RelayBoard(
            uint8_t relay1Pin,
            uint8_t relay2Pin,
            uint8_t relay3Pin,
            uint8_t relay4Pin,
            bool activeLow
        );
        
        void begin();

        bool setRelay(uint8_t relayIndex, bool state);
        void setAll(bool state);
};