#include <Arduino.h>
#include <UIPEthernet.h>
#include <stdio.h>
#include <string.h>
#include <ResetMonitor.h>

// ============================================================
// DEVICE SETTINGS
// ============================================================

const char DeviceId[] = "NETPOWER-01";

const uint8_t EthernetCsPin = 10;
const uint16_t TcpPort = 5020;

// Уникальный MAC. Для второго устройства поменять последний байт на 0x02.
byte MacAddress[] =
{
    0x02,
    0x4E,
    0x50,
    0x00,
    0x00,
    0x01
};

// Fallback IP, если DHCP не ответил.
IPAddress FallbackIp(
    192,
    168,
    1,
    222);

IPAddress DnsIp(
    192,
    168,
    1,
    1);

IPAddress GatewayIp(
    192,
    168,
    1,
    1);

IPAddress SubnetMask(
    255,
    255,
    255,
    0);

EthernetServer Server(TcpPort);

bool IsDhcpMode = false;


// ============================================================
// RELAY SETTINGS
// ============================================================

// ВАЖНО:
// D10 — CS Ethernet
// D11 — MOSI
// D12 — MISO
// D13 — SCK
// Эти пины под реле не использовать.

const uint8_t RelayCount = 4;

const uint8_t RelayPins[RelayCount] =
{
    2,
    3,
    4,
    5
};

// Большинство китайских модулей реле активируются LOW.
const bool RelayActiveLow = true;

bool RelayStates[RelayCount] =
{
    false,
    false,
    false,
    false
};

unsigned long SwitchCounter = 0;
unsigned long StartedAtMs = 0;

// ============================================================
// RELAY FUNCTIONS
// ============================================================

void writeRelayHardware(
    uint8_t relayIndex,
    bool state)
{
    if (relayIndex >= RelayCount)
    {
        return;
    }

    uint8_t pinLevel;

    if (RelayActiveLow)
    {
        pinLevel =
            state
                ? LOW
                : HIGH;
    }
    else
    {
        pinLevel =
            state
                ? HIGH
                : LOW;
    }

    digitalWrite(
        RelayPins[relayIndex],
        pinLevel);
}

void beginRelays()
{
    for (uint8_t i = 0; i < RelayCount; i++)
    {
        RelayStates[i] = false;

        // Сначала выставляем безопасный уровень OFF,
        // потом включаем pinMode OUTPUT.
        writeRelayHardware(
            i,
            false);

        pinMode(
            RelayPins[i],
            OUTPUT);

        writeRelayHardware(
            i,
            false);
    }
}

bool setRelayState(
    uint8_t relayNumber,
    bool state)
{
    if (relayNumber < 1 ||
        relayNumber > RelayCount)
    {
        return false;
    }

    uint8_t relayIndex =
        relayNumber - 1;

    if (RelayStates[relayIndex] != state)
    {
        SwitchCounter++;
    }

    RelayStates[relayIndex] =
        state;

    writeRelayHardware(
        relayIndex,
        state);

    return true;
}

bool toggleRelay(
    uint8_t relayNumber)
{
    if (relayNumber < 1 ||
        relayNumber > RelayCount)
    {
        return false;
    }

    uint8_t relayIndex =
        relayNumber - 1;

    bool newState =
        !RelayStates[relayIndex];

    return setRelayState(
        relayNumber,
        newState);
}

void setAllRelays(
    bool state)
{
    for (uint8_t relayNumber = 1;
         relayNumber <= RelayCount;
         relayNumber++)
    {
        setRelayState(
            relayNumber,
            state);
    }
}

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

// ============================================================
// TEXT HELPERS
// ============================================================

void trimLine(
    char* text)
{
    if (text == NULL)
    {
        return;
    }

    size_t length =
        strlen(text);

    while (length > 0 &&
           (text[length - 1] == ' ' ||
            text[length - 1] == '\t' ||
            text[length - 1] == '\r' ||
            text[length - 1] == '\n'))
    {
        text[length - 1] = '\0';
        length--;
    }

    char* start =
        text;

    while (*start == ' ' ||
           *start == '\t')
    {
        start++;
    }

    if (start != text)
    {
        memmove(
            text,
            start,
            strlen(start) + 1);
    }
}

bool readLine(
    EthernetClient& client,
    char* buffer,
    size_t bufferSize,
    unsigned long timeoutMs)
{
    if (buffer == NULL ||
        bufferSize == 0)
    {
        return false;
    }

    buffer[0] = '\0';

    size_t index = 0;
    unsigned long startedAt =
        millis();

    while (client.connected() &&
           millis() - startedAt < timeoutMs)
    {
        while (client.available() > 0)
        {
            char c =
                client.read();

            if (c == '\r')
            {
                continue;
            }

            if (c == '\n')
            {
                buffer[index] = '\0';
                trimLine(buffer);

                return strlen(buffer) > 0;
            }

            if (index < bufferSize - 1)
            {
                buffer[index] = c;
                index++;
            }
        }
    }

    if (index > 0)
    {
        buffer[index] = '\0';
        trimLine(buffer);

        return strlen(buffer) > 0;
    }

    return false;
}

