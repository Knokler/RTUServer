#include <RelayManager.h>
#include <EEPROM.h>

namespace
{
    const int RelayConfigSignature1Address = 64;
    const int RelayConfigSignature2Address = 65;
    const int RelayInvertMaskAddress = 66;

    const uint8_t RelayConfigSignature1 = 0x64;
    const uint8_t RelayConfigSignature2 = 0x5A;
}

RelayManager::RelayManager(
    const uint8_t* relayPins,
    bool activeLow)
    : _activeLow(activeLow),
      _switchCounter(0)
{
    for (uint8_t i = 0; i < RelayCount; i++)
    {
        _relayPins[i] = relayPins[i];

        _deviceStates[i] = false;
        _coilStates[i] = false;

        _normallyClosed[i] = true;
    }
}

void RelayManager::begin()
{
    loadConfig();

    for (uint8_t i = 0; i < RelayCount; i++)
    {
        /*
         * Сначала задаем безопасный уровень.
         * Для active LOW: HIGH = катушка выключена.
         */
        digitalWrite(
            _relayPins[i],
            _activeLow ? HIGH : LOW);

        pinMode(
            _relayPins[i],
            OUTPUT);

        /*
         * На старте катушки выключены.
         * Для NC это значит устройство ON.
         * Для NO это значит устройство OFF.
         */
        _coilStates[i] = false;

        _deviceStates[i] =
            convertCoilStateToDeviceState(
                i,
                _coilStates[i]);

        writeHardware(
            i,
            _coilStates[i]);
    }
}

bool RelayManager::setDeviceState(
    uint8_t relayIndex,
    bool deviceState)
{
    if (!isValidIndex(relayIndex))
    {
        return false;
    }

    bool coilState =
        convertDeviceStateToCoilState(
            relayIndex,
            deviceState);

    bool wasChanged =
        _coilStates[relayIndex] != coilState;

    _deviceStates[relayIndex] =
        deviceState;

    writeHardware(
        relayIndex,
        coilState);

    if (wasChanged)
    {
        _switchCounter++;
    }

    return true;
}

bool RelayManager::toogleDeviceState(
    uint8_t relayIndex)
{
    if (!isValidIndex(relayIndex))
    {
        return false;
    }

    return setDeviceState(
        relayIndex,
        !_deviceStates[relayIndex]);
}

void RelayManager::setAllDeviceState(
    bool deviceState)
{
    for (uint8_t i = 0; i < RelayCount; i++)
    {
        setDeviceState(
            i,
            deviceState);
    }
}

bool RelayManager::setContactMode(
    uint8_t relayIndex,
    bool normallyClosed)
{
    if (!isValidIndex(relayIndex))
    {
        return false;
    }

    bool oldDeviceState =
        _deviceStates[relayIndex];

    if (_normallyClosed[relayIndex] == normallyClosed)
    {
        return true;
    }

    _normallyClosed[relayIndex] =
        normallyClosed;

    saveConfig();

    setDeviceState(
        relayIndex,
        oldDeviceState);

    return true;
}

void RelayManager::setAllContactMode(
    bool normallyClosed)
{
    bool oldDeviceStates[RelayCount];

    for (uint8_t i = 0; i < RelayCount; i++)
    {
        oldDeviceStates[i] =
            _deviceStates[i];
    }

    bool wasChanged = false;

    for (uint8_t i = 0; i < RelayCount; i++)
    {
        if (_normallyClosed[i] != normallyClosed)
        {
            _normallyClosed[i] =
                normallyClosed;

            wasChanged =
                true;
        }
    }

    if (wasChanged)
    {
        saveConfig();

        for (uint8_t i = 0; i < RelayCount; i++)
        {
            setDeviceState(
                i,
                oldDeviceStates[i]);
        }
    }
}

void RelayManager::writeHardware(
    uint8_t relayIndex,
    bool coilState)
{
    if (!isValidIndex(relayIndex))
    {
        return;
    }

    _coilStates[relayIndex] =
        coilState;

    bool pinLevel =
        _activeLow
            ? !coilState
            : coilState;

    digitalWrite(
        _relayPins[relayIndex],
        pinLevel ? HIGH : LOW);
}

bool RelayManager::convertDeviceStateToCoilState(
    uint8_t relayIndex,
    bool deviceState) const
{
    if (_normallyClosed[relayIndex])
    {
        return !deviceState;
    }

    return deviceState;
}

