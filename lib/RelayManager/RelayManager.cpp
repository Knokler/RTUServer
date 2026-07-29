#include <RelayManager.h>
#include <EEPROM.h>

namespace
{
    const int RelayConfigSignature1Address = 64;
    const int RelayConfigSignature2Address = 64;
    const int RelayInvertMaskAddress = 66;

    const uint8_t RelayConfigSignature1 = 0x64;
    const uint8_t RelayConfigSignature2 = 0x5A;
}
RelayManager::RelayManager(const uint8_t* relayPins, bool activeLow)
             
{
    for(uint8_t i = 0; i<RelayCount;i++)
    {
        _relayPins[i] = relayPins[i];
        _coilStates[i] = false;
        _normallyClosed[i] = false;
    }
}

void RelayManager::begin()
{
    loadConfig();
    
    for (uint8_t i=0; i < RelayCount; i++)
    {
     /* Вначале задаем безопасный уровень
     потом задаем пин как OUTPUT
     для ActiveLow это уменьшает риск короткого щелчка реле */

     digitalWrite (_relayPins[i], _activeLow ? HIGH : LOW);
    pinMode(_relayPins[i],OUTPUT);
    _coilStates[i]=false;
    writeHardware(i,false);
    }

}

/// @copydoc RelayManadger::SetDeviceState

bool RelayManager::setDeviceState(
        uint8_t relayIndex,
        bool deviceState)
        {
            if(!isValidIndex(relayIndex))
            {
                return false;
            }
            bool coilState = 
                 convertDeviceStateToCoilState( relayIndex, deviceState);
            bool wasChanged =
                 _coilStates[relayIndex] != coilState;
            
                 writeHardware(relayIndex,coilState); 
            if(wasChanged)
            {
                _switchCounter++;
            }
            return true;

        }

        bool RelayManager::toogleDeviceState(uint8_t relayIndex)
        {
            if(!isValidIndex(relayIndex))
            {
                return false;
            };

            bool currentDeviceState=getDeviceState(relayIndex);
            return setDeviceState(relayIndex,!currentDeviceState);
        }

        void RelayManager::setAllDeviceState(bool deviceState)
        {
            for(uint8_t i=0; i < RelayCount; i++ )
            {
                setDeviceState(i,deviceState);
            }
        }

        bool RelayManager::setContactMode(uint8_t relayIndex, bool normallyClosed)
        {
            if(!isValidIndex(relayIndex))
            {
                return false;
            }
            if(_normallyClosed[relayIndex]==normallyClosed)
            {    
                return true;
            }
            _normallyClosed[relayIndex]=normallyClosed;
            saveConfig();
            return true;
        }
        
        void RelayManager::setAllContactMode(bool normallyClosed)
        {
            bool wasChanged = false;
            for(uint8_t i=0;i<RelayCount;i++)
            {
                if (_normallyClosed != normallyClosed)
                {
                    _normallyClosed[i] = normallyClosed;
                    wasChanged = true ; 
                }
            }
            if(wasChanged)
            {
                saveConfig();
            }
        }
        void RelayManager::writeHardware(uint8_t relayIndex, bool coilState)
        {
            _coilStates[relayIndex] = coilState;
            bool pinLevel = _activeLow ? !coilState :  coilState;
            digitalWrite(_relayPins[relayIndex], pinLevel ? HIGH : LOW);
        }

        bool RelayManager::convertDeviceStateToCoilState(uint8_t relayIndex,bool deviceState) const
        {
            if(_normallyClosed[relayIndex])
            {
                return !deviceState;
            }
            return deviceState;
        }
        
        bool RelayManager::convertCoilStateToDeviceState(uint8_t relayIndex,bool coilState) const
        {
            if(_normallyClosed[relayIndex])
            {
                return !coilState;
            }
            return coilState;
        }

        void RelayManager::loadConfig()
        {
            uint8_t signature1 = EEPROM.read(RelayConfigSignature1Address);
            uint8_t signature2 = EEPROM.read(RelayConfigSignature2Address);
            if (signature1 != RelayConfigSignature1 || 
                signature2 != RelayConfigSignature2)
                {
                    setDefaultConfig();
                    saveConfig();
                    return;
                }
            uint8_t mask = EEPROM.read(RelayInvertMaskAddress);
            applyInvertMask(mask);    
        }
        void RelayManager::saveConfig()
        {
            EEPROM.update(RelayConfigSignature1Address,RelayConfigSignature1);
            EEPROM.update(RelayConfigSignature2Address,RelayConfigSignature2);
            EEPROM.update(RelayInvertMaskAddress,getInvertMask());
            delay(10);
        }
        
        void RelayManager::setDefaultConfig()
        {
            /*
            * По умолчанию все каналы NC,
            * потому что в твоей схеме это режим восстановления питания:
            * катушка OFF = устройство включено.
            */
           for(uint8_t i=0;i<RelayCount;i++)
           {
            _normallyClosed[i] = true;
           }

        }
        void RelayManager::applyInvertMask(uint8_t mask)
        {
            for(uint8_t i=0; i<RelayCount; i++)
            {
                _normallyClosed[i] = (mask & (1<<i)) != 0; 
            }
        }
        //------------------------------------------------------------------------
        // По своей сути функции сетеры
        
        const char* RelayManager::getContactModeText(uint8_t relayIndex) const
        {
            if(!isValidIndex(relayIndex))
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
            for(uint8_t i; i <RelayCount;i++)
            {
                if(_normallyClosed[i])
                {
                      mask |=(1<<i);
                }
            }
            return mask;

        }
        unsigned long RelayManager::getSwitchCounter() const
        {
            return _switchCounter;
        }

        
        bool RelayManager::isNormallyClosed(uint8_t relayIndex) const
        {
            if(!isValidIndex(relayIndex))
            {
                return false;
            }
            return _normallyClosed[relayIndex];
        }
        bool RelayManager::getCoilState(uint8_t relayIndex) const
        {
            if(!isValidIndex(relayIndex))
            {
                return false;
            }
            return _coilStates[relayIndex];
        }

        bool RelayManager::getDeviceState(uint8_t relayIndex) const
        {
            if(!isValidIndex(relayIndex))
            {    
                return false;
            }
            return _coilStates[relayIndex];
        }
        bool RelayManager::isValidIndex(uint8_t relayIndex) const
        {
            if(relayIndex < RelayManager::RelayCount)
            return true;
        }
        
        