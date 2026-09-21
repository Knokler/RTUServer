#include "ArduinoEepromDriver.h"
#include <EEPROM.h>

uint8_t ArduinoEepromDriver::readByte (int address)
{
    return EEPROM.read(address);
}

void ArduinoEepromDriver::writeByte(int address, uint8_t value)
{
    EEPROM.update(address,value);
}