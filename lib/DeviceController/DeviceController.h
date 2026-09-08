#ifndef DEVICE_CONTROLLER_H
#define DEVICE_CONTROLLER_H

#include<Arduino.h>
#include"CoreTypes.h"


/**
 * @brief Абстрактный драйвер фековых реле
 * 
 */
class IRelayHardware
{
    public: 
        /**
         * @brief Устанавливает состояние катушки реле.
         * 
         * @param channelNumber Номер канала 1..4.
         * @param coilOn  true если катушку нужно включить.
         */
        virtual void setCoil(uint8_t channelNumber, bool coilOn) = 0;
        /**
         * @brief Возращает текущее состояние катушки реле.
         * 
         * @param channelNumber Номер канала 1..4
         * @return true если катушка включенна
         */
        virtual bool getCoil(uint8_t channelNumber) const=0;
};
class DeviceController
{
    public:
         /**
     * @brief Собрать снимок текущего состояния устройства.
     *
     * Возвращает логическое состояние нагрузки, а не состояние катушек.
     */
    DeviceStateSnapshot getStateSnapshot() const;

        /**
         * @brief Создает контроллер устройства.
         * 
         * @param hardware Драйвер апаратных реле.
         * @param connectionMask Маска NC/NO из ConfigStorage.
         */
        DeviceController(IRelayHardware& hardware, uint8_t connectionMask);
        /**
         * @brief Устанавливает логическое состояние нагрузки.
         * 
         * @param channelNumber Номер 1..4.
         * @param loadOn true если нагрузка должна быть включенна.
         * @return статус операции.
         */
        OperationStatus setLoadState(uint8_t channelNumber, bool loadOn);
    private:
        IRelayHardware& _hardware;
        uint8_t _connectionMask;    
};
#endif