#include <Arduino.h>
#include <unity.h>

bool parseRelayNumber(
    const char* text,
    uint8_t* relayNumber)
{
    if (text == NULL ||
        relayNumber == NULL)
    {
        return false;
    }

    if (text[0] != 'R')
    {
        return false;
    }

    if (text[1] < '1' ||
        text[1] > '4')
    {
        return false;
    }

    if (text[2] != '\0')
    {
        return false;
    }

    *relayNumber =
        text[1] - '0';

    return true;
}

void test_parse_r1_should_return_1()
{
    uint8_t relayNumber = 0;

    bool result =
        parseRelayNumber(
            "R1",
            &relayNumber);

    TEST_ASSERT_TRUE(result);
    TEST_ASSERT_EQUAL_UINT8(1, relayNumber);
}

void test_parse_r4_should_return_4()
{
    uint8_t relayNumber = 0;

    bool result =
        parseRelayNumber(
            "R4",
            &relayNumber);

    TEST_ASSERT_TRUE(result);
    TEST_ASSERT_EQUAL_UINT8(4, relayNumber);
}

void test_parse_r0_should_fail()
{
    uint8_t relayNumber = 0;

    bool result =
        parseRelayNumber(
            "R0",
            &relayNumber);

    TEST_ASSERT_FALSE(result);
}

void test_parse_r5_should_fail()
{
    uint8_t relayNumber = 0;

    bool result =
        parseRelayNumber(
            "R5",
            &relayNumber);

    TEST_ASSERT_FALSE(result);
}

void setup()
{
    delay(2000);

    UNITY_BEGIN();

    RUN_TEST(test_parse_r1_should_return_1);
    RUN_TEST(test_parse_r4_should_return_4);
    RUN_TEST(test_parse_r0_should_fail);
    RUN_TEST(test_parse_r5_should_fail);

    UNITY_END();
}

void loop()
{
}