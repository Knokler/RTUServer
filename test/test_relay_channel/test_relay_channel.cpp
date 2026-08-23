#include<Arduino.h>
#include<unity.h>
#include<RelayChannel.h>

void test_load_should_return_coil_state_from_connection_type_and_load_state()
{
    RelayChannel ncChannel(true);
    RelayChannel noChannel(false);
    
    //NC:
    //Load ON -> coil OFF
    //Load OFF -> coil ON
    TEST_ASSERT_FALSE(ncChannel.getCoilForLoad(true));
    TEST_ASSERT_TRUE(ncChannel.getCoilForLoad(false));

    //NO:
    //Load ON -> coil ON
    //Load OFF -> coil OFF
    TEST_ASSERT_TRUE(noChannel.getCoilForLoad(true));
    TEST_ASSERT_FALSE(noChannel.getCoilForLoad(false));

}
void test_nc_channel_should_report_coil_of_for_load_on()
{
    RelayChannel channel(true);
    bool coilOn = channel.getCoilForLoad(true);
    TEST_ASSERT_FALSE(coilOn);
}
void test_nc_channel_should_report_load_on_when_coil_is_off()
{
    RelayChannel channel(true);
    bool loadOn = channel.isLoadOn(false);
    TEST_ASSERT_TRUE(loadOn);
}
void  tect_nc_channel_should_report_state_from_connection_type_and_coil_state()
{
    RelayChannel ncChannel(true);
    RelayChannel noChannel(false);

    TEST_ASSERT_TRUE(ncChannel.isLoadOn(false));
    TEST_ASSERT_FALSE(ncChannel.isLoadOn(true));

    TEST_ASSERT_TRUE(noChannel.isLoadOn(true));
    TEST_ASSERT_FALSE(noChannel.isLoadOn(false));
}
void setup()
{
    delay(2000);
    UNITY_BEGIN();
    RUN_TEST(test_nc_channel_should_report_load_on_when_coil_is_off);
    RUN_TEST(tect_nc_channel_should_report_state_from_connection_type_and_coil_state);
    RUN_TEST(test_nc_channel_should_report_coil_of_for_load_on);
    RUN_TEST(test_load_should_return_coil_state_from_connection_type_and_load_state);
    UNITY_END();
}
void loop()
{

}