#include "StateBuilder.h"

StateBuilder::StateBuilder()
{
    _buffer[0]='\0';
}
const char* StateBuilder::build(const DeviceStateSnapshot& snapshot)
{
    int position = snprintf(
        _buffer,
        sizeof(_buffer),
        "STATE"
    );
    for(uint8_t channelNumber=1;
        channelNumber <= snapshot.channelCount && channelNumber <=8;
        channelNumber++ )
    {
        const char* stateText = snapshot.loadOnByChannel[channelNumber] ? "ON":"OFF";
        position +=snprintf(
            _buffer + position,
            sizeof(_buffer) - position,
            " R%u=%s",
            static_cast<unsigned int>(channelNumber),
            stateText
        );
    };     
    return _buffer;
}

const char* StateBuilder::buildConfig(
    const DeviceStateSnapshot& snapshot)
{
    int position = snprintf(
        _buffer,
        sizeof(_buffer),
        "CONFIG"
    );

    for (uint8_t channel = 1;
         channel <= snapshot.channelCount && channel <= 8;
         channel++)
    {
        const char* modeText =
            snapshot.normallyClosedByChannel[channel] ? "NC" : "NO";

        position += snprintf(
            _buffer + position,
            sizeof(_buffer) - position,
            " R%u=%s",
            static_cast<unsigned int>(channel),
            modeText
        );
    }

    return _buffer;
}
