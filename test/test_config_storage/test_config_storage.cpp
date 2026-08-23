#include<Arduino.h>
#include<unity.h>
#include"CoreTypes.h"
#include"ConfigStorage.h"

class FakeEepromDrive : public IEepromDriver
{
    public:
        uint8_t memory[64] = {0};
        uint8_t readByte(int address) override
        {
            return memory[address];
        }
        void writeByte(int address, uint8_t value) override
        {
            memory[address]=value;
        }
};
void test_load_should_return_fault_when_two_eeprom_mask_are_different()
{
    FakeEepromDrive eeprom;
    eeprom.writeByte(0,0x0A);
    eeprom.writeByte(1,0x0E);
    ConfigStorage storage(eeprom);
    ChannelConfigSnapshot config =storage.load();

    TEST_ASSERT_EQUAL_UINT8(0X00F, config.connectionMask);

    TEST_ASSERT_EQUAL_UINT8(
        static_cast <uint8_t>(MemoryStatus::Fault),
        static_cast <uint8_t>(config.memoryStatus)
    );
    TEST_ASSERT_EQUAL_UINT8(
        static_cast<uint8_t>(MemoryStatus::Fault),
        static_cast<uint8_t>(storage.getMemoryStatus())
    );
    
}
void test_void_should_write__connection_mask_to_both_eeprom_copies()
{
    FakeEepromDrive eeprom;
    ConfigStorage storage(eeprom);
    ChannelConfigSnapshot config;
    config.connectionMask=0x0B;
    config.memoryStatus=MemoryStatus::Ok;

    OperationStatus status = storage.Save(config);

    TEST_ASSERT_EQUAL_UINT8(
        static_cast<uint8_t>(OperationStatus::Ok),
        static_cast<uint8_t>(status)

    );
    TEST_ASSERT_EQUAL_UINT8(0X0B,eeprom.readByte(0));
    TEST_ASSERT_EQUAL_UINT8(0X0B,eeprom.readByte(1));

}
    void setup()
    {
        delay(2000);
        UNITY_BEGIN();
        
        RUN_TEST(test_load_should_return_fault_when_two_eeprom_mask_are_different);
        RUN_TEST(test_void_should_write__connection_mask_to_both_eeprom_copies);
        UNITY_END();
    }
    void loop()
    {

    }

