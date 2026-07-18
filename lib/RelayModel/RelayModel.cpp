#include <RelayModel.h>

bool RelayModel::getRelayState(
    uint8_t relayIndex,
    bool& state)
{
    if (relayIndex >= getRelayCount())
    {
        state = false;

        return false;
    }

    state =
        _relayStates[relayIndex];

    return true;
}

bool RelayModel::getRelayState(
    uint8_t relayIndex)
{
    bool state = false;

    getRelayState(
        relayIndex,
        state);

    return state;
}

RelayModel::RelayModel()
    : _switchCounter(0),
      _startedAtMs(0)
{
    for(uint8_t i=0; i< RelayCount; i++)
    {
        _relayStates[i]=false;
    }
}

void RelayModel::begin()
{
    _startedAtMs = millis();
    _switchCounter =0;

    for(uint8_t i=0; i< RelayCount; i++)
    {
        _relayStates[i] = false;
    }
}

uint8_t RelayModel::getRelayCount() const
{
    return RelayCount;
}

bool RelayModel::setRelayState(uint8_t relayIndex, bool state)
{
    if (relayIndex >= RelayCount)
    {
        return false;
    }

    if (_relayStates[relayIndex] != state)
    {
        _switchCounter++;
    }

    _relayStates[relayIndex] = state;
    return true;
}

void RelayModel::setAll(bool state)
{
    for(uint8_t i=0; i<RelayCount;i++)
    {
        setRelayState(i, state);
    }
}

uint32_t RelayModel::getSwitchCounter() const
{
    return _switchCounter;
}

uint32_t RelayModel::getUpTimeSeconds() const
{
    return (millis()-_startedAtMs) / 1000UL;
}