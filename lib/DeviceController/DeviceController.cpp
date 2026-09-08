#include"DeviceController.h"
#include"RelayChannel.h"

DeviceStateSnapshot DeviceController::getStateSnapshot() const
{
  DeviceStateSnapshot snapshot;
  snapshot.channelCount =8;
  snapshot.memoryStatus = MemoryStatus::Ok;
  for(uint8_t channelNumber =1; channelNumber <=8;channelNumber++)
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

DeviceController::DeviceController(IRelayHardware& hardware, uint8_t connectionMask)
: _hardware(hardware),
  _connectionMask(connectionMask)
  {

  }
  OperationStatus DeviceController::setLoadState(uint8_t channelNumber, bool loadOn)
  {
    const uint8_t bitIndex = channelNumber -1;
    const bool normallyClosed = (_connectionMask & (1U<<bitIndex))!=0;
    RelayChannel channel(normallyClosed);
    const bool coilOn = channel.getCoilForLoad(loadOn);
    _hardware.setCoil(channelNumber,coilOn);
    return OperationStatus::Ok;  
  }