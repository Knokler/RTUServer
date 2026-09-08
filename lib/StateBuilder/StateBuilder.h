#ifndef STATE_BILDER_H
#define STATE_BILDER_H
#include<Arduino.h>
#include"CoreTypes.h"
#include"CoreTypes.h"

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
    const char* build (const DeviceStateSnapshot& snapshot);
private:
    char _buffer[128];    
};

#endif