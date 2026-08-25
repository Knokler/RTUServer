#ifndef STATE_BILDER_H
#define STATE_BILDER_H
#include<Arduino.h>
#include"CoreTypes.h"

/**
 * @brief Снимок текущего состояния устройства.
 *
 * Это обычная структура данных.
 * Без virtual, без интерфейсов, без fake-устройств.
 */
struct DeviceStateSnapShot
{
    uint8_t channelCount;
    bool loadOnByChannel[9];
    bool normallyClosedByChannel[9];
    MemoryStatus memoryStatus;
};
/**
 * @brief Собирает текстовый ответ состояния устройства
 * 
 * Пример будущего ответа:
 * STATE R1=ON
 */
/**
 * @brief Собирает текстовый ответ состояние устройства
 * 
 * пример будещего ответа
 * STATE R1=ON
 */
class StateBuilder
{
public:
    StateBuilder();
    /**
     * @brief Собирать строку состояния из готового снимка
     * 
     * @param snapshot снимок состояния устройства
     * @return Текстовая строка состояния.
     * 
     */
    const char* build (const DeviceStateSnapShot& snapshot);
private:
    char _buffer[128];    
};

#endif