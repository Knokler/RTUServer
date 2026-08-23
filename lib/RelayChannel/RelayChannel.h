#ifndef RELAY_CHANNEL_H
#define RELAY_CHANNEL_H
#include <Arduino.h>
/**
 * @brief Логическая модель одного канала реле.
 *Класс не управляет физическим пином 
 *Он только выисляет связь между состоянием катушки реле
 * и логическим состоянием нагрузки.
 * 
 * Для NC подключения :
 * -coil OFF -> Load On
 * -coil ON -> Load OFF
 * 
 * Для NO подключения
 * -coil OFF -> Load OFF
 * -coil ON -> Load ON
 */
class RelayChannel
{
    public:
    /**
     * @brief Создаёт логичисекий канал реле
     * @param normallyClosed true для NC, false для NO 
     */
    explicit RelayChannel(bool normallyClosed);
    /**
     * @brief Возвращает логическое состояние нагрузки
     * 
     * @param coilOn true если катушка реле включенна
     * @return true если нагрузка логически включенна
     * @return false если нагрузка логически выключенна
     */
    bool isLoadOn(bool coilOn) const;

    /**
     * @brief Вычисляет нужное состояние катушки для нужного состояния нагрузки
     * 
     * @param LoadOn true если нагрузка должна быть включенна
     * @return true если катушку нужно включить
     */
    bool getCoilForLoad(bool loadOn) const;

    private :
        bool _normallyClosed;
    
};
#endif
