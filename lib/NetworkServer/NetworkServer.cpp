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
    Serial.print(F("ETH INIT CS D"));
    Serial.println(_ethernetCsPin);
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

    Serial.println(F("NETWORK MODE: STATIC"));
    Serial.print(F("LOCAL IP: "));
    Serial.println(Ethernet.localIP());
    Serial.print(F("TCP PORT: "));
    Serial.println(_port);

    startTcpServer();
}   
    */
   void NetworkServer::begin()
{
    clearBuffers();

    Serial.print(F("ETH INIT CS D"));
    Serial.println(_ethernetCsPin);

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
    Serial.println(F("CLIENT CONNECTED"));

    bool commandReceived =
        readOneCommand(client);

    if (commandReceived)
    {
        Serial.print(F("COMMAND: "));
        Serial.println(_commandBuffer);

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

        Serial.print(F("RESPONSE: "));
        Serial.println(_responseBuffer);

        delay(30);
    }
    else
    {
        Serial.println(F("NO COMMAND RECEIVED"));
    }

    client.stop();

    Serial.println(F("CLIENT DISCONNECTED"));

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

    Serial.println(F("DHCP WAIT START"));

    while (!_isDhcpMode)
    {
        if (tryGetDhcpAddress())
        {
            _isDhcpMode =
                true;

            Serial.println(F("DHCP OK"));

            return;
        }

        Serial.println(F("DHCP FAILED"));
        Serial.println(F("DHCP RETRY AFTER DELAY"));

        waitBeforeNextDhcpTry();
    }
}
    void NetworkServer::printNetworkInfo()
    {
        Serial.print(F("NETWORK MODE: "));
        Serial.println(getNetworkModeText());
        Serial.print(F("LOCAL IP: "));
        Serial.print(Ethernet.localIP());
        Serial.print(F("TCP PORT: "));
        Serial.println(_port);
        Serial.print(F("DHCP ATTEMPT: "));
        Serial.print(_dhcpAttemptCounter);
    }
    void NetworkServer::startTcpServer()
    {
        _server.begin();
        delay(1000);
        Serial.println(F("SERVER READY"));
    }
    
    bool NetworkServer::tryGetDhcpAddress()
    {
        ResetMonitor::Kick();
        _dhcpAttemptCounter++;

        Serial.print(F("DHCP TRY #"));
        Serial.println(_dhcpAttemptCounter);

        const int dhcpResult = Ethernet.begin(_macAddress);

        Serial.print(F("DHCP RESULT: "));
        Serial.println(dhcpResult);

        Serial.print(F("ETH HARDWARE: "));
        Serial.println(
        EthernetBackend::matchesHardware(Ethernet.hardwareStatus())
            ? F("FOUND") : F("NOT FOUND")
    );

    Serial.print(F("ETH LINK: "));
    switch (Ethernet.linkStatus())
    {
        case LinkON:
            Serial.println(F("ON"));
            break;
        case LinkOFF:
            Serial.println(F("OFF"));
            break;
        default:
            Serial.println(F("UNKNOWN"));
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
