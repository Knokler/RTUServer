#include "ResetMonitor.h"

#include <avr/wdt.h>
#include <EEPROM.h>

namespace
{
    const int ResetMarkerAddress = 32;

    const uint8_t ResetMarkerNone = 0x00;

    // Используем 0x5A вместо 0xA5, чтобы исключить проблемы signed/unsigned.
    const uint8_t ResetMarkerTestWdt = 0x5A;

    bool wasWatchdogReset = false;
    bool wasTestWdtCommand = false;

    uint8_t lastResetMarker = 0;
}

namespace ResetMonitor
{
    void Prepare()
    {
        uint8_t resetFlags =
            MCUSR;

        MCUSR = 0;

        wdt_disable();

        wasWatchdogReset =
            (resetFlags & _BV(WDRF)) != 0;

        lastResetMarker =
            EEPROM.read(ResetMarkerAddress);

        wasTestWdtCommand =
            lastResetMarker == ResetMarkerTestWdt;

        if (lastResetMarker != ResetMarkerNone)
        {
            EEPROM.write(
                ResetMarkerAddress,
                ResetMarkerNone);

            delay(20);
        }
    }

    void Enable()
    {
        wdt_enable(WDTO_8S);
    }

    void Kick()
    {
        wdt_reset();
    }

    uint8_t MarkTestWdt()
    {
        EEPROM.write(
            ResetMarkerAddress,
            ResetMarkerTestWdt);

        delay(20);

        return EEPROM.read(ResetMarkerAddress);
    }

    uint8_t GetLastMarker()
    {
        return lastResetMarker;
    }

    uint8_t GetTestMarker()
    {
        return ResetMarkerTestWdt;
    }

    int GetMarkerAddress()
    {
        return ResetMarkerAddress;
    }

    bool WasWatchdogReset()
    {
        return wasWatchdogReset;
    }

    bool WasTestWdtCommand()
    {
        return wasTestWdtCommand;
    }

    const char* GetLastResetText()
    {
        if (wasTestWdtCommand)
        {
            return "WDT_TEST";
        }

        if (wasWatchdogReset)
        {
            return "WDT_UNKNOWN";
        }

        return "NORMAL";
    }
}