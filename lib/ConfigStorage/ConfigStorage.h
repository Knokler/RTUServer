#ifndef  CONFIG_STORAGE_H
#define CONFIG_STORAGE_H

#include <Arduino.h>
#include "CoreTypes.h"

/**
 * @brief Абстрактный драйвер EEPROM.
 *
 * Нужен для отделения бизнес-логики ConfigStorage от конкретного железа.
 * В тестах вместо настоящей EEPROM используется FakeEepromDrive.
 */
class IEepromDriver
{
    public : 
        virtual uint8_t readByte(int address) = 0;
        virtual void writeByte(int address,uint8_t value) = 0;        
};
/**
 * @brief Хранилище конфигурации подключения каналов реле.
 *
 * ConfigStorage хранит только конфигурацию NC/NO.
 * Runtime-состояние реле ON/OFF в EEPROM не записывается.
 *
 * Текущая схема хранения:
 * - EEPROM[0] — копия A connectionMask
 * - EEPROM[1] — копия B connectionMask
 *
 * Если копии совпадают, конфигурация считается исправной.
 * Если копии отличаются, используется безопасная маска 0x0F
 * и выставляется MemoryStatus::Fault.
 */
class ConfigStorage
{
    public:
    /**
     * @brief Создаёт хранилище конфигурации.
     *
     * @param eeprom Драйвер EEPROM.
     */
        explicit ConfigStorage(IEepromDriver& eeprom);
       /**
     * @brief Загружает конфигурацию подключения каналов из EEPROM.
     *
     * @return Снимок конфигурации и статус памяти.
     */
        ChannelConfigSnapshot load();
        /**
     * @brief Возвращает статус последнего чтения конфигурации.
     *
     * @return MemoryStatus::Ok или MemoryStatus::Fault.
     */
        MemoryStatus getMemoryStatus() const;
        /**
     * @brief Сохраняет конфигурацию подключения каналов в EEPROM.
     *
     * Маска записывается в две копии EEPROM.
     *
     * @param config Снимок конфигурации для сохранения.
     * @return Статус выполнения операции.
     */
        OperationStatus Save(const ChannelConfigSnapshot& config);

    private :
        IEepromDriver& _eeprom;
        MemoryStatus _memoryStatus;
};

#endif