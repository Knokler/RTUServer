// #error THIS_IS_THE_FILE_THAT_PLATFORMIO_BUILDS
#include <Arduino.h>
#include <stdio.h>
#include <string.h>
#include <ResetMonitor.h>
#include <NetworkServer.h>
#include <RelayManager.h>
#include <RelayDebug.h>

const char DeviceId[] = "NETPOWER-RM-TEST";


const uint8_t EthernetCsPin = 10;
const uint16_t TcpPort = 5020; 
/// @brief масив задействованых пинов для реле
const uint8_t RelayPins[RelayManager::RelayCount] =
{
    2,3,4,5
};
/// @brief Каким логическим сигналом будет задействованно реле
const bool RelayActiveLow = true;


RelayManager Relays(RelayPins,RelayActiveLow);

byte MacAddress[] =
{
    0x02, 0x4E, 0x50, 0x00, 0x00, 0x01
};

NetworkServer Network(
    TcpPort,
    EthernetCsPin,
    MacAddress,
    IPAddress(192, 168, 1, 222),
    IPAddress(192, 168, 1, 1),
    IPAddress(192, 168, 1, 1),
    IPAddress(255, 255, 255, 0));
unsigned long StartedAtMs = 0;

// ВАЖНО:
// D10 — CS Ethernet
// D11 — MOSI
// D12 — MISO
// D13 — SCK
// Эти пины под реле не использовать.


// ============================================================
// RELAY FUNCTIONS
// ============================================================


const char* stateToText(
    bool state)
{
    return state
        ? "ON"
        : "OFF";
}

bool parseRelayNumber(
    const char* text,
    uint8_t* relayNumber)
{
    if (text == NULL ||
        relayNumber == NULL)
    {
        return false;
    }

    if (text[0] != 'R')
    {
        return false;
    }

    if (text[1] < '1' ||
        text[1] > '4')
    {
        return false;
    }

    if (text[2] != '\0')
    {
        return false;
    }

    *relayNumber =
        text[1] - '0';

    return true;
}

