#include <SerialDiagnostics.h>
#include "NetworkServer.h"

#include <ResetMonitor.h>
#include <string.h>

NetworkServer::NetworkServer(
    uint16_t port,
    uint8_t ethernetCsPin,
    const byte* macAddress)
    : _port(port),
      _ethernetCsPin(ethernetCsPin),
      _server(port),
      _isDhcpMode(false),
      _dhcpAttemptCounter(0)
    {
        for (uint8_t i = 0; i < 6; i++)
        {
            _macAddress[i] = macAddress[i];
        }

        clearBuffers();
    }

/*
void NetworkServer::begin()
{
    clearBuffers();
    POWER_LOG(DiagnosticSerial.print(F("ETH INIT CS D")));
    POWER_LOG(DiagnosticSerial.println(_ethernetCsPin));
    Ethernet.init(_ethernetCsPin);
    waitForDhcpAddress();
    printNetworkInfo();
    startTcpServer();
} 
    */
   /*
void NetworkServer::begin()
{
    clearBuffers();
    _isDhcpMode = false;

    Ethernet.init(_ethernetCsPin);

    Ethernet.begin(
        _macAddress,
        IPAddress(192, 168, 120, 162), // IP устройства
        IPAddress(192, 168, 120, 1),   // DNS
        IPAddress(192, 168, 120, 1),   // Шлюз
        IPAddress(255, 255, 255, 0)    // Маска
    );

    POWER_LOG(DiagnosticSerial.println(F("NETWORK MODE: STATIC")));
    POWER_LOG(DiagnosticSerial.print(F("LOCAL IP: ")));
    POWER_LOG(DiagnosticSerial.println(Ethernet.localIP()));
    POWER_LOG(DiagnosticSerial.print(F("TCP PORT: ")));
    POWER_LOG(DiagnosticSerial.println(_port));

    startTcpServer();
}   
    */
   void NetworkServer::begin()
{
    clearBuffers();

#if POWER_ETH_STARTUP_DELAY_MS > 0
    // One finite pause before the first Ethernet initialization, never in poll().
    delay(POWER_ETH_STARTUP_DELAY_MS);
#endif

    POWER_LOG(DiagnosticSerial.print(F("ETH INIT CS D")));
    POWER_LOG(DiagnosticSerial.println(_ethernetCsPin));

    Ethernet.init(_ethernetCsPin);

    waitForDhcpAddress();
    printNetworkInfo();
    startTcpServer();
}
void NetworkServer::poll(
    CommandHandler commandHandler)
{
    ResetMonitor::Kick();
    if (_isDhcpMode)
    {
        Ethernet.maintain();
    }
    EthernetClient client =_server.available();
    if (client)
    {
        handleOneClient(
            client,
            commandHandler);
    }
    ResetMonitor::Kick();
}

bool NetworkServer::isDhcpMode() const
{
    return _isDhcpMode;
}

uint16_t NetworkServer::getTcpPort() const
{
    return _port;
}

IPAddress NetworkServer::getLocalIp() const
{
    return Ethernet.localIP();
}

void NetworkServer::clearBuffers()
{
    _commandBuffer[0] = '\0';
    _responseBuffer[0] = '\0';
}

void NetworkServer::trimLine(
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
           *start == '\t' ||
           *start == '\r' ||
           *start == '\n')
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

bool NetworkServer::readOneCommand(
    EthernetClient& client)
{
    clearBuffers();

    size_t index = 0;

    unsigned long startMs =
        millis();

    while (millis() - startMs < ReadTimeoutMs)
    {
        ResetMonitor::Kick();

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
                _commandBuffer[index] = '\0';

                trimLine(_commandBuffer);

                return strlen(_commandBuffer) > 0;
            }

            if (index < sizeof(_commandBuffer) - 1)
            {
                _commandBuffer[index] = c;
                index++;

                _commandBuffer[index] = '\0';
            }

            startMs =
                millis();
        }

        delay(1);
    }

    _commandBuffer[index] = '\0';

    trimLine(_commandBuffer);

    return strlen(_commandBuffer) > 0;
}

