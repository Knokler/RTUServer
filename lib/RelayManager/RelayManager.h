#ifndef RELAY_MANAGER_H
#define RELAY_MANAGER_H

#include<arduino.h>

/// @brief Все операции производимые с реле
class RelayManager
{
    public: 
        static const uint8_t RelayCount = 4;
        
        RelayManager (const uint8_t* relaysPins, bool activeLow);

        void begin();

        /// @brief Функция установки состояния отдельного устройства
        /// @param relayIndex номер реле
        /// @param deviceState Стутус устройства
        /// @return 
        bool setDeviceState(uint8_t relayIndex, bool deviceState);
        /// @brief Функция переключения состояния отдельного устройства
        /// @param relayIndex номер отдельного реле
        /// @return 
        bool toogleDeviceState(uint8_t relayIndex);
        /// @brief установает Устройства
        /// @param deviceState состояние реле
        void setAllDeviceState(bool deviceState);
        /// @brief получение статуса подключеного устройства
        /// @param relayIndex номер реле
        /// @return состояние реле
        bool getDeviceState(uint8_t relayIndex) const;
        /// @brief Получение статуса полярности катушки NC/NO
        /// @param relayIndex Номер отдельного реле
        /// @return логическое состояние вывода
        bool getCoilState(uint8_t relayIndex) const;
        /// @brief Установка типа подключения устройства к контакту
        /// @param relayIndex номер реле
        /// @param normallyClosed NC/NO
        /// @return 
        bool setContactMode(uint8_t relayIndex,bool normallyClosed);
        /// @brief Установка мода всех контактов  
        /// @param normallyClosed флаг NC true 
        void setAllContactMode(bool normallyClosed);
        /// @brief 
        /// @param relayIndex 
        /// @return 
        bool isNormallyClosed(uint8_t relayIndex) const;

        const char* getContactModeText(uint8_t relayIndex) const;
        uint8_t getInvertMask() const;
        unsigned long getSwitchCounter() const;
    
    private:
        uint8_t _relayPins[RelayCount];
        bool _activeLow;
        
        /// @brief true катуха включенна false выключенна
        bool _coilStates[RelayCount];
        /// @brief тип подключение нагрузки true=NC,false=NO
        bool _normallyClosed[RelayCount];

        unsigned long _switchCounter;

        bool isValidIndex(uint8_t relayIndex) const;
        
        /// @brief установка состояния конкретного реле
        /// @param relayIndex 
        /// @param deviceState 
        void writeHardware(uint8_t relayIndex, bool deviceState);
        
        /// @brief конвертер состояния реле в состояние устройства
        /// @param relayIndex номер реле
        /// @param coilState состояние реле
        /// @return Состояния устройства
        bool convertCoilStateToDeviceState(uint8_t relayIndex,bool coilState) const;
        
        /// @brief Конвертер состояния устройства в состояние реле
        /// @param relayIndex номер реле
        /// @param deviceState Состояние устройства
        /// @return Состояние устройства
        bool convertDeviceStateToCoilState(uint8_t relayIndex, bool deviceState) const;

        /// @brief Чтение стиля контактов из EEPROM
        void loadConfig();
        /// @brief Запись параметров состояния стиля контакта в EEPROM
        void saveConfig();
        /// @brief По умолчанию все каналы NC,потому что в твоей схеме это режим восстановления питания: катушка OFF = устройство включено.
        void setDefaultConfig();
        void applyInvertMask(uint8_t Mask);
};
#endif