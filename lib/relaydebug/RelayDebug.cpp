#include <RelayDebug.h>
#include <stdio.h>
namespace NetPowerRtu
{
void RelayDebug::format(
    const RelayDebugSnapShot& snapshot,
    char* response,
    size_t responseSize 
)
{
    if(response == NULL || responseSize == 0)
    {
        return ;
    }

    snprintf (
        response,
        responseSize,
        "OK DBG SM=%u SI=%u NC=%02X CO=%02X DV=%02X SW=%lu",
        snapshot.mainSize,
        snapshot.implementationSize,
        (unsigned int)snapshot.normallyClosedMask,
        (unsigned int)snapshot.coilMask,
        (unsigned int)snapshot.deviceMask,
        snapshot.switchCounter
    );

}
}