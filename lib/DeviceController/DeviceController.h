#ifndef DEVICE_CONTROLLER_H
#define DEVICE_CONTROLLER_H

#include<Arduino.h>
#include"CoreTypes.h"
#include"ConfigStorage.h"
#include "CommandProcessor.h"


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
class DeviceController : public ICommandDevice
{
    public:
         /**
     * @brief Собрать снимок текущего состояния устройства.
     *
     * Возвращает логическое состояние нагрузки, а не состояние катушек.
     */
    DeviceStateSnapshot getStateSnapshot() const override;
    uint8_t getChannelCount() const override { return _channelCount; }

        /**
        * @brief Создаёт контроллер с необязательным хранилищем конфигурации.
        * @param hardware Драйвер реле.
        * @param connectionMask Начальная маска NC/NO.
        * @param storage Хранилище; nullptr — работа только в RAM.
        * @param channelCount Число физических каналов 1..8; по умолчанию 8.
        */
        DeviceController(IRelayHardware& hardware,uint8_t connectionMask,ConfigStorage* storage = nullptr,uint8_t channelCount = 8) ;
        /**
         * @brief Устанавливает логическое состояние нагрузки.
         * 
         * @param channelNumber Номер 1..8.
         * @param loadOn true если нагрузка должна быть включенна.
         * @return статус операции.
         */
        OperationStatus setLoadState(uint8_t channelNumber, bool loadOn) override;
        /**
        * @brief Изменяет тип подключения указанного канала без переключения реле.
        *
        * @param channelNumber Номер канала 1–8.
        * @param normallyClosed true — NC, false — NO.
        * @return Результат операции.
        */
        OperationStatus setMode(uint8_t channelNumber, bool normallyClosed) override;
        
        
    private:
        IRelayHardware& _hardware;
        uint8_t _connectionMask;
        ConfigStorage* _storage;
        uint8_t _channelCount;
};
#endif
