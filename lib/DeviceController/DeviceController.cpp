#include"DeviceController.h"
#include"RelayChannel.h"

DeviceStateSnapshot DeviceController::getStateSnapshot() const
{
 // _hardware.setCoil(1,false); // FORCED RED
  DeviceStateSnapshot snapshot = {};
  snapshot.channelCount = _channelCount;
  //snapshot.memoryStatus = MemoryStatus::Ok;
  
  snapshot.memoryStatus = (_storage != nullptr)
    ? _storage->getMemoryStatus()
    : MemoryStatus::Ok;

  for(uint8_t channelNumber =1; channelNumber <=_channelCount;channelNumber++)
  {
    const uint8_t bitIndex = channelNumber - 1;
    const bool normallyClosed = (_connectionMask & (1U << bitIndex)) !=0;
    const bool coilOn =_hardware.getCoil(channelNumber);

    RelayChannel channel(normallyClosed);

    snapshot.loadOnByChannel[channelNumber] = channel.isLoadOn(coilOn);
    snapshot.normallyClosedByChannel[channelNumber] = normallyClosed;
  }
  return snapshot;
}

DeviceController::DeviceController(
    IRelayHardware& hardware,
    uint8_t connectionMask,
    ConfigStorage* storage,
    uint8_t channelCount)
    : _hardware(hardware),
      _connectionMask(connectionMask),
      _storage(storage),
      _channelCount(channelCount <= 8 ? channelCount : 0)
{
}
  OperationStatus DeviceController::setLoadState(uint8_t channelNumber, bool loadOn)
  {
    if (channelNumber < 1 || channelNumber > _channelCount)
    {
      return OperationStatus::Erorre;
    }
    const uint8_t bitIndex = channelNumber -1;
    const bool normallyClosed = (_connectionMask & (1U<<bitIndex))!=0;
    RelayChannel channel(normallyClosed);
    const bool coilOn = channel.getCoilForLoad(loadOn);
    _hardware.setCoil(channelNumber,coilOn);
    return OperationStatus::Ok;  
  }
  
  OperationStatus DeviceController::setMode(uint8_t channelNumber,bool normallyClosed)
  {
    if(channelNumber < 1 || channelNumber >_channelCount)
    { 
      return OperationStatus::Erorre;
    }
    const uint8_t bitMask = static_cast<uint8_t>(1U<<(channelNumber -1));
    if(normallyClosed)
    {
      _connectionMask |= bitMask; // Установить бит NC 
    }
    else
    {
      _connectionMask &=static_cast<uint8_t>(~bitMask); //сбросить NO.
    }
    //запись в еепром
    if (_storage != nullptr)
{
    ChannelConfigSnapshot config = {};
    config.connectionMask = _connectionMask;
    config.memoryStatus = _storage->getMemoryStatus();

    return _storage->Save(config);
}
    return OperationStatus::Ok;  
  }
