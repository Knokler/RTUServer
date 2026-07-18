#include <RelayBoard.h>

RelayBoard::RelayBoard(
    uint8_t relay1Pin,
    uint8_t relay2Pin,
    uint8_t relay3Pin,
    uint8_t relay4Pin,
    bool activeLow
)
    : _activeLow(activeLow)
{
    _pins[0] = relay1Pin;
    _pins[1] = relay2Pin;
    _pins[2] = relay3Pin;
    _pins[3] = relay4Pin;
}

void RelayBoard::begin()
{
    for(uint8_t i=0; i<RelayCount; i++)
    {
        pinMode(_pins[i], OUTPUT);
    }

    setAll(false);
}

bool RelayBoard::setRelay(uint8_t relayIndex, bool state)
{
    if(relayIndex>=RelayCount)
    {
        return false;
    }
    else
    {
        return true;
    }
}
void RelayBoard::setAll(bool state)
{
    for(uint8_t i=0; i < RelayCount; i++)
    {
        writeRelayPin(i, state);

    }
}

void RelayBoard::writeRelayPin(uint8_t relayIndex, bool state)
{
    uint8_t level;

    if(_activeLow)
    {
        level = state ? LOW : HIGH; 
    }
    else
    {
        level = state ? HIGH : LOW;
    }

    digitalWrite(_pins[relayIndex],level);
}