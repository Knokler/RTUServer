#ifndef NETWORK_SERVER_H
#define NETWORK_SERVER_H

#include <Arduino.h>
#include <UIPEthernet.h>

class NetworkServer
{
public:
    typedef void (*CommandHandler)(
        char* command,
        char* response,
        size_t responseSize);

    NetworkServer(
        uint16_t port,
        uint8_t ethernetCsPin,
        const byte* macAddress,
        const IPAddress& fallbackIp,
        const IPAddress& dnsIp,
        const IPAddress& gatewayIp,
        const IPAddress& subnetMask);

    void begin();

    void poll(
        CommandHandler commandHandler);

    bool isDhcpMode() const;

    uint16_t getTcpPort() const;

    IPAddress getLocalIp() const;
    /// @brief счетчик попыток получить адресс
    /// @return количество попыток
    unsigned long getDhcpAttemptCounter() const;
    const char* getNetworkModeText() const;

private:
    static const unsigned long ReadTimeoutMs = 800UL;
    static const unsigned long DhcpRetryDelayMs = 15000UL;    
    uint16_t _port;
    uint8_t _ethernetCsPin;

    byte _macAddress[6];

    IPAddress _fallbackIp;
    IPAddress _dnsIp;
    IPAddress _gatewayIp;
    IPAddress _subnetMask;

    EthernetServer _server;

    bool _isDhcpMode;
    unsigned long _dhcpAttemptCounter;

    char _commandBuffer[64];
    char _responseBuffer[128];

    void clearBuffers();

    void trimLine(
        char* text);

    /// @brief Повторение цыкла до получения IPAddress 
    void waitForDhcpAddress();
    /// @brief Одна попытка получения Аддресса
    /// @return true если успешно
    bool tryGetDhcpAddress();
    /// @brief Ожидание в 5 секунд перед получением Адресса
    void waitBeforeNextDhcpTry();
    /// @brief отсылка в порт параметров IP
    void printNetworkInfo();
    /// @brief запускает сервер.
    void startTcpServer();    
    /// @brief Чтение одной команды    
    bool readOneCommand(
        EthernetClient& client);

    void handleOneClient(
        EthernetClient client,
        CommandHandler commandHandler);
};

#endif