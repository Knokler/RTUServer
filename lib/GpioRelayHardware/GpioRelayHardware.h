#pragma once

#include <Arduino.h>
#include "DeviceController.h"

/**
 * @brief Управляет катушками реле согласно выбранному BoardProfile.
 *
 * Nano: 1–8 (D2–D9); Uno Relay4: 1–4 (D7,D6,D5,D4), 5–8 виртуальные.
 * Виртуальные каналы сохраняют состояние катушки в RAM без записи на GPIO.
 * Тип подключения NC/NO здесь не учитывается.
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
