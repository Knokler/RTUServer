#include <Arduino.h>
#include <unity.h>
#include <BoardProfile.h>
#include <CommandParser.h>
#include <DeviceController.h>
#include <GpioRelayHardware.h>

// Verify pin selection during compilation, without driving actual relay pins.
#if POWER_BOARD_PROFILE == POWER_BOARD_UNO_RELAY4
static_assert(!BoardProfile::RelayActiveLow, "Uno/Mega relay shield is active HIGH");
static_assert(BoardProfile::RelayCount == 4, "Uno must expose four relays");
static_assert(BoardProfile::relayPin(1) == 7 && BoardProfile::relayPin(2) == 6 &&
              BoardProfile::relayPin(3) == 5 && BoardProfile::relayPin(4) == 4,
              "Uno relay mapping must be D7,D6,D5,D4");
#elif POWER_BOARD_PROFILE == POWER_BOARD_BLUEPILL_RELAY4
static_assert(!BoardProfile::RelayActiveLow, "Blue Pill relays are active HIGH");
static_assert(BoardProfile::RelayCount == 4, "Blue Pill must expose four physical relays");
static_assert(BoardProfile::EthernetCsPin == PA4, "Blue Pill Ethernet CS must be PA4");
#else
static_assert(BoardProfile::RelayActiveLow, "Nano module remains active LOW");
static_assert(BoardProfile::RelayCount == 8, "Nano must retain eight relays");
static_assert(BoardProfile::relayPin(1) == 2 && BoardProfile::relayPin(8) == 9,
              "Nano relay mapping must remain D2-D9");
#endif
static_assert(BoardProfile::ChannelCount == 8, "Wire protocol must keep eight channels");
#if POWER_BOARD_PROFILE != POWER_BOARD_BLUEPILL_RELAY4
static_assert(BoardProfile::EthernetCsPin == 10, "Ethernet CS must be D10");
#endif
static_assert(BoardProfile::relayPin(0) == BoardProfile::InvalidPin &&
              BoardProfile::relayPin(BoardProfile::RelayCount + 1) == BoardProfile::InvalidPin,
              "Invalid channels must not map to a GPIO");

class FourRelayHardware : public IRelayHardware
{
public:
    bool coils[4] = {};
    uint8_t writes = 0;
    mutable bool invalidAccess = false;
    void setCoil(uint8_t channel, bool on) override
    {
        if (channel < 1 || channel > 4) { invalidAccess = true; return; }
        coils[channel - 1] = on;
        writes++;
    }
    bool getCoil(uint8_t channel) const override
    {
        if (channel < 1 || channel > 4) { invalidAccess = true; return false; }
        return coils[channel - 1];
    }
};

class CountingEeprom : public IEepromDriver
{
public:
    uint8_t writes = 0;
    uint8_t readByte(int) override { return 0; }
    void writeByte(int, uint8_t) override { writes++; }
};

void setUp() {}
void tearDown() {}

void test_four_channel_state_and_config()
{
    FourRelayHardware hardware;
    DeviceController device(hardware, 0, nullptr, 4);
    CommandProcessor processor(device);
    CommandParser parser;
    TEST_ASSERT_EQUAL_STRING("STATE R1=OFF R2=OFF R3=OFF R4=OFF",
                             processor.process(parser.parse("GET STATE")));
    TEST_ASSERT_EQUAL_STRING("CONFIG R1=NO R2=NO R3=NO R4=NO",
                             processor.process(parser.parse("GET CONFIG")));
    TEST_ASSERT_FALSE(hardware.invalidAccess);
}

void test_four_channel_set_all_off()
{
    FourRelayHardware hardware;
    for (uint8_t i = 0; i < 4; i++) { hardware.coils[i] = true; }
    DeviceController device(hardware, 0, nullptr, 4);
    CommandProcessor processor(device);
    CommandParser parser;
    TEST_ASSERT_EQUAL_STRING("OK", processor.process(parser.parse("SET ALL OFF")));
    TEST_ASSERT_EQUAL_UINT8(4, hardware.writes);
    for (uint8_t i = 0; i < 4; i++) { TEST_ASSERT_FALSE(hardware.coils[i]); }
    TEST_ASSERT_FALSE(hardware.invalidAccess);
}

void test_missing_channels_are_errors_without_writes()
{
    FourRelayHardware hardware;
    CountingEeprom eeprom;
    ConfigStorage storage(eeprom);
    DeviceController device(hardware, 0, &storage, 4);
    CommandProcessor processor(device);
    CommandParser parser;
    for (uint8_t channel = 5; channel <= 8; channel++)
    {
        char command[16];
        snprintf(command, sizeof(command), "SET R%u ON", channel);
        TEST_ASSERT_EQUAL_STRING("ERR", processor.process(parser.parse(command)));
        snprintf(command, sizeof(command), "MODE R%u NC", channel);
        TEST_ASSERT_EQUAL_STRING("ERR", processor.process(parser.parse(command)));
    }
    TEST_ASSERT_EQUAL_UINT8(0, hardware.writes);
    TEST_ASSERT_EQUAL_UINT8(0, eeprom.writes);
    TEST_ASSERT_FALSE(hardware.invalidAccess);
}

void test_invalid_channels_are_rejected_before_bit_shift()
{
    FourRelayHardware hardware;
    DeviceController device(hardware, 0, nullptr, 4);
    TEST_ASSERT_EQUAL_UINT8(static_cast<uint8_t>(OperationStatus::Erorre),
                           static_cast<uint8_t>(device.setLoadState(0, true)));
    TEST_ASSERT_EQUAL_UINT8(static_cast<uint8_t>(OperationStatus::Erorre),
                           static_cast<uint8_t>(device.setLoadState(255, true)));
    TEST_ASSERT_EQUAL_UINT8(0, hardware.writes);
}

