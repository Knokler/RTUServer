#include"CommandProcessor.h"

CommandProcessor::CommandProcessor() :_device(nullptr)
{
}
CommandProcessor::CommandProcessor(ICommandDevice& device) : _device(&device)
{

}

OperationStatus CommandProcessor::setLoadStateSafe(uint8_t channelNumber,bool loadOn) const
{
    if(_device == nullptr)
    {
        return OperationStatus::Erorre;
    }
    return _device->setLoadState(channelNumber,loadOn);
}
const char* CommandProcessor::toResponse(OperationStatus status)const
{
    return (status == OperationStatus::Ok) ? "OK":"ERR";
}

const char* CommandProcessor::process(const CommandRequest& request) const
{
    switch(request.type)
    {
        case CommandType::Ping:
            return "PONG";
        case CommandType::GetState:
        {
            if (_device == nullptr)
                {
                    return "STATE";
                }

            const DeviceStateSnapshot snapshot = _device->getStateSnapshot();
            //FORCED RED    
            //DeviceStateSnapshot snapshot = _device->getStateSnapshot();
            //snapshot.channelCount = 1; 
            
            return _stateBuilder.build(snapshot);
            // return "STATE R1=ON";//FORCED RED        
        }
        case CommandType::GetConfig:
        {
            if (_device == nullptr)
            {
                return "ERR";
            }

        const DeviceStateSnapshot snapshot =
            _device->getStateSnapshot();

        return _stateBuilder.buildConfig(snapshot);
}
        case CommandType::SetLoadState:
        {
            if(_device==nullptr)
            return "ERR";
            OperationStatus status = _device->setLoadState(
                request.channelNumber,
                request.loadOn
            );
            return (status == OperationStatus::Ok) ? "OK" : "ERR";
        }
        case CommandType::SetAllOff:
        {
            if(_device==nullptr)
            {
                return "ERR";
            }
            const uint8_t channelCount = _device->getChannelCount();
            if (channelCount == 0 || channelCount > 8)
            {
                return "ERR";
            }
            for(uint8_t channelNumber = 1;channelNumber <=channelCount;channelNumber++)
            {
                OperationStatus status = _device->setLoadState(
                    channelNumber,
                    false
                );
                if(status != OperationStatus::Ok    )
                {
                    return "ERR";
                }
            }
            return "OK";
        }
        case CommandType::SetMode:
        {
            if(_device==nullptr)
                return "ERR";
            OperationStatus status = _device->setMode(
                request.channelNumber,
                request.normallyClosed
            );
            return (status == OperationStatus::Ok) ? "OK":"ERR";

        }
        case CommandType::Unknow:
            return "ERR";
        default:
            return "ERR";               
    }
    
}


