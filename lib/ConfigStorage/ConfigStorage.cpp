#include <ConfigStorage.h>
namespace 
{
    const int ConnectionMaskCopyAAddress = 0;
    const int ConnectionMaskCopyBAddress = 1;
    const uint8_t SafeConnectionMask = 0xFF; // все 8 каналов NC
    
}

OperationStatus ConfigStorage::Save(const ChannelConfigSnapshot& config)
{
    //Forced GREEN
    _eeprom.writeByte(ConnectionMaskCopyAAddress,config.connectionMask);
    _eeprom.writeByte(ConnectionMaskCopyBAddress,config.connectionMask);
    return OperationStatus::Ok;
}

ConfigStorage::ConfigStorage(IEepromDriver& eeprom)
    : _eeprom(eeprom),
    _memoryStatus(MemoryStatus::Fault)
    {
    }

ChannelConfigSnapshot ConfigStorage::load()
{
    const uint8_t copyA = _eeprom.readByte(0);
    const uint8_t copyB = _eeprom.readByte(1);

    ChannelConfigSnapshot snapshot;
    if(copyA==copyB)
    {
        snapshot.connectionMask=copyA;
        snapshot.memoryStatus=MemoryStatus::Ok;
    }
    else
    {
        snapshot.connectionMask=SafeConnectionMask;
        snapshot.memoryStatus=MemoryStatus::Fault;
    }
    _memoryStatus=snapshot.memoryStatus;
    return snapshot;
    
}
MemoryStatus ConfigStorage::getMemoryStatus() const
{
    return _memoryStatus;
}


