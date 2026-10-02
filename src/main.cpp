#include <SerialDiagnostics.h>
#include <Arduino.h>
#include <stdio.h>

#include "ResetMonitor.h"
#include "NetworkServer.h"
#include "ArduinoEepromDriver.h"
#include "ConfigStorage.h"
#include "GpioRelayHardware.h"
#include "DeviceController.h"
#include "CommandParser.h"
#include "CommandProcessor.h"
#include <BoardProfile.h>
#include <MqttConfig.h>
#if POWER_MQTT_ENABLED
#include <MqttTransport.h>
#endif

namespace
{
    const uint16_t TcpPort = 5020;

    byte MacAddress[] = {
        0x02, 0x4E, 0x50, 0x00, 0x00, 0x01
    };

    ArduinoEepromDriver Eeprom;
    ConfigStorage Storage(Eeprom);
    GpioRelayHardware Hardware;
    CommandParser Parser;

    CommandProcessor* Processor = nullptr;
#if POWER_MQTT_ENABLED
    MqttTransport Mqtt;
#endif

    NetworkServer Network(
        TcpPort,
        BoardProfile::EthernetCsPin,
        MacAddress
    );

#if POWER_STATUS_LOG_ENABLED
    // Retry whole lines on later loop iterations instead of waiting for UART space.
    void printNetworkDetails()
    {
        static uint8_t stage = 0;
        char line[48];
        if (stage == 0) {
#if ETHERNET_BACKEND == NET_ETH_W5100 || ETHERNET_BACKEND == NET_ETH_W5500
            byte actualMac[6];
            Ethernet.MACAddress(actualMac);
            snprintf_P(line, sizeof(line), PSTR("MAC HW: %02X:%02X:%02X:%02X:%02X:%02X"),
                static_cast<unsigned>(actualMac[0]), static_cast<unsigned>(actualMac[1]),
                static_cast<unsigned>(actualMac[2]), static_cast<unsigned>(actualMac[3]),
                static_cast<unsigned>(actualMac[4]), static_cast<unsigned>(actualMac[5]));
            if (!StatusDiagnostics::writeLine(line)) return;
#endif
            ++stage;
            return;
        }
#if POWER_MQTT_ENABLED
        if (stage == 1) {
            snprintf_P(line, sizeof(line), PSTR("BROKER: %u.%u.%u.%u:%u"),
                static_cast<unsigned>(MqttConfig::BrokerIp[0]), static_cast<unsigned>(MqttConfig::BrokerIp[1]),
                static_cast<unsigned>(MqttConfig::BrokerIp[2]), static_cast<unsigned>(MqttConfig::BrokerIp[3]),
                static_cast<unsigned>(MqttConfig::BrokerPort));
            if (StatusDiagnostics::writeLine(line)) ++stage;
        }
#endif
    }
#endif
}

/**
 * @brief Передаёт сетевую команду парсеру и обработчику.
 * @param command Входная строка команды.
 * @param response Буфер сетевого ответа.
 * @param responseSize Размер буфера ответа.
 */
void executeCommand(
    char* command,
    char* response,
    size_t responseSize)
{
    if (response == nullptr || responseSize == 0)
    {
        return;
    }

    if (command == nullptr || Processor == nullptr)
    {
        snprintf(response, responseSize, "ERR");
        return;
    }

    const CommandRequest request = Parser.parse(command);
    const char* text = Processor->process(request);

    snprintf(response, responseSize, "%s", text);
#if POWER_MQTT_ENABLED
    if (request.type == CommandType::SetLoadState || request.type == CommandType::SetAllOff ||
        request.type == CommandType::SetMode) {
        Mqtt.markStateDirty();
    }
#endif
}

/**
 * @brief Инициализирует GPIO, конфигурацию, обработчик и сеть.
 */
void setup()
{
    ResetMonitor::Prepare();
    Hardware.begin();
    StatusDiagnostics::begin();

    POWER_LOG(DiagnosticSerial.begin(9600));
#if POWER_STATUS_LOG_ENABLED
#if POWER_MQTT_ENABLED
    StatusDiagnostics::writeLine_P(PSTR("DEVICE: " MQTT_DEVICE_ID));
#endif
    {
        char line[32];
        snprintf_P(line, sizeof(line), PSTR("MAC CFG: %02X:%02X:%02X:%02X:%02X:%02X"),
            static_cast<unsigned>(MacAddress[0]), static_cast<unsigned>(MacAddress[1]),
            static_cast<unsigned>(MacAddress[2]), static_cast<unsigned>(MacAddress[3]),
            static_cast<unsigned>(MacAddress[4]), static_cast<unsigned>(MacAddress[5]));
        StatusDiagnostics::writeLine(line);
    }
#endif
    POWER_LOG(DiagnosticSerial.print(F("NETPOWER RTU - ")));
    POWER_LOG(DiagnosticSerial.print(BoardProfile::ChannelCount));
    POWER_LOG(DiagnosticSerial.println(F(" CHANNELS")));
    POWER_LOG(DiagnosticSerial.print(F("PHYSICAL RELAYS: ")));
    POWER_LOG(DiagnosticSerial.println(BoardProfile::RelayCount));

    const ChannelConfigSnapshot config = Storage.load();

    // Создаются один раз после чтения EEPROM.
    // static сохраняет объекты после выхода из setup(), без new.
    static DeviceController controller(
        Hardware,
        config.connectionMask,
        &Storage,
        BoardProfile::ChannelCount
    );

    static CommandProcessor processor(controller);
    Processor = &processor;

    POWER_LOG(DiagnosticSerial.print(F("CONFIG MASK: 0x")));
    POWER_LOG(DiagnosticSerial.println(config.connectionMask, HEX));

    POWER_LOG(DiagnosticSerial.print(F("EEPROM: ")));
    if (config.memoryStatus == MemoryStatus::Ok)
    {
        POWER_LOG(DiagnosticSerial.println(F("OK")));
    }
    else
    {
        POWER_LOG(DiagnosticSerial.println(F("FAULT - DEFAULT MASK")));
    }
    
    Network.begin();
#if POWER_STATUS_LOG_ENABLED
    {
        const IPAddress ip = Network.getLocalIp();
        char line[40];
        snprintf_P(line, sizeof(line), PSTR("IP: %u.%u.%u.%u TCP: %u"),
            static_cast<unsigned>(ip[0]), static_cast<unsigned>(ip[1]),
            static_cast<unsigned>(ip[2]), static_cast<unsigned>(ip[3]),
            static_cast<unsigned>(TcpPort));
        StatusDiagnostics::writeLine(line);
    }
#endif
    ResetMonitor::Enable();
#if POWER_MQTT_ENABLED
    Mqtt.begin(executeCommand);
    POWER_LOG(DiagnosticSerial.println(F("MQTT ENABLED")));
#elif POWER_STATUS_LOG_ENABLED
    StatusDiagnostics::writeLine_P(PSTR("MQTT DISABLED"));
#endif

    POWER_LOG(DiagnosticSerial.println(F("READY")));
}

/** @brief Обслуживает сеть и watchdog. */
void loop()
{
    ResetMonitor::Kick();
    Network.poll(executeCommand);
    ResetMonitor::Kick();
#if POWER_MQTT_ENABLED
    Mqtt.poll();
    ResetMonitor::Kick();
#endif
#if POWER_STATUS_LOG_ENABLED
    printNetworkDetails();
#endif
}
