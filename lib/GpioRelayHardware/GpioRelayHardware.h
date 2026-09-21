#pragma once

#include <Arduino.h>
#include "DeviceController.h"

/**
 * @brief Управляет восемью катушками реле через D2–D9.
 *
 * Номера каналов — 1–8. Тип подключения NC/NO здесь не учитывается.
 */
class GpioRelayHardware : public IRelayHardware
{
public:
    /** @brief Настраивает выходы с выключенными катушками. */
    void begin();

    /**
     * @brief Устанавливает состояние катушки.
     * @param channelNumber Номер канала 1–8.
     * @param coilOn true — включить катушку.
     */
    void setCoil(uint8_t channelNumber, bool coilOn) override;

    /**
     * @brief Возвращает последнее заданное состояние катушки.
     *
     * Это программное состояние, без обратной связи от контактов.
     * @param channelNumber Номер канала 1–8.
     * @return true — катушке задано включённое состояние.
     */
    bool getCoil(uint8_t channelNumber) const override;

private:
    uint8_t _coilMask = 0;
};