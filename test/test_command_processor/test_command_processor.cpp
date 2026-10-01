#include<Arduino.h>
#include<unity.h>
#include<CommandProcessor.h>
class FakeCommandDevice: public ICommandDevice
{
    public :
        //Это подготовка fake-устройства: тест задаёт снимок, устройство его возвращает.
        DeviceStateSnapshot snapshot = {};
        DeviceStateSnapshot getStateSnapshot() const override
        {
            return snapshot;
        }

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
void test_processor_get_state_reports_load_on()
{
    FakeCommandDevice device;
    device.snapshot.channelCount = 1;
    device.snapshot.loadOnByChannel[1] = true;

    CommandProcessor processor(device);
    CommandRequest request = {};
    request.type = CommandType::GetState;\

    TEST_ASSERT_EQUAL_STRING ("STATE R1=ON", processor.process(request));
}
/**
 * @brief Проверяет ответ GET STATE для выключенной нагрузки R1.
 */
void test_processor_get_state_reports_load_off()
{
    FakeCommandDevice device;
    device.snapshot.channelCount = 1;
    device.snapshot.loadOnByChannel[1] = false;

    CommandProcessor processor(device);

    CommandRequest request = {};
    request.type = CommandType::GetState;

    TEST_ASSERT_EQUAL_STRING("STATE R1=OFF", processor.process(request));
}
void test_processor_get_state_refreches_response()
{
    FakeCommandDevice device;
    device.snapshot.channelCount = 1;

    CommandProcessor processor(device);
    CommandRequest request = {};
    request.type = CommandType::GetState;

    const bool states[] = {true,false,true};
    const char* expected[] = {
        "STATE R1=ON",
        "STATE R1=OFF",
        "STATE R1=ON"
    };

    for(uint8_t step=0; step < 3; step++)
    {
        device.snapshot.loadOnByChannel[1] = states[step];

        TEST_ASSERT_EQUAL_STRING(
            expected[step],
            processor.process(request)
        );
    }
}
void test_processor_get_state_reports_eight_channels()
{
    FakeCommandDevice device;
    device.snapshot.channelCount = 8;

    for(uint8_t channel = 1; channel <=8; channel++)
    {
        device.snapshot.loadOnByChannel[channel]=(channel % 2 ) !=0;
    }
    CommandProcessor processor(device);
    CommandRequest request = {};
    request.type = CommandType::GetState;
    
    TEST_ASSERT_EQUAL_STRING(
        "STATE R1=ON R2=OFF R3=ON R4=OFF R5=ON R6=OFF R7=ON R8=OFF",
        processor.process(request)
    );

}
/**
 * @brief Проверяет чтение типов подключения всех восьми каналов.
 *
 * GET CONFIG должен возвращать NC/NO из снимка устройства,
 * не вызывая изменение режима или переключение нагрузки.
 */
void test_processor_get_config_reports_eight_channels()
{
    FakeCommandDevice device;
    device.snapshot.channelCount = 8;

    for (uint8_t channel = 1; channel <= 8; channel++)
    {
        device.snapshot.normallyClosedByChannel[channel] =
            (channel % 2) != 0;
    }

    CommandProcessor processor(device);

    CommandRequest request = {};
    request.type = CommandType::GetConfig;

    TEST_ASSERT_EQUAL_STRING(
        "CONFIG R1=NC R2=NO R3=NC R4=NO R5=NC R6=NO R7=NC R8=NO",
        processor.process(request)
    );

    TEST_ASSERT_FALSE(device.wasSetModeCalled);
    TEST_ASSERT_FALSE(device.wasSetLoadStateCalled);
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
    RUN_TEST(test_processor_get_state_reports_load_on);
    RUN_TEST(test_processor_get_state_reports_load_off);
    RUN_TEST(test_processor_get_state_refreches_response);
    RUN_TEST(test_processor_get_state_reports_eight_channels);
    RUN_TEST(test_processor_get_config_reports_eight_channels);
    
    
    UNITY_END();
}
void loop()
{
    
}