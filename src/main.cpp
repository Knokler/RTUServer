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

    Serial.begin(9600);
    Serial.print(F("NETPOWER RTU - "));
    Serial.print(BoardProfile::ChannelCount);
    Serial.println(F(" CHANNELS"));
    Serial.print(F("PHYSICAL RELAYS: "));
    Serial.println(BoardProfile::RelayCount);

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

    Serial.print(F("CONFIG MASK: 0x"));
    Serial.println(config.connectionMask, HEX);

    Serial.print(F("EEPROM: "));
    if (config.memoryStatus == MemoryStatus::Ok)
    {
        Serial.println(F("OK"));
    }
    else
    {
        Serial.println(F("FAULT - DEFAULT MASK"));
    }
    
    //delay(5000);
    Network.begin();
    ResetMonitor::Enable();
#if POWER_MQTT_ENABLED
    Mqtt.begin(executeCommand);
    Serial.println(F("MQTT ENABLED"));
#endif

    Serial.println(F("READY"));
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
}
