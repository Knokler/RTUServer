#ifndef AURDUINO_EEPROM_DRIVER_H
#define AURDUINO_EEPROM_DRIVER_H

#include<Arduino.h>
#include<ConfigStorage.h>
/**
 * @brief Реальный драйвер EEPROM для ARDUINO.
 * Реализует интерфейс IEepromdriver и связывает ConfigStorage
 * с настойщей EEPROM микроконтролера
 */
class ArduinoEepromDriver : public IEepromDriver
{
public :
    /**
     * @brief Читает один байт из EEPROM
     * @param address Адресс байта EEPROM.
     * @return Значение байта.
     */
    uint8_t readByte(int address) override;
    /**
     * @brief пишет байт в EEPROM
     * 
     * @param address адресс записи
     * @param value значение
     */
    void writeByte(int address,uint8_t value) override;
};

#endif