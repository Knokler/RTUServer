#pragma once

#include <Arduino.h>

class RelayModel
{
    private:
        static const uint8_t RelayCount = 4;

        bool _relayStates[RelayCount];
        uint32_t _switchCounter;
        uint32_t _startedAtMs;

    public:
        RelayModel();
        void begin();
        uint8_t getRelayCount() const;
        bool getRelayState(uint8_t relayIndex,bool& state);
        bool getRelayState(uint8_t relayIndex);
        bool toggelRelay(uint8_t relayIndex);
        bool setRelayState(uint8_t  relayIndex, bool state);

        void setAll(bool state);

        uint32_t getSwitchCounter() const;
        uint32_t getUpTimeSeconds() const;
};