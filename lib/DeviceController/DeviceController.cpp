#include"DeviceController.h"
#include"RelayChannel.h"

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