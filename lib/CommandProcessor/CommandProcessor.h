#ifndef COMMAND_PROCESSOR_H
#define COMMAND_PROCESSOR_H
#include<Arduino.h>
#include"CoreTypes.h"

class ICommandDevice
{
    public:
        /// @brief Интерфейс для подключения устройств
        /// @param channelNumber Номер канала
        /// @param loadOn 
        /// @return 
        virtual OperationStatus setLoadState(uint8_t channelNumber,bool loadOn) =0;
};
class CommandProcessor
{
    public: 
        CommandProcessor();
        explicit CommandProcessor(ICommandDevice& device);
        const char* process(const CommandRequest& request) const;
    private:
        ICommandDevice* _device;
        OperationStatus setLoadStateSafe(uint8_t channelNumber,bool loadOn) const;
        const char* toResponse(OperationStatus status) const;
};

#endif