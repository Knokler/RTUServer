#ifndef RESET_MONITOR_H
#define RESET_MONITOR_H

#include <Arduino.h>

namespace ResetMonitor
{
    void Prepare();
    void Enable();
    void Kick();

    uint8_t MarkTestWdt();

    uint8_t GetLastMarker();
    uint8_t GetTestMarker();
    int GetMarkerAddress();

    bool WasWatchdogReset();
    bool WasTestWdtCommand();

    const char* GetLastResetText();
}

#endif