#ifndef NETWORK_SERVER_H
#define NETWORK_SERVER_H

#include <Arduino.h>
#include <EthernetBackend.h>

// Shared startup timing for all boards/backends, matching the working Mega build.
// Override with 0 only for controlled startup comparisons.
#ifndef POWER_ETH_STARTUP_DELAY_MS
#define POWER_ETH_STARTUP_DELAY_MS 1500
#endif
#if POWER_ETH_STARTUP_DELAY_MS < 0 || POWER_ETH_STARTUP_DELAY_MS > 5000
#error POWER_ETH_STARTUP_DELAY_MS must be between 0 and 5000
#endif

class NetworkServer
{
public:
    typedef void (*CommandHandler)(
        char* command,
        char* response,
        size_t responseSize);

    /**
    * @brief Создаёт TCP-сервер с получением сетевых настроек через DHCP.
    * @param port Порт TCP.
    * @param ethernetCsPin Пин выбора Ethernet-контроллера.
    * @param macAddress MAC-адрес из шести байт.
    */
    NetworkServer(
        uint16_t port,
        uint8_t ethernetCsPin,
        const byte* macAddress);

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

    EthernetServer _server;

    bool _isDhcpMode;
    unsigned long _dhcpAttemptCounter;

    char _commandBuffer[64];
    char _responseBuffer[64];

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
