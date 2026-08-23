#ifndef RELAY_DEBUG_H
#define RELAY_DEBUG_H

#include<Arduino.h>

namespace NetPowerRtu
{
struct RelayDebugSnapShot
{
    unsigned int mainSize;
    unsigned int implementationSize;

    uint8_t normallyClosedMask;
    uint8_t coilMask;
    uint8_t deviceMask;

    unsigned long switchCounter;
};

class RelayDebug
{
    public: 
        static void format (
            const RelayDebugSnapShot& snapshot,
            char* response,
            size_t responseSize
        );

};
}
#endif