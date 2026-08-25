#include<Arduino.h>
#include<unity.h>
#include<CommandProcessor.h>
class FakeCommandDevice: public ICommandDevice
{
    public :
        bool wasSetLoadStateCalled = false;
        uint8_t lastChannelNumber = 0;
        bool lastLoadOn = false;
        uint8_t setLoadStateCallCount = 0;
        bool channelWasCalled[9] = {false};
        bool loadOnByChannel[9] = {false};
        bool wasSetModeCalled = false;
        uint8_t lasteModeChannelNumber = 0;
        bool lastNormallyClosed = false;
        
        OperationStatus setMode(uint8_t channelNumber,bool normallyClosed) override
        {
            wasSetModeCalled = true;
            lasteModeChannelNumber = channelNumber;
            lastNormallyClosed = normallyClosed;
            return OperationStatus::Ok;
        }
        OperationStatus setLoadState(uint8_t channelNumber, bool loadOn) override
        {
            wasSetLoadStateCalled = true;
            lastChannelNumber = channelNumber;
            lastLoadOn = loadOn;
            setLoadStateCallCount++;
            if(channelNumber<=8)
            {
                channelWasCalled[channelNumber] = true;
                loadOnByChannel[channelNumber] = loadOn;
            }
            return OperationStatus::Ok;

        }
};
void test_processor_command_set_mode()
{
    //MODE R1 NC:
    //CommandProcessor должен передать комманду устройству через setMode
    FakeCommandDevice device;
    CommandProcessor processor(device);

    CommandRequest request;
    request.type = CommandType::SetMode;
    request.channelNumber = 1;
    request.loadOn = false; //Для setMode не используеться
    request.normallyClosed = true; //true=NC

    const char* response = processor.process(request);

    TEST_ASSERT_TRUE(device.wasSetModeCalled);
    TEST_ASSERT_EQUAL_UINT8(1,device.lasteModeChannelNumber);
    TEST_ASSERT_TRUE(device.lastNormallyClosed);
    TEST_ASSERT_EQUAL_STRING("OK",response);
}
void test_processor_command_set_all_off_command()
{
    FakeCommandDevice device;
    CommandProcessor processor(device);
    CommandRequest request;
    request.type = CommandType::SetAllOff;
    request.channelNumber = 0;
    request.loadOn = false;
    request.normallyClosed =false;
    const char* response = processor.process(request);

    TEST_ASSERT_EQUAL_UINT8(8,device.setLoadStateCallCount);
    for(uint8_t channelNumber = 1; channelNumber<=8;channelNumber++)
    {
        TEST_ASSERT_TRUE(device.channelWasCalled[channelNumber]);
        TEST_ASSERT_FALSE(device.loadOnByChannel[channelNumber]);
    }
    TEST_ASSERT_EQUAL_STRING("OK",response);
}
void test_processor_command_set_load_state()
{
    FakeCommandDevice device;
    CommandProcessor processor(device);

    CommandRequest request;
    request.type = CommandType::SetLoadState;
    request.channelNumber =1;
    request.loadOn = true;
    request.normallyClosed =false;

    const char* response = processor.process(request);

    TEST_ASSERT_TRUE(device.wasSetLoadStateCalled);
    TEST_ASSERT_EQUAL_UINT8(1,device.lastChannelNumber);
    TEST_ASSERT_TRUE(device.lastLoadOn);
    TEST_ASSERT_EQUAL_STRING("OK",response);

}
void test_processor_command_get_state()
{
    CommandProcessor processor;
    CommandRequest request;
    request.type=CommandType::GetState;
    request.channelNumber = 0;
    request.loadOn = false;
    request.normallyClosed = false;

    const char* response = processor.process(request);
    TEST_ASSERT_EQUAL_STRING("STATE",response);
}

void test_processor_command_err_command()
{
    CommandProcessor processor;
    CommandRequest request;
    request.type=CommandType::Unknow;
    request.channelNumber = 0;
    request.loadOn = false;
    request.normallyClosed = false;

    const char* response = processor.process(request);
    TEST_ASSERT_EQUAL_STRING("ERR",response);
}
void test_processor_command_ping()
{
    CommandProcessor processor;
    CommandRequest request;
    request.type = CommandType::Ping;
    request.channelNumber = 0;
    request.normallyClosed = false;
    request.loadOn = false;

    const char* response = processor.process(request);
    TEST_ASSERT_EQUAL_STRING("PONG",response);
}
void setup()
{
    delay(2000);
    UNITY_BEGIN();
    RUN_TEST(test_processor_command_ping);
    RUN_TEST(test_processor_command_get_state);
    RUN_TEST(test_processor_command_set_load_state);
    RUN_TEST(test_processor_command_err_command);
    RUN_TEST(test_processor_command_set_all_off_command);
    RUN_TEST(test_processor_command_set_mode);
    
    UNITY_END();
}
void loop()
{
    
}