void executeCommand(
    char* command,
    char* response,
    size_t responseSize)
{
    if (command == NULL ||
        response == NULL ||
        responseSize == 0)
    {
        return;
    }

    response[0] = '\0';

    char* word1 =
        strtok(command, " ");

    char* word2 =
        strtok(NULL, " ");

    char* word3 =
        strtok(NULL, " ");

    char* word4 =
        strtok(NULL, " ");

    if (word1 == NULL)
    {
        snprintf(
            response,
            responseSize,
            "ERR EMPTY COMMAND");

        return;
    }

    // --------------------------------------------------------
    // PING
    // --------------------------------------------------------

    if (strcmp(word1, "PING") == 0 &&
        word2 == NULL)
    {
        snprintf(
            response,
            responseSize,
            "OK PONG");

        return;
    }

    // --------------------------------------------------------
    // GET INFO
    // --------------------------------------------------------

    if (strcmp(word1, "GET") == 0 &&
    word2 != NULL &&
    strcmp(word2, "INFO") == 0 &&
    word3 == NULL)
{
    snprintf(
        response,
        responseSize,
        "OK INFO ID=%s FW=0.1 RELAYS=4",
        DeviceId);

    return;
}
    // --------------------------------------------------------
    // GET HEALTH
    // --------------------------------------------------------

    if (strcmp(word1, "GET") == 0 &&
    word2 != NULL &&
    strcmp(word2, "HEALTH") == 0 &&
    word3 == NULL)
{
    unsigned long uptimeSeconds =
        (millis() - StartedAtMs) / 1000UL;

    snprintf(
        response,
        responseSize,
        "OK HEALTH UP=%lu SW=%lu LR=%s MK=%02X",
        uptimeSeconds,
        Relays.getSwitchCounter(),
        ResetMonitor::GetLastResetText(),
        (unsigned int)ResetMonitor::GetLastMarker());

    return;
}

// --------------------------------------------------------
// GET RELAYS
// --------------------------------------------------------

if (strcmp(word1, "GET") == 0 &&
    word2 != NULL &&
    strcmp(word2, "RELAYS") == 0 &&
    word3 == NULL)
{
    snprintf(
        response,
        responseSize,
        "OK RELAYS R1=%s R2=%s R3=%s R4=%s",
        stateToText(Relays.getDeviceState(0)),
        stateToText(Relays.getDeviceState(1)),
        stateToText(Relays.getDeviceState(2)),
        stateToText(Relays.getDeviceState(3)));

    return;
}
    // --------------------------------------------------------
    // GET CONFIG
    // --------------------------------------------------------

    if (strcmp(word1, "GET") == 0 &&
        word2 != NULL &&
        strcmp(word2, "CONFIG") == 0 &&
        word3 == NULL)
    {
        snprintf(
            response,
            responseSize,
            "OK CONFIG M1=%s M2=%s M3=%s M4=%s MASK=0x%02X",
            Relays.getContactModeText(0),
            Relays.getContactModeText(1),
            Relays.getContactModeText(2),
            Relays.getContactModeText(3),
            (unsigned int)(Relays.getInvertMask()&0x0F));

        return;
    }
    //----------------------------------------------------------------------------
    //GET DEBUG
    //----------------------------------------------------------------------------
    if(strcmp(word1, "GET")==0 && word2!=0 && strcmp(word2,"DEBUG") == 0 && word3 == NULL )
    {
        NetPowerRtu :: RelayDebugSnapShot snapshot;
        snapshot.mainSize = sizeof(Relays);
        snapshot.implementationSize = Relays.getImplementationSize();
        snapshot.normallyClosedMask = Relays.getNormallyClosedMask();
        snapshot.coilMask = Relays.getCoilRawMask();
        snapshot.deviceMask = Relays.getDeviceRawMask();
        snapshot.switchCounter = Relays.getSwitchCounter();
        NetPowerRtu::RelayDebug::format(
            snapshot,
            response,
            responseSize
        );
        return;
    }

    // --------------------------------------------------------
    // MODE R1 NC / MODE R1 NO / MODE ALL NC / MODE ALL NO
    // --------------------------------------------------------

    if (strcmp(word1, "MODE") == 0 &&
        word2 != NULL &&
        word3 != NULL &&
        word4 == NULL)
    {
        bool normallyClosed = false;

        if (strcmp(word3, "NC") == 0)
        {
            normallyClosed = true;
        }
        else if (strcmp(word3, "NO") == 0)
        {
            normallyClosed = false;
        }
        else
        {
            snprintf(
                response,
                responseSize,
                "ERR MODE USE NC OR NO");

            return;
        }

        if (strcmp(word2, "ALL") == 0)
        {
            Relays.setAllContactMode(
                normallyClosed);

            snprintf(
                response,
                responseSize,
                "OK CONFIG M1=%s M2=%s M3=%s M4=%s MASK=0x%02X",
                Relays.getContactModeText(0),
                Relays.getContactModeText(1),
                Relays.getContactModeText(2),
                Relays.getContactModeText(3),
                (unsigned int)(Relays.getInvertMask()&0x0F));

            return;
        }

        uint8_t relayNumber = 0;

        if (!parseRelayNumber(
                word2,
                &relayNumber))
        {
            snprintf(
                response,
                responseSize,
                "ERR INVALID RELAY");

            return;
        }

        uint8_t relayIndex =
            relayNumber - 1;

        if (!Relays.setContactMode(
                relayIndex,
                normallyClosed))
        {
            snprintf(
                response,
                responseSize,
                "ERR MODE FAILED");

            return;
        }

        snprintf(
            response,
            responseSize,
            "OK CONFIG M1=%s M2=%s M3=%s M4=%s MASK=0x%02X",
            Relays.getContactModeText(0),
            Relays.getContactModeText(1),
            Relays.getContactModeText(2),
            Relays.getContactModeText(3),
            (unsigned int)(Relays.getInvertMask()&0x0F));

        return;
    }
    // --------------------------------------------------------
    // SET ALL ON / SET ALL OFF
    // --------------------------------------------------------

    if (strcmp(word1, "SET") == 0 &&
        word2 != NULL &&
        strcmp(word2, "ALL") == 0 &&
        word3 != NULL &&
        word4 == NULL)
    {
        if (strcmp(word3, "ON") == 0)
        {
            Relays.setAllDeviceState(true);

            snprintf(
                response,
                responseSize,
                "OK ALL ON");

            return;
        }

        if (strcmp(word3, "OFF") == 0)
        {
            Relays.setAllDeviceState(false);

            snprintf(
                response,
                responseSize,
                "OK ALL OFF");

            return;
        }

        snprintf(
            response,
            responseSize,
            "ERR INVALID STATE");

        return;
    }

    // --------------------------------------------------------
    // SET R1 ON / SET R1 OFF
    // --------------------------------------------------------

    if (strcmp(word1, "SET") == 0 &&
        word2 != NULL &&
        word3 != NULL &&
        word4 == NULL)
    {
        uint8_t relayNumber = 0;

        if (!parseRelayNumber(
                word2,
                &relayNumber))
        {
            snprintf(
                response,
                responseSize,
                "ERR INVALID RELAY");

            return;
        }

        bool state = false;

        if (strcmp(word3, "ON") == 0)
        {
            state = true;
        }
        else if (strcmp(word3, "OFF") == 0)
        {
            state = false;
        }
        else
        {
            snprintf(
                response,
                responseSize,
                "ERR INVALID STATE");

            return;
        }

        uint8_t relayIndex = relayNumber - 1;
        
        if (!Relays.setDeviceState(
                relayIndex,
                state))
        {
            snprintf(
                response,
                responseSize,
                "ERR SET FAILED");

            return;
        }

        snprintf(
            response,
            responseSize,
            "OK R%u %s",
            relayNumber,
            stateToText(Relays.getDeviceState(relayIndex)));

        return;
    }

    // --------------------------------------------------------
    // TOGGLE R1
    // --------------------------------------------------------

    if (strcmp(word1, "TOGGLE") == 0 &&
        word2 != NULL &&
        word3 == NULL)
    {
        uint8_t relayNumber = 0;

        if (!parseRelayNumber(
                word2,
                &relayNumber))
        {
            snprintf(
                response,
                responseSize,
                "ERR INVALID RELAY");

            return;
        }
        uint8_t relayIndex =
            relayNumber - 1;

        if (!Relays.toogleDeviceState(relayIndex))
        {
            snprintf(
                response,
                responseSize,
                "ERR TOGGLE FAILED");

            return;
        }

        snprintf(
            response,
            responseSize,
            "OK R%u %s",
            relayNumber,
            stateToText(Relays.getDeviceState(relayIndex)));

        return;
    }

            
    // --------------------------------------------------------
    // TEST WDT
    // --------------------------------------------------------

    if (strcmp(word1, "TEST") == 0 &&
        word2 != NULL &&
        strcmp(word2, "WDT") == 0 &&
        word3 == NULL &&
        word4 == NULL)
    {
        Relays.setAllDeviceState(true);

        uint8_t writtenMarker =
            ResetMonitor::MarkTestWdt();

        Serial.println(F("WDT TEST START"));

        Serial.print(F("EEPROM WRITE ADDR: "));
        Serial.println(ResetMonitor::GetMarkerAddress());

        Serial.print(F("EEPROM EXPECTED RAW: 0x"));
        Serial.println(ResetMonitor::GetTestMarker(), HEX);

        Serial.print(F("EEPROM WRITTEN RAW: 0x"));
        Serial.println(writtenMarker, HEX);

        if (writtenMarker == ResetMonitor::GetTestMarker())
        {
            Serial.println(F("RESET MARKER WRITE OK"));
        }
        else
        {
            Serial.println(F("RESET MARKER WRITE FAILED"));
        }

        Serial.println(F("DEVICE WILL HANG NOW"));

        Serial.flush();

        while (true)
        {
            // Специальное зависание для проверки watchdog.
        }
    }

    snprintf(
        response,
        responseSize,
        "ERR UNKNOWN COMMAND");

        
}

void setup()
{
    ResetMonitor::Prepare();
    Serial.begin(9600);
    delay(3000);

    Serial.println(F("================================"));
    Serial.println(F("NET POWER RTU START"));
    Serial.println(F("MODE: DHCP ONLY"));
    Serial.println(F("DEVICE: NETPOWER-01"));
    Serial.println(F("================================"));

    StartedAtMs = millis();

    Relays.begin();
    Serial.println(F("RELAY MODE M1="));
    Serial.println(Relays.getContactModeText(0));
    Serial.println(F(" M2="));
    Serial.println(Relays.getContactModeText(1));
    Serial.println(F(" M3="));
    Serial.println(Relays.getContactModeText(2));
    Serial.println(F(" M4="));
    Serial.println(Relays.getContactModeText(3));
    Serial.println(F("RELAYS READY"));
    Network.begin();
    ResetMonitor::Enable();
   
Serial.println(F("WATCHDOG ENABLED 8S"));
Serial.print(F("RESET MARKER RAW: 0x"));
Serial.println(ResetMonitor::GetLastMarker(), HEX);
Serial.print(F("LAST RESET: "));
Serial.println(ResetMonitor::GetLastResetText());
}

void loop()
{
    ResetMonitor::Kick();
    Network.poll(executeCommand);
    ResetMonitor::Kick();
}