#ifndef  CORE_TYPES_H
#define  CORE_TYPES_H
#include <Arduino.h>


/**
 * @brief перечень команд протокола
 * 
 */
enum class CommandType: uint8_t
{
    Unknow = 0,
    Ping = 1,
    SetLoadState = 2,
    SetAllOff = 3,
    SetMode = 4,
    GetState = 5,
    GetConfig = 6
    
    
};
struct CommandRequest
{
    CommandType type;
    uint8_t channelNumber;
    bool loadOn;
    bool normallyClosed;

};

/**
 * @brief  Состояние эноргонезависимой памяти конфигурации
 * 
 */
enum class MemoryStatus : uint8_t
{
    /**
     * @brief EEPROM прочитанна без ошибки
     * 
     */
    Ok=0,
    /**
     * @brief EEPROM прочитанна с ошибкой
     * 
     */
    Fault =1
};
/**
 * @brief Снимок текущего состояния устройства.
 *
 * Это обычная структура данных.
 * Без virtual, без интерфейсов, без fake-устройств.
 */
struct DeviceStateSnapshot
{
    uint8_t channelCount;
    bool loadOnByChannel[9];
    bool normallyClosedByChannel[9];
    MemoryStatus memoryStatus;
};
/**
 * @brief Общий результат выполнения операции
 * 
 */
enum class OperationStatus :uint8_t
{
    /**
     * @brief Операция прошла успешно
     * 
     */
    Ok=0,
    /**
     * @brief Операция закончилась ошибкой
     * 
     */
    Erorre=1
};
/**
 * @brief Снимок подключения конфигурации реле
 * connectionMask хранит тип внешнего подключения нагрузки0
 * бит 1 означает NC-канал, бит 0 означает NO-канал
 * ВАЖНО ЭТО НЕ СОСТОЯНИЕ РЕЛЕ ON/OFF И НЕ СОСТОЯНИЕ КАТУШКИ
 */
struct  ChannelConfigSnapshot
{
    /** 
     * @brief Битовая маска подключения каналов NC/NO.
     */
    uint8_t connectionMask;
    /**
     * @brief Статус последнего чтения конфигурации из EEPROM 
     * 
     */
    MemoryStatus memoryStatus;
};
#endif