void NetworkServer::handleOneClient(
    EthernetClient client,
    CommandHandler commandHandler)
{
    POWER_LOG(DiagnosticSerial.println(F("CLIENT CONNECTED")));

    bool commandReceived =
        readOneCommand(client);

    if (commandReceived)
    {
        POWER_LOG(DiagnosticSerial.print(F("COMMAND: ")));
        POWER_LOG(DiagnosticSerial.println(_commandBuffer));

        if (commandHandler != NULL)
        {
            commandHandler(
                _commandBuffer,
                _responseBuffer,
                sizeof(_responseBuffer));
        }
        else
        {
            strncpy(
                _responseBuffer,
                "ERR NO COMMAND HANDLER",
                sizeof(_responseBuffer) - 1);

            _responseBuffer[sizeof(_responseBuffer) - 1] = '\0';
        }

        client.println(_responseBuffer);

        POWER_LOG(DiagnosticSerial.print(F("RESPONSE: ")));
        POWER_LOG(DiagnosticSerial.println(_responseBuffer));

        delay(30);
    }
    else
    {
        POWER_LOG(DiagnosticSerial.println(F("NO COMMAND RECEIVED")));
    }

    client.stop();

    POWER_LOG(DiagnosticSerial.println(F("CLIENT DISCONNECTED")));

   }

   // DHCP DIAGNOSTIK

   //гетер для количества попыток получения адресса
    unsigned long NetworkServer::getDhcpAttemptCounter() const
    {
        return _dhcpAttemptCounter;
    }

    const char* NetworkServer::getNetworkModeText() const
    {
        return _isDhcpMode
            ? "DHCP"
            : "NO IP";
    }

    // DHCP RETRY
   void NetworkServer::waitForDhcpAddress()
{
    _isDhcpMode =
        false;

    POWER_LOG(DiagnosticSerial.println(F("DHCP WAIT START")));

    while (!_isDhcpMode)
    {
        if (tryGetDhcpAddress())
        {
            _isDhcpMode =
                true;

            POWER_LOG(DiagnosticSerial.println(F("DHCP OK")));

            return;
        }

        POWER_LOG(DiagnosticSerial.println(F("DHCP FAILED")));
        POWER_LOG(DiagnosticSerial.println(F("DHCP RETRY AFTER DELAY")));

        waitBeforeNextDhcpTry();
    }
}
    void NetworkServer::printNetworkInfo()
    {
        POWER_LOG(DiagnosticSerial.print(F("NETWORK MODE: ")));
        POWER_LOG(DiagnosticSerial.println(getNetworkModeText()));
        POWER_LOG(DiagnosticSerial.print(F("LOCAL IP: ")));
        POWER_LOG(DiagnosticSerial.print(Ethernet.localIP()));
        POWER_LOG(DiagnosticSerial.print(F("TCP PORT: ")));
        POWER_LOG(DiagnosticSerial.println(_port));
        POWER_LOG(DiagnosticSerial.print(F("DHCP ATTEMPT: ")));
        POWER_LOG(DiagnosticSerial.print(_dhcpAttemptCounter));
    }
    void NetworkServer::startTcpServer()
    {
        _server.begin();
        delay(1000);
        POWER_LOG(DiagnosticSerial.println(F("SERVER READY")));
    }
    
    bool NetworkServer::tryGetDhcpAddress()
    {
        ResetMonitor::Kick();
        _dhcpAttemptCounter++;

        POWER_LOG(DiagnosticSerial.print(F("DHCP TRY #")));
        POWER_LOG(DiagnosticSerial.println(_dhcpAttemptCounter));

        const int dhcpResult = Ethernet.begin(_macAddress);

        POWER_LOG(DiagnosticSerial.print(F("DHCP RESULT: ")));
        POWER_LOG(DiagnosticSerial.println(dhcpResult));

        POWER_LOG(DiagnosticSerial.print(F("ETH HARDWARE: ")));
        POWER_LOG(DiagnosticSerial.println(
        EthernetBackend::matchesHardware(Ethernet.hardwareStatus())
            ? F("FOUND") : F("NOT FOUND")
    ));

    POWER_LOG(DiagnosticSerial.print(F("ETH LINK: ")));
    switch (Ethernet.linkStatus())
    {
        case LinkON:
            POWER_LOG(DiagnosticSerial.println(F("ON")));
            break;
        case LinkOFF:
            POWER_LOG(DiagnosticSerial.println(F("OFF")));
            break;
        default:
            POWER_LOG(DiagnosticSerial.println(F("UNKNOWN")));
            break;
    }

    ResetMonitor::Kick();
    return dhcpResult == 1;
}
    void NetworkServer :: waitBeforeNextDhcpTry()
    {
        unsigned long startMS = millis();
        while (millis()-startMS < DhcpRetryDelayMs )
        {
            ResetMonitor::Kick();
            delay(100);
        }
        
    }
