#include "RelayChannel.h"

RelayChannel::RelayChannel(bool normallyClosed) : _normallyClosed(normallyClosed)
{

}

bool RelayChannel::isLoadOn(bool coilOn) const
{
    if(_normallyClosed)
    {
        return !coilOn;
    }
    return coilOn;
}

bool RelayChannel::getCoilForLoad(bool loadOn) const
{
    if(_normallyClosed)
    {
        return !loadOn;
    }
    return loadOn;
}