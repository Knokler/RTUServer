#ifndef COMMAND_PROCESSOR_H
#define COMMAND_PROCESSOR_H
#include<Arduino.h>
#include"CoreTypes.h"
#include "StateBuilder.h"

/**
 * @brief Интерфейс устройства, которым управляет CommandProcessor.
 *
 * CommandProcessor не должен напрямую знать про реле, пины, EEPROM
 * или DeviceController. Он только вызывает абстрактные действия.
 *
 * В тестах вместо настоящего устройства используется FakeCommandDevice.
 */
class ICommandDevice
{
    public:
        /** @brief Число доступных каналов; прежние устройства имеют 8 каналов. */
        virtual uint8_t getChannelCount() const { return 8; }
        /**
     * @brief Установить логическое состояние нагрузки на канале.
     *
     * Это именно логическое состояние нагрузки, а не состояние катушки реле.
     *
     * Для NC-канала:
     * - loadOn = true  может означать coil OFF;
     * - loadOn = false может означать coil ON.
     *
     * Для NO-канала:
     * - loadOn = true  может означать coil ON;
     * - loadOn = false может означать coil OFF.
     *
     * Конкретное преобразование loadOn -> coilOn выполняет устройство ниже
     * по архитектуре, не CommandProcessor.
     *
     * @param channelNumber Номер канала реле: 1..8.
     * @param loadOn true = нагрузка должна быть включена,
     *               false = нагрузка должна быть выключена.
     * @return OperationStatus::Ok если команда выполнена,
     *         OperationStatus::Error если команда не выполнена.
     */
        virtual OperationStatus setLoadState(uint8_t channelNumber,bool loadOn) = 0;
        /**
     * @brief Установить тип подключения нагрузки для канала.
     *
     * MODE Rn NC/NO меняет конфигурацию понимания канала.
     *
     * Важно:
     * - это не команда включения нагрузки;
     * - это не команда выключения нагрузки;
     * - это не прямое управление катушкой;
     * - это изменение конфигурации NC/NO.
     *
     * @param channelNumber Номер канала реле: 1..8.
     * @param normallyClosed true = канал подключён как NC,
     *                       false = канал подключён как NO.
     * @return OperationStatus::Ok если конфигурация изменена,
     *         OperationStatus::Error если конфигурация не изменена.
     */
        virtual OperationStatus setMode(uint8_t channelNumber, bool normallyClosed) = 0;
     /**
 * @brief Возвращает снимок текущего состояния устройства.
 *
 * Снимок содержит количество каналов, логические состояния
 * нагрузок, типы подключения NC/NO и статус памяти конфигурации.
 * Индексы каналов начинаются с 1; индекс 0 не используется.
 *
 * Получение снимка не должно переключать реле или изменять
 * конфигурацию устройства.
 *
 * @return Снимок состояния устройства, возвращаемый по значению.
 */ 
        virtual DeviceStateSnapshot getStateSnapshot() const=0; 
      };
    /**
 * @brief Выполняет уже распарсенные команды протокола.
 *
 * CommandProcessor не разбирает текстовые строки.
 * Он получает готовый CommandRequest от CommandParser.
 *
 * Его задача — выполнить команду и вернуть текстовый ответ протокола.
 *
 * Поддерживаемые действия:
 * - PING -> "PONG"
 * - GET STATE -> "STATE"
 * - SET Rn ON/OFF -> вызвать устройство
 * - SET ALL OFF -> выключить логическую нагрузку на всех каналах
 * - MODE Rn NC/NO -> изменить конфигурацию подключения канала
 * - неизвестная команда -> "ERR"
 */
    class CommandProcessor
{
    public: 
     /**
     * @brief Конструктор без устройства.
     *
     * Используется для команд, которым не нужно физическое устройство:
     * - PING;
     * - GET STATE;
     * - Unknow.
     *
     * Команды управления устройством при таком конструкторе должны вернуть "ERR",
     * потому что _device будет равен nullptr.
     */
        CommandProcessor();

    

    /**
     * @brief Выполнить команду и вернуть текстовый ответ протокола.
     *
     * На вход приходит уже готовый CommandRequest.
     * CommandProcessor не должен анализировать строки типа "SET R1 ON".
     *
     * @param request Распарсенная команда протокола.
     * @return Текстовый ответ:
     *         - "PONG"
     *         - "STATE"
     *         - "OK"
     *         - "ERR"
     */
        explicit CommandProcessor(ICommandDevice& device);
         /**
     * @brief Выполнить команду и вернуть текстовый ответ протокола.
     *
     * На вход приходит уже готовый CommandRequest.
     * CommandProcessor не должен анализировать строки типа "SET R1 ON".
     *
     * @param request Распарсенная команда протокола.
     * @return Текстовый ответ:
     *         - "PONG"
     *         - "STATE"
     *         - "OK"
     *         - "ERR"
     */
        const char* process(const CommandRequest& request) const;
    private:
    /**
     * @brief Указатель на устройство.
     *
     * Может быть nullptr, если CommandProcessor создан конструктором без устройства.
     *
     * Перед командами, которые требуют устройство, нужно проверять:
     *
     * @code
     * if (_device == nullptr)
     * {
     *     return "ERR";
     * }
     * @endcode
     */
        ICommandDevice* _device;
     /**
   * @brief Формирует ответ и хранит его во внутреннем буфере.
   *
   * Буфер изменяется при обработке GET STATE даже в const-методе process().
   */
      mutable StateBuilder _stateBuilder; 
         /**
     * @brief Безопасно установить логическое состояние нагрузки.
     *
     * Метод нужен как внутренняя защита от nullptr.
     *
     * Если устройство не передано, возвращает OperationStatus::Error.
     * Если устройство есть, вызывает:
     *
     * @code
     * _device->setLoadState(channelNumber, loadOn);
     * @endcode
     *
     * @param channelNumber Номер канала реле: 1..8.
     * @param loadOn true = нагрузка включена,
     *               false = нагрузка выключена.
     * @return OperationStatus::Ok или OperationStatus::Error.
     */
        OperationStatus setLoadStateSafe(uint8_t channelNumber,bool loadOn) const;
        /**
     * @brief Преобразовать OperationStatus в текстовый ответ протокола.
     *
     * Правило преобразования:
     * - OperationStatus::Ok -> "OK"
     * - любой другой статус -> "ERR"
     *
     * @param status Результат выполнения операции.
     * @return "OK" или "ERR".
     */
        const char* toResponse(OperationStatus status) const;
};

#endif
