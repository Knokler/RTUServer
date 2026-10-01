#include<Arduino.h>
#include<unity.h>
#include<StateBuilder.h>
#include<stdio.h>

void buildExpectedAlternatingState(char* buffer,size_t bufferSize,uint8_t channelCount)

{
    int position = snprintf(
        buffer,
        bufferSize,
        "STATE"
    );
    for(uint8_t channelNumber = 1; channelNumber <=8;channelNumber++)
    {
        const char* stateText = ((channelNumber%2)==1)?"ON":"OFF";
        position +=snprintf(    
            buffer + position,
            bufferSize - position,
            " R%u=%s",
            static_cast<unsigned int>(channelNumber),
            stateText
        );
    }
}

void clearSnapshot(DeviceStateSnapshot&  snapShot)
{
    snapShot.channelCount = 0;
    
    snapShot.memoryStatus = MemoryStatus::Ok;
    
    for(uint8_t channelNumber=1;channelNumber <=8;channelNumber++)
    {
        snapShot.loadOnByChannel[channelNumber] = false;
        snapShot.normallyClosedByChannel[channelNumber] = false;
        
    } 
}
void test_state_builder_report_8_channel()
{
    DeviceStateSnapshot snapShot;
    clearSnapshot(snapShot);

    snapShot.channelCount = 8;
    snapShot.memoryStatus = MemoryStatus::Ok;
    for(uint8_t channelNumber=1;channelNumber <=8;channelNumber++)
    {
        snapShot.loadOnByChannel[channelNumber] = (channelNumber%2) == 1;
        snapShot.normallyClosedByChannel[channelNumber] = true;
    }
    char expected[128];
    buildExpectedAlternatingState(expected, sizeof(expected),8);
    
    StateBuilder builder;
    const char* text = builder.build(snapShot);
    TEST_ASSERT_EQUAL_STRING(
        expected,
        text
    );
}
void test_state_builder_report_1_off()
{
    DeviceStateSnapshot snapshot;
    clearSnapshot(snapshot);

    snapshot.channelCount =1;
    snapshot.loadOnByChannel[1] = false;
    snapshot.normallyClosedByChannel[1] = true;
    snapshot.memoryStatus = MemoryStatus::Ok;
    StateBuilder builder;
    const char* text = builder.build(snapshot);
    TEST_ASSERT_EQUAL_STRING("STATE R1=OFF",text);
}
void test_state_builder_report_1_on()
{
    DeviceStateSnapshot snapshot;
    clearSnapshot(snapshot);

    snapshot.channelCount = 1;
    snapshot.loadOnByChannel[1] = true;
    snapshot.normallyClosedByChannel[1] = true;
    snapshot.memoryStatus = MemoryStatus::Ok;
    StateBuilder builder;
    const char* text = builder.build(snapshot);
    TEST_ASSERT_EQUAL_STRING("STATE R1=ON",text);
}

void test_config_builder_report_8_channels()
{
    DeviceStateSnapshot snapshot;
    clearSnapshot(snapshot);
    snapshot.channelCount = 8;

    for (uint8_t channelNumber = 1; channelNumber <= 8; channelNumber++)
    {
        snapshot.normallyClosedByChannel[channelNumber] =
            (channelNumber % 2) == 1;
    }

    StateBuilder builder;
    TEST_ASSERT_EQUAL_STRING(
        "CONFIG R1=NC R2=NO R3=NC R4=NO R5=NC R6=NO R7=NC R8=NO",
        builder.buildConfig(snapshot));
}

void test_builder_limits_channel_count_to_8()
{
    DeviceStateSnapshot snapshot;
    clearSnapshot(snapshot);
    snapshot.channelCount = 9;

    StateBuilder builder;
    TEST_ASSERT_EQUAL_STRING(
        "STATE R1=OFF R2=OFF R3=OFF R4=OFF R5=OFF R6=OFF R7=OFF R8=OFF",
        builder.build(snapshot));
}

void setup()
{
    delay(2000);
    UNITY_BEGIN();
    RUN_TEST(test_state_builder_report_1_on);
    RUN_TEST(test_state_builder_report_1_off);
    RUN_TEST(test_state_builder_report_8_channel);
    RUN_TEST(test_config_builder_report_8_channels);
    RUN_TEST(test_builder_limits_channel_count_to_8);
    UNITY_END();
}
void loop()
{}
