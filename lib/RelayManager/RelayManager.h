#ifndef RELAY_MANAGER_H
#define RELAY_MANAGER_H

#include <Arduino.h>

/// @brief Все операции производимые с реле
class RelayManager
{
public:
    static const uint8_t RelayCount = 4;

    RelayManager(
        const uint8_t* relayPins,
        bool activeLow);

    void begin();
    ///@brief установка состояния отдельного реле
    ///@param relayIndex номер реле
    ///@param deviceState состояние реле ON/OFF true/false
    ///@return false не правельный индекс, true успех операции    
    bool setDeviceState(uint8_t relayIndex,bool deviceState);
    /// @brief переключение состояния реле
    /// @param relayIndex номер реле
    /// @return false не правельный индекс, true успех опреации
    bool toogleDeviceState(uint8_t relayIndex);
    /// @brief устьановка сразу всех устройств
    /// @param состояние устройства
    void setAllDeviceState(bool deviceState);
    /// @brief получение состояния устройства
    /// @param номер устройства
    /// @return текущее состояние устройства
    bool getDeviceState(uint8_t relayIndex) const;
    /// @brief получение состояния катушки реле
    /// @param номер реле
    /// @return состояние катушки
    bool getCoilState(uint8_t relayIndex) const;
    /// @brief установка типа контакта реле 
    /// @param номер реле
    /// @param  true/false NС/NO
    /// @return true/false успех/неправельный индекс
    bool setContactMode(uint8_t relayIndex,bool normallyClosed);
    /// @brief установка типа контакта всех устройств
    /// @param true/false NC/NO
    void setAllContactMode(bool normallyClosed);
    /// @brief гетер для масива NC
    /// @param номер реле
    /// @return true/false успех/неправельный индекс
    bool isNormallyClosed(uint8_t relayIndex) const;
    /// @brief преобразования битовой маски в текст
    /// @param индекс реле
    /// @return NC/NO ERR неправельный индекс
    const char* getContactModeText(uint8_t relayIndex) const;
    /// @brief получение маски инверсии
    /// @return битовая маска
    uint8_t getInvertMask() const;
    /// @brief получение количества исполненых переключений
    /// @return количество переключений
    unsigned long getSwitchCounter() const;

    /// @brief получение отладочной маски
    /// @return отладочная маска
    uint8_t getNormallyClosedMask() const;
    /// @brief получение тладочной маски катух
    /// @return маска катух
    uint8_t getCoilRawMask() const;
    /// @brief получение отладочной макски устройств
    /// @return маска устройств
    uint8_t getDeviceRawMask() const;
    
    unsigned int getImplementationSize() const;




private:
       
    uint8_t _relayPins[RelayCount];

    bool _activeLow;

    /// @brief true = устройство логически включено
    bool _deviceStates[RelayCount];

    /// @brief true = катушка реле включена
    bool _coilStates[RelayCount];

    /// @brief true = нагрузка подключена через NC, false = через NO
    bool _normallyClosed[RelayCount];

    unsigned long _switchCounter;

    bool isValidIndex(
        uint8_t relayIndex) const;

    void writeHardware(
        uint8_t relayIndex,
        bool coilState);

    bool convertCoilStateToDeviceState(
        uint8_t relayIndex,
        bool coilState) const;

    bool convertDeviceStateToCoilState(
        uint8_t relayIndex,
        bool deviceState) const;

    void loadConfig();

    void saveConfig();

    void setDefaultConfig();

    void applyInvertMask(
        uint8_t mask);
};

#endif