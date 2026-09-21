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
/** @brief Подменяет две ячейки EEPROM для проверки сохранения маски. */
class FakeModeEeprom : public IEepromDriver
{
public:
    uint8_t memory[2] = {};

    uint8_t readByte(int address) override
    {
        return memory[address];
    }

    void writeByte(int address, uint8_t value) override
    {
        memory[address] = value;
    }
};
void test_get_state_snapshot_reports_no_load_on_when_coil_is_on()
{
    FakeRelayHardware hardware;

    const uint8_t connectionMask = 0x00; // R1 = NO
    DeviceController controller(hardware, connectionMask);

    hardware.setCoil(1, true);

    DeviceStateSnapshot snapshot = controller.getStateSnapshot();

    TEST_ASSERT_FALSE(snapshot.normallyClosedByChannel[1]);
    TEST_ASSERT_TRUE(snapshot.loadOnByChannel[1]);
}
void test_get_state_snapshot_report_nc_load_off_when_coil_is_on()
{
    FakeRelayHardware hardware;
    const uint8_t connectionmask = 0x01;
    DeviceController controller(hardware,connectionmask);
    hardware.setCoil(1,true);
    DeviceStateSnapshot snapshot = controller.getStateSnapshot();

    TEST_ASSERT_TRUE(snapshot.normallyClosedByChannel[1]);
    TEST_ASSERT_FALSE(snapshot.loadOnByChannel[1]);
}
void test_get_state_snapshot_report_no_load_off_when_coil_is_off()
{
    FakeRelayHardware hardware;
    const uint8_t connectionmask = 0x00;// R1=NC
    DeviceController controller(hardware, connectionmask);
    hardware.setCoil(1,false);
    DeviceStateSnapshot snapshot = controller.getStateSnapshot();

    TEST_ASSERT_EQUAL_UINT8(8, snapshot.channelCount);
    TEST_ASSERT_FALSE(snapshot.normallyClosedByChannel[1]);
    TEST_ASSERT_FALSE(snapshot.loadOnByChannel[1]);
}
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
    };
}

void test_get_state_snapshot_for_all_channels()
{
    const uint8_t masks[] = {0x00, 0xFF};

    for (uint8_t modeIndex = 0; modeIndex < 2; modeIndex++)
    {
        const bool expectedNc = modeIndex == 1;

        FakeRelayHardware hardware;
        DeviceController controller(hardware, masks[modeIndex]);

        for (uint8_t channelNumber = 1; channelNumber <= 8; channelNumber++)
        {
            for (uint8_t coilValue = 0; coilValue <= 1; coilValue++)
            {
                const bool coilOn = coilValue != 0;
                hardware.setCoil(channelNumber, coilOn);

                DeviceStateSnapshot snapshot =
                    controller.getStateSnapshot();

                const bool expectedLoadOn =
                    expectedNc ? !coilOn : coilOn;

                char message[64];
                snprintf(
                    message,
                    sizeof(message),
                    "channel=%u NC=%u coil=%u",
                    static_cast<unsigned int>(channelNumber),
                    static_cast<unsigned int>(expectedNc),
                    static_cast<unsigned int>(coilValue)
                );

                TEST_ASSERT_EQUAL_UINT8_MESSAGE(
                    8, snapshot.channelCount, message
                );

                TEST_ASSERT_EQUAL_UINT8_MESSAGE(
                    expectedNc,
                    snapshot.normallyClosedByChannel[channelNumber],
                    message
                );

                TEST_ASSERT_EQUAL_UINT8_MESSAGE(
                    expectedLoadOn,
                    snapshot.loadOnByChannel[channelNumber],
                    message
                );

                // Возвращаем канал в исходное состояние.
                hardware.setCoil(channelNumber, false);
            }
        }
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
void test_get_state_snapshot_does_not_write_to_hardware()
{
    FakeRelayHardware hardware;
    DeviceController controller(hardware, 0x01);
    hardware.setCoil(1,true);
    const uint8_t writesBefore = hardware.writeCount;
    
    controller.getStateSnapshot();

    TEST_ASSERT_EQUAL_UINT8(writesBefore, hardware.writeCount);
    TEST_ASSERT_TRUE(hardware.getCoil(1));
}
/**
 * @brief Проверяет изменения R1 c NO на NC без записи в оборудывание
 * 
 */
void test_set_mode_changes_no_to_nc_without_switching_coil()
{
    FakeRelayHardware hardware;
    DeviceController controller(hardware,0x00);

    hardware.setCoil(1,true);
    const uint8_t writeBefore = hardware.writeCount;

    OperationStatus status = controller.setMode(1,true);
    DeviceStateSnapshot snapshot = controller.getStateSnapshot();
    
    TEST_ASSERT_EQUAL_UINT8(
        static_cast<uint8_t>(OperationStatus::Ok),
        static_cast<uint8_t>(status)
    );
    TEST_ASSERT_TRUE(snapshot.normallyClosedByChannel[1]);
    TEST_ASSERT_FALSE(snapshot.loadOnByChannel[1]);
    TEST_ASSERT_EQUAL_UINT8(writeBefore,hardware.writeCount);
    TEST_ASSERT_TRUE(hardware.getCoil(1));


}
/**
 * @brief Проверяет изменение R1 с NC на NO без записи в оборудование.
 */
void test_set_mode_changes_nc_to_no_without_switching_coil()
{
    FakeRelayHardware hardware;
    DeviceController controller(hardware,0x01);

    hardware.setCoil(1,true);
    const uint8_t writeBefore = hardware.writeCount;

    OperationStatus status =controller.setMode(1,false);
    DeviceStateSnapshot snapshot = controller.getStateSnapshot();

    TEST_ASSERT_EQUAL_UINT8(
        static_cast<uint8_t>(OperationStatus::Ok),
        static_cast<uint8_t>(status)
    );
    TEST_ASSERT_FALSE(snapshot.normallyClosedByChannel[1]);
    TEST_ASSERT_TRUE(snapshot.loadOnByChannel[1]);
    TEST_ASSERT_EQUAL_UINT8(writeBefore,hardware.writeCount);
    TEST_ASSERT_TRUE(hardware.getCoil(1));
}
/**
 * @brief Проверяет смену NC/NO только у выбранного канала R1–R8.
 *
 * Режимы остальных каналов и состояния катушек не должны меняться.
 */
void test_set_mode_changes_only_selected_channel()
{
    for (uint8_t mode = 0; mode < 2; mode++)
    {
        const bool targetNc = mode != 0;
        const uint8_t initialMask = targetNc ? 0x00 : 0xFF;

        for (uint8_t selected = 1; selected <= 8; selected++)
        {
            FakeRelayHardware hardware;
            DeviceController controller(hardware, initialMask);

            const uint8_t writesBefore = hardware.writeCount;

            OperationStatus status =
                controller.setMode(selected, targetNc);

            DeviceStateSnapshot snapshot =
                controller.getStateSnapshot();

            char message[64];
            snprintf(
                message, sizeof(message),
                "selected=%u targetNC=%u",
                static_cast<unsigned int>(selected),
                static_cast<unsigned int>(targetNc)
            );

            TEST_ASSERT_EQUAL_UINT8_MESSAGE(
                static_cast<uint8_t>(OperationStatus::Ok),
                static_cast<uint8_t>(status),
                message
            );

            TEST_ASSERT_EQUAL_UINT8_MESSAGE(
                writesBefore, hardware.writeCount, message
            );

            for (uint8_t channel = 1; channel <= 8; channel++)
            {
                const bool expectedNc =
                    (channel == selected) ? targetNc : !targetNc;

                snprintf(
                    message, sizeof(message),
                    "selected=%u checked=%u targetNC=%u",
                    static_cast<unsigned int>(selected),
                    static_cast<unsigned int>(channel),
                    static_cast<unsigned int>(targetNc)
                );

                TEST_ASSERT_EQUAL_UINT8_MESSAGE(
                    expectedNc,
                    snapshot.normallyClosedByChannel[channel],
                    message
                );

                TEST_ASSERT_FALSE_MESSAGE(
                    hardware.getCoil(channel), message
                );
            }
        }
    }
}
/**
 * @brief Проверяет сохранение NC/NO в обе копии EEPROM без записи в реле.
 */
void test_set_mode_saves_both_eeprom_copies()
{
    FakeModeEeprom eeprom;
    eeprom.memory[0] = 0x02;
    eeprom.memory[1] = 0x02;

    ConfigStorage storage(eeprom);
    FakeRelayHardware hardware;
    DeviceController controller(hardware, 0x02, &storage);

    // R1 -> NC; ранее настроенный R2 остаётся NC.
    TEST_ASSERT_EQUAL_UINT8(
        static_cast<uint8_t>(OperationStatus::Ok),
        static_cast<uint8_t>(controller.setMode(1, true))
    );
    TEST_ASSERT_EQUAL_HEX8(0x03, eeprom.memory[0]);
    TEST_ASSERT_EQUAL_HEX8(0x03, eeprom.memory[1]);

    // R1 -> NO; R2 по-прежнему NC.
    TEST_ASSERT_EQUAL_UINT8(
        static_cast<uint8_t>(OperationStatus::Ok),
        static_cast<uint8_t>(controller.setMode(1, false))
    );
    TEST_ASSERT_EQUAL_HEX8(0x02, eeprom.memory[0]);
    TEST_ASSERT_EQUAL_HEX8(0x02, eeprom.memory[1]);

    TEST_ASSERT_EQUAL_UINT8(0, hardware.writeCount);
}
/**
 * @brief Проверяет выполнение команды через настоящий контроллер.
 *
 * Для NC-канала R1 команда OFF включает катушку.
 * GET STATE должен вернуть выключенную нагрузку.
 */
void test_processor_controls_device_and_reports_state()
{
    FakeRelayHardware hardware;
    DeviceController controller(hardware, 0x01);
    CommandProcessor processor(controller);

    CommandRequest request = {};
    request.type = CommandType::SetLoadState;
    request.channelNumber = 1;
    request.loadOn = false;

    TEST_ASSERT_EQUAL_STRING("OK", processor.process(request));
    TEST_ASSERT_TRUE(hardware.getCoil(1));
    TEST_ASSERT_EQUAL_UINT8(1, hardware.writeCount);

    request.type = CommandType::GetState;

    TEST_ASSERT_EQUAL_STRING(
        "STATE R1=OFF R2=OFF R3=OFF R4=OFF"
        " R5=OFF R6=OFF R7=OFF R8=OFF",
        processor.process(request)
    );

    TEST_ASSERT_EQUAL_UINT8(1, hardware.writeCount);
}
void setup()
{
    delay(2000);
    UNITY_BEGIN();
    RUN_TEST(test_set_load_on_for_nc_channel_should_switch_coil_off);
    RUN_TEST(test_cycle_8_channel);
    RUN_TEST(test_get_state_snapshot_for_all_channels);
    RUN_TEST(test_get_state_snap_shot_report_nc_load_when_coil_is_off);
    RUN_TEST(test_get_state_snapshot_report_no_load_off_when_coil_is_off);
    RUN_TEST(test_get_state_snapshot_report_nc_load_off_when_coil_is_on);
    RUN_TEST(test_get_state_snapshot_reports_no_load_on_when_coil_is_on);
    RUN_TEST(test_get_state_snapshot_does_not_write_to_hardware);
    RUN_TEST(test_set_mode_changes_no_to_nc_without_switching_coil);
    RUN_TEST(test_set_mode_changes_nc_to_no_without_switching_coil);
    RUN_TEST(test_set_mode_changes_only_selected_channel);
    RUN_TEST(test_set_mode_saves_both_eeprom_copies);
    RUN_TEST(test_processor_controls_device_and_reports_state);
    
    UNITY_END();
}
void loop()
{

}