// ============================================================
// COMMAND PROCESSOR
// ============================================================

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
            "OK INFO DEVICE=NET_POWER_RTU ID=%s FW=0.1 HW=NANO_ENC28J60 RELAYS=4 IPMODE=%s",
            DeviceId,
            IsDhcpMode ? "DHCP" : "STATIC");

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
            "OK HEALTH UPTIME=%lu SWITCHES=%lu LASTRESET=%lu RESETMARKER=0x%02X",
            uptimeSeconds,
            SwitchCounter,
            ResetMonitor::GetLastResetText(),
            ResetMonitor::GetLastMarker());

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
            stateToText(RelayStates[0]),
            stateToText(RelayStates[1]),
            stateToText(RelayStates[2]),
            stateToText(RelayStates[3]));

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
            setAllRelays(true);

            snprintf(
                response,
                responseSize,
                "OK ALL ON");

            return;
        }

        if (strcmp(word3, "OFF") == 0)
        {
            setAllRelays(false);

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

        if (!setRelayState(
                relayNumber,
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
            stateToText(state));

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

        if (!toggleRelay(relayNumber))
        {
            snprintf(
                response,
                responseSize,
                "ERR TOGGLE FAILED");

            return;
        }

        uint8_t relayIndex =
            relayNumber - 1;

        snprintf(
            response,
            responseSize,
            "OK R%u %s",
            relayNumber,
            stateToText(RelayStates[relayIndex]));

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
        setAllRelays(false);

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

// ============================================================
// NETWORK
// ============================================================

void beginNetwork()
{
    Serial.println(F("ETH INIT CS D10"));

    Ethernet.init(EthernetCsPin);

    delay(500);

    Serial.println(F("ETH DHCP START"));

    int dhcpResult =
        Ethernet.begin(MacAddress);

    Serial.print(F("DHCP RESULT: "));
    Serial.println(dhcpResult);

    if (dhcpResult == 0)
    {
        Serial.println(F("DHCP FAILED"));
        Serial.println(F("USING FALLBACK STATIC IP"));

        IsDhcpMode = false;

        Ethernet.begin(
            MacAddress,
            FallbackIp,
            DnsIp,
            GatewayIp,
            SubnetMask);
    }
    else
    {
        Serial.println(F("DHCP OK"));

        IsDhcpMode = true;
    }

    delay(1000);

    Server.begin();

    Serial.print(F("LOCAL IP: "));
    Serial.println(Ethernet.localIP());

    Serial.print(F("TCP PORT: "));
    Serial.println(TcpPort);

    Serial.println(F("SERVER READY"));
}

void handleClient(
    EthernetClient& client)
{
    Serial.println(F("CLIENT CONNECTED"));

    while (client.connected())
    {
        char command[64];
        char originalCommand[64];
        char response[160];

        bool hasCommand =
            readLine(
                client,
                command,
                sizeof(command),
                5000);

        if (!hasCommand)
        {
            break;
        }

        strncpy(
            originalCommand,
            command,
            sizeof(originalCommand));

        originalCommand[sizeof(originalCommand) - 1] = '\0';

        Serial.print(F("COMMAND: "));
        Serial.println(originalCommand);

        executeCommand(
            command,
            response,
            sizeof(response));

        client.println(response);

        Serial.print(F("RESPONSE: "));
        Serial.println(response);
    }

    client.stop();

    Serial.println(F("CLIENT DISCONNECTED"));
}



// ============================================================
// ARDUINO MAIN
// ============================================================

void setup()
{
    ResetMonitor::Prepare();
    Serial.begin(9600);
    delay(3000);

    Serial.println(F("================================"));
    Serial.println(F("NET POWER RTU START"));
    Serial.println(F("MODE: DHCP WITH STATIC FALLBACK"));
    Serial.println(F("DEVICE: NETPOWER-01"));
    Serial.println(F("================================"));

    StartedAtMs =
        millis();

    beginRelays();

    Serial.println(F("RELAYS READY"));

    beginNetwork();

    ResetMonitor::Enable();

    Serial.println(F("WATCHDOG ENABLED 8S"));
    Serial.print(F("RESET MARKER RAW: 0x"));
    Serial.println(ResetMonitor::GetLastMarker(), HEX);
    Serial.println(ResetMonitor::GetLastResetText());
    
    Serial.println(F("RESET MARKER RAW: 0X"));
    Serial.println(ResetMonitor::GetLastMarker(),HEX);
    Serial.println(F("LAST RESET: "));
    Serial.println(ResetMonitor::GetLastResetText());
}

void loop()
{
    ResetMonitor::Kick();
    if (IsDhcpMode)
    {
        Ethernet.maintain();
    }
    EthernetClient client =Server.available();
    if (client)
    {
        handleClient(client);
    }
    ResetMonitor::Kick();
}