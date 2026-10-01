#ifndef STATE_BUILDER_H
#define STATE_BUILDER_H

#include <Arduino.h>
#include "CoreTypes.h"

/**
 * @brief Собирает текстовые ответы STATE и CONFIG.
 */
class StateBuilder
{
public:
    StateBuilder();

    /**
    * @brief Формирует ответ CONFIG с типами подключения каналов.
    * @param snapshot Снимок текущей конфигурации устройства.
    * @return Строка во внутреннем буфере, действующая до следующего
    *         вызова build() или buildConfig().
    */
    const char* buildConfig(const DeviceStateSnapshot& snapshot);

    /**
     * @brief Собирать строку состояния из готового снимка
     * 
     * @param snapshot снимок состояния устройства
     * @return Текстовая строка состояния.
     * 
     */
    const char* build (const DeviceStateSnapshot& snapshot);
private:
    // Максимальный ответ: STATE и восемь значений Rn=OFF (61 символ).
    char _buffer[64];
};

#endif
