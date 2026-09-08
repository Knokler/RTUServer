#include<Arduino.h>
#include<unity.h>

#include"DeviceController.h"

class FakeRelayHardware : public IRelayHardware
{
    public:
        bool coilStates[8]={false};
        uint8_t writeCount = 0;
        uint8_t lastChannelNumber = 0;
        
        bool lastCoilOn = false;

        void setCoil(uint8_t channelNumber, bool coilOn) override
        {
            writeCount++;
            lastChannelNumber = channelNumber;
            lastCoilOn = coilOn;
            coilStates[channelNumber-1]=coilOn;
        }
        bool getCoil(uint8_t channelNumber) const override
        {
            return coilStates[channelNumber -1];
        }              
};
void test_get_state_snap_shot_report_nc_load_when_coil_is_off()
{
    FakeRelayHardware hardware;
    const uint8_t connectionmask = 0x01;//R1=NC
    DeviceController controller (hardware, connectionmask);
    hardware.setCoil(1,false); //coil OFF
    DeviceStateSnapshot snapshot = controller.getStateSnapshot();
    TEST_ASSERT_EQUAL_UINT8(8,snapshot.channelCount);
    TEST_ASSERT_TRUE(snapshot.normallyClosedByChannel[1]);
    TEST_ASSERT_TRUE(snapshot.loadOnByChannel[1]);
    TEST_ASSERT_EQUAL(MemoryStatus::Ok, snapshot.memoryStatus);
}
void test_cycle_8_channel()
{
    for(uint16_t maskValue = 0; maskValue<=0xFF; maskValue++)
    {
        const uint8_t mask = static_cast<uint8_t>(maskValue);

        for(uint8_t channelNumber =1 ; channelNumber <=8; channelNumber++)
        {
          for(uint8_t loadValue=0; loadValue <=1; loadValue++)
                {
                const bool loadOn = loadValue !=0;
        
                FakeRelayHardware hardware;
                DeviceController controller(hardware,mask);

                OperationStatus status = controller.setLoadState(channelNumber,loadOn);

                const uint8_t bitIndex = channelNumber -1;
                const bool normallyClosed = (mask&(1U << bitIndex)) !=0;

                bool expectedCoilOn;
                if (normallyClosed)
                {
                    expectedCoilOn = !loadOn;
                }
                else
                {
                    expectedCoilOn = loadOn;
                }
                char message[80];
                snprintf(
                message,
                sizeof(message),
                "mask=0x%02X channel=%u loadOn=%u",
                mask,
                channelNumber,
                loadValue
                );    
                TEST_ASSERT_EQUAL_UINT8_MESSAGE(
                    static_cast<uint8_t>(OperationStatus::Ok),
                    static_cast<uint8_t>(status),
                    message
                );
                TEST_ASSERT_EQUAL_UINT8_MESSAGE(
                    channelNumber,
                    hardware.lastChannelNumber,
                    message
                );
                TEST_ASSERT_EQUAL_UINT8_MESSAGE(
                    static_cast<uint8_t>(expectedCoilOn),
                    static_cast<uint8_t>(hardware.lastCoilOn),
                    message
                );
                TEST_ASSERT_EQUAL_UINT8_MESSAGE(
                    static_cast<uint8_t>(expectedCoilOn),
                    static_cast<uint8_t>(hardware.getCoil(channelNumber)),
                    message
                );
        };
    };
    }
}
void test_set_load_on_for_nc_channel_should_switch_coil_off()
{
    FakeRelayHardware hardware;

    DeviceController controller(hardware,0x0F);
    OperationStatus status = controller.setLoadState(1,true);

    TEST_ASSERT_EQUAL_UINT8(
        static_cast<uint8_t>(OperationStatus::Ok),
        static_cast<uint8_t>(status)
    );
    TEST_ASSERT_EQUAL_UINT8(1,hardware.writeCount);
    TEST_ASSERT_EQUAL_UINT8(1,hardware.lastChannelNumber);
    TEST_ASSERT_FALSE(hardware.lastCoilOn);
    TEST_ASSERT_FALSE(hardware.getCoil(1));
    
}
void setup()
{
    delay(2000);
    UNITY_BEGIN();
    RUN_TEST(test_set_load_on_for_nc_channel_should_switch_coil_off);
    RUN_TEST(test_cycle_8_channel);
    RUN_TEST(test_get_state_snap_shot_report_nc_load_when_coil_is_off);
    UNITY_END();
}
void loop()
{

}