bool RelayManager::convertCoilStateToDeviceState(
    uint8_t relayIndex,
    bool coilState) const
{
    if (_normallyClosed[relayIndex])
    {
        return !coilState;
    }

    return coilState;
}

void RelayManager::loadConfig()
{
    uint8_t signature1 =
        EEPROM.read(RelayConfigSignature1Address);

    uint8_t signature2 =
        EEPROM.read(RelayConfigSignature2Address);

    if (signature1 != RelayConfigSignature1 ||
        signature2 != RelayConfigSignature2)
    {
        setDefaultConfig();
        saveConfig();

        return;
    }

    uint8_t mask =
        EEPROM.read(RelayInvertMaskAddress);
    mask = mask;
    applyInvertMask(mask);
}

void RelayManager::saveConfig()
{
    EEPROM.update(
        RelayConfigSignature1Address,
        RelayConfigSignature1);

    EEPROM.update(
        RelayConfigSignature2Address,
        RelayConfigSignature2);

    EEPROM.update(
        RelayInvertMaskAddress,
        getInvertMask());

    delay(10);
}

void RelayManager::setDefaultConfig()
{
    /*
     * По умолчанию все каналы NC.
     * Это твой режим восстановления питания:
     * катушка OFF = устройство включено.
     */
    for (uint8_t i = 0; i < RelayCount; i++)
    {
        _normallyClosed[i] =
            true;
    }
}

void RelayManager::applyInvertMask(
    uint8_t mask)
{
    for (uint8_t i = 0; i < RelayCount; i++)
    {
        _normallyClosed[i] =
            (mask & (1 << i)) != 0;
    }
}

const char* RelayManager::getContactModeText(
    uint8_t relayIndex) const
{
    if (!isValidIndex(relayIndex))
    {
        return "ERR";
    }

    return _normallyClosed[relayIndex]
        ? "NC"
        : "NO";
}

uint8_t RelayManager::getInvertMask() const
{
    
    uint8_t mask = 0;

    for (uint8_t i = 0; i < RelayCount; i++)
    {
        if (_normallyClosed[i])
        {
            mask |=
                (1 << i);
        }
    }

    return mask;
    
   //return 0x0F;
}

unsigned long RelayManager::getSwitchCounter() const
{
    return 777;
    //return _switchCounter;
}

bool RelayManager::isNormallyClosed(
    uint8_t relayIndex) const
{
    if (!isValidIndex(relayIndex))
    {
        return false;
    }

    return _normallyClosed[relayIndex];
}

bool RelayManager::getCoilState(
    uint8_t relayIndex) const
{
    if (!isValidIndex(relayIndex))
    {
        return false;
    }

    return _coilStates[relayIndex];
}

bool RelayManager::getDeviceState(
    uint8_t relayIndex) const
{
    if (!isValidIndex(relayIndex))
    {
        return false;
    }

    return _deviceStates[relayIndex];
}

bool RelayManager::isValidIndex(
    uint8_t relayIndex) const
{
    return relayIndex < RelayCount;
}
//--------------------------------------------------------------------------
uint8_t RelayManager::getNormallyClosedMask() const
{
    uint8_t mask = 0;
    if(_normallyClosed[0])
    {
        mask |= 0x01;
    }
    if(_normallyClosed[1])
    {
        mask |= 0x02;
    }
    if(_normallyClosed[2])
    {
        mask |= 0x04;
    }
    if(_normallyClosed[3])
    {
        mask|= 0x08;
    }
    return mask;
}

uint8_t RelayManager::getCoilRawMask() const {
uint8_t mask = 0;
    if(_coilStates[0])
    {
        mask |= 0x01;
    }
    if(_coilStates[1])
    {
        mask |= 0x02;
    }
    if(_coilStates[2])
    {
        mask |= 0x04;
    }
    if(_coilStates[3])
    {
        mask|= 0x08;
    }
    return mask;
}

uint8_t RelayManager::getDeviceRawMask() const
{
    uint8_t mask = 0;
    if(_deviceStates[0])
    {
        mask |= 0x01;
    }
    if(_deviceStates[1])
    {
        mask |= 0x02;
    }
    if(_deviceStates[2])
    {
        mask |= 0x04;
    }
    if(_deviceStates[3])
    {
        mask|= 0x08;
    }
    return mask;

}
unsigned int RelayManager::getImplementationSize() const
{
    return sizeof(RelayManager);
}