void test_four_channel_nc_no_semantics()
{
    FourRelayHardware hardware;
    DeviceController device(hardware, 0x01, nullptr, 4);
    device.setLoadState(1, true);  // NC: load ON -> coil OFF
    device.setLoadState(2, true);  // NO: load ON -> coil ON
    TEST_ASSERT_FALSE(hardware.coils[0]);
    TEST_ASSERT_TRUE(hardware.coils[1]);
    TEST_ASSERT_TRUE(device.getStateSnapshot().loadOnByChannel[1]);
    TEST_ASSERT_TRUE(device.getStateSnapshot().loadOnByChannel[2]);
}

void test_default_controller_retains_eight_channels()
{
    // Only inspect channel count; this fake intentionally has four physical channels.
    FourRelayHardware hardware;
    DeviceController device(hardware, 0);
    TEST_ASSERT_EQUAL_UINT8(8, device.getChannelCount());
}

#if POWER_BOARD_PROFILE == POWER_BOARD_UNO_RELAY4
void test_uno_reserved_channels_keep_software_state()
{
    // No begin() and no commands to R1-R4: test must not switch physical relays.
    GpioRelayHardware hardware;
    DeviceController device(hardware, 0, nullptr, BoardProfile::ChannelCount);
    CommandProcessor processor(device);
    CommandParser parser;
    TEST_ASSERT_EQUAL_STRING("OK", processor.process(parser.parse("SET R5 ON")));
    TEST_ASSERT_EQUAL_STRING("OK", processor.process(parser.parse("SET R8 ON")));
    TEST_ASSERT_TRUE(hardware.getCoil(5));
    TEST_ASSERT_TRUE(hardware.getCoil(8));
    TEST_ASSERT_EQUAL_STRING(
        "STATE R1=OFF R2=OFF R3=OFF R4=OFF R5=ON R6=OFF R7=OFF R8=ON",
        processor.process(parser.parse("GET STATE")));
    TEST_ASSERT_EQUAL_STRING("OK", processor.process(parser.parse("SET R5 OFF")));
    TEST_ASSERT_FALSE(hardware.getCoil(5));
    TEST_ASSERT_TRUE(hardware.getCoil(8));
}
#endif

#if POWER_BOARD_PROFILE == POWER_BOARD_BLUEPILL_RELAY4
void test_bluepill_pins_do_not_overlap()
{
    const uint8_t spi[] = { PA4, PA5, PA6, PA7 };
    const uint8_t uartAndDebug[] = { PA9, PA10, PA13, PA14 };
    for (uint8_t channel = 1; channel <= BoardProfile::RelayCount; ++channel) {
        const uint8_t pin = BoardProfile::relayPin(channel);
        TEST_ASSERT_NOT_EQUAL(BoardProfile::InvalidPin, pin);
        for (uint8_t other = channel + 1; other <= BoardProfile::RelayCount; ++other)
            TEST_ASSERT_NOT_EQUAL(pin, BoardProfile::relayPin(other));
        for (uint8_t reserved : spi) TEST_ASSERT_NOT_EQUAL(reserved, pin);
        for (uint8_t reserved : uartAndDebug) TEST_ASSERT_NOT_EQUAL(reserved, pin);
        for (uint8_t adc = 0; adc < BoardProfile::AdcCount; ++adc)
            TEST_ASSERT_NOT_EQUAL(pin, BoardProfile::adcPin(adc));
    }
    for (uint8_t adc = 0; adc < BoardProfile::AdcCount; ++adc) {
        const uint8_t pin = BoardProfile::adcPin(adc);
        TEST_ASSERT_NOT_EQUAL(BoardProfile::InvalidPin, pin);
        for (uint8_t other = adc + 1; other < BoardProfile::AdcCount; ++other)
            TEST_ASSERT_NOT_EQUAL(pin, BoardProfile::adcPin(other));
        for (uint8_t reserved : spi) TEST_ASSERT_NOT_EQUAL(reserved, pin);
        for (uint8_t reserved : uartAndDebug) TEST_ASSERT_NOT_EQUAL(reserved, pin);
    }
    TEST_ASSERT_EQUAL_UINT8(BoardProfile::InvalidPin, BoardProfile::relayPin(0));
    TEST_ASSERT_EQUAL_UINT8(BoardProfile::InvalidPin, BoardProfile::relayPin(5));
    TEST_ASSERT_EQUAL_UINT8(BoardProfile::InvalidPin, BoardProfile::adcPin(6));
}
#endif

void setup()
{
    delay(2000);
    UNITY_BEGIN();
    RUN_TEST(test_four_channel_state_and_config);
    RUN_TEST(test_four_channel_set_all_off);
    RUN_TEST(test_missing_channels_are_errors_without_writes);
    RUN_TEST(test_invalid_channels_are_rejected_before_bit_shift);
    RUN_TEST(test_four_channel_nc_no_semantics);
    RUN_TEST(test_default_controller_retains_eight_channels);
#if POWER_BOARD_PROFILE == POWER_BOARD_BLUEPILL_RELAY4
    RUN_TEST(test_bluepill_pins_do_not_overlap);
#endif
#if POWER_BOARD_PROFILE == POWER_BOARD_UNO_RELAY4
    RUN_TEST(test_uno_reserved_channels_keep_software_state);
#endif
    UNITY_END();
}
void loop() {}
