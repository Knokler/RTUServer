#include<Arduino.h>
#include<unity.h>

#include<CommandParser.h>

void test_parser_command_GET_STATE()
{
    CommandParser parser;
    CommandRequest request = parser.parse("GET STATE");
    TEST_ASSERT_EQUAL_UINT8(
        static_cast<uint8_t>(CommandType::GetState),
        static_cast<uint8_t>(request.type)
    );
}
void test_parser_command_MODE_R1_TO_R8_NO()
{
    CommandParser parser;
    for(uint8_t channelNumber = 1; channelNumber <=8; channelNumber++)
    {
        char command[16];
        snprintf(
            command,
            sizeof(command),
            "MODE R%u NO",
            channelNumber
        );
        CommandRequest request = parser.parse(command);
        char message[40];
        snprintf(
            message,
            sizeof(message),
            "command=%s",
            command
        );
        TEST_ASSERT_EQUAL_UINT8_MESSAGE(
            static_cast<uint8_t>(CommandType::SetMode),
            static_cast<uint8_t>(request.type),
            message
        );
        TEST_ASSERT_EQUAL_UINT8_MESSAGE(
            channelNumber,
            request.channelNumber,
            message
        );
        TEST_ASSERT_FALSE_MESSAGE(
            request.normallyClosed,
            message
        );
    }
}

void test_parser_command_MODE_R1_TO_R8_NC()
{
    CommandParser parser;
    for(uint8_t channelNumber = 1; channelNumber <=8; channelNumber++)
    {
        char command[16];
        snprintf(
            command,
            sizeof(command),
            "MODE R%u NC",
            channelNumber
        );
        CommandRequest request = parser.parse(command);
        char message[40];
        snprintf(
            message,
            sizeof(message),
            "command=%s",
            command
        );
        TEST_ASSERT_EQUAL_UINT8_MESSAGE(
            static_cast<uint8_t>(CommandType::SetMode),
            static_cast<uint8_t>(request.type),
            message
        );
        TEST_ASSERT_EQUAL_UINT8_MESSAGE(
            channelNumber,
            request.channelNumber,
            message
        );
        TEST_ASSERT_TRUE_MESSAGE(
            request.normallyClosed,
            message
        );
    }

}

void test_parser_command_MODE_R1_NC()
{
    CommandParser parser;
    CommandRequest request = parser.parse("MODE R1 NC");

    TEST_ASSERT_EQUAL_UINT8(
        static_cast<uint8_t>(CommandType::SetMode),
        static_cast<uint8_t>(request.type)
    );
    TEST_ASSERT_EQUAL_UINT8(1,request.channelNumber);
    TEST_ASSERT_TRUE(request.normallyClosed);    
}
void test_parser_command_SET_ALL_OFF()
{
    CommandParser parser;

    CommandRequest request = parser.parse("SET ALL OFF");
    TEST_ASSERT_EQUAL_UINT8(
        static_cast<uint8_t>(CommandType::SetAllOff),
        static_cast<uint8_t>(request.type)
    );
    TEST_ASSERT_EQUAL_UINT8(0,request.channelNumber);
    TEST_ASSERT_FALSE(request.loadOn);
}

void test_parser_command_SET_R1_to_R8_OFF()
{
    CommandParser parser;
    for(uint8_t channelNumber = 1; channelNumber <=8;channelNumber++)
    {
        char command[16];
        snprintf(
            command,
            sizeof(command),
            "SET R%u OFF",
            channelNumber
        );
        CommandRequest request = parser.parse(command);
        char message[40];
        snprintf(
            message,
            sizeof(message),
            "command=%s",
            command
        );
        TEST_ASSERT_EQUAL_UINT8_MESSAGE(
            static_cast<uint8_t>(CommandType::SetLoadState),
            static_cast<uint8_t>(request.type),
            message
        );
        TEST_ASSERT_EQUAL_UINT8_MESSAGE(
            channelNumber,
            request.channelNumber,
            message
        );
        TEST_ASSERT_FALSE_MESSAGE(
            request.loadOn,
            message
        );
    }
}
void test_parser_command_SET_R1_TO_R8_ON()
{
    CommandParser parser;
    for(uint8_t channelNumber = 1; channelNumber <=8;channelNumber++)
    {
        char command[16];
        snprintf(
            command,
            sizeof(command),
            "SET R%u ON",
            channelNumber
        );
        CommandRequest request = parser.parse(command);
        char message[40];
        snprintf(
            message,
            sizeof(message),
            "command=%s",
            command
        );
        TEST_ASSERT_EQUAL_UINT8_MESSAGE(
            channelNumber,
            request.channelNumber,
            message
        );
        TEST_ASSERT_TRUE_MESSAGE(
            request.loadOn,
            message
        );
    }
}
void test_parser_command_SET_R1()
{
    CommandParser parser;
    CommandRequest request = parser.parse("SET R1 ON");

    TEST_ASSERT_EQUAL_UINT8(
        static_cast<uint8_t>(CommandType::SetLoadState),
        static_cast<uint8_t>(request.type)
    );
    TEST_ASSERT_EQUAL_UINT8(1,request.channelNumber);
    TEST_ASSERT_TRUE(request.loadOn);
}

void test_parser_command_Unknow()
{
    CommandParser parser;
    CommandRequest request = parser.parse("HELLO");

    TEST_ASSERT_EQUAL_UINT(
        static_cast<uint8_t>(CommandType::Unknow),
        static_cast<uint8_t>(request.type)
    );
}
void test_parser_command_ping()
{
    CommandParser parser;
    CommandRequest request = parser.parse("PING");

    TEST_ASSERT_EQUAL_UINT8(
        static_cast<uint8_t>(CommandType::Ping),
        static_cast<uint8_t>(request.type)
    );
};
/**
 * @brief Проверяет распознавание команды чтения конфигурации каналов.
 *
 * Команда GET CONFIG должна определяться как GetConfig.
 * Само чтение конфигурации выполняется обработчиком команд.
 */
void test_parser_get_config()
{
    CommandParser parser;

    const CommandRequest request = parser.parse("GET CONFIG");

    TEST_ASSERT_EQUAL_UINT8(
        static_cast<uint8_t>(CommandType::GetConfig),
        static_cast<uint8_t>(request.type)
    );
}
void setup()
{
    delay(2000);
    UNITY_BEGIN();
    
    RUN_TEST(test_parser_command_ping);
    RUN_TEST(test_parser_command_Unknow);
    RUN_TEST(test_parser_command_SET_R1);
    RUN_TEST(test_parser_command_SET_R1_TO_R8_ON);
    RUN_TEST(test_parser_command_SET_R1_to_R8_OFF);
    RUN_TEST(test_parser_command_SET_ALL_OFF);
    RUN_TEST(test_parser_command_MODE_R1_NC);
    RUN_TEST(test_parser_command_MODE_R1_TO_R8_NC);
    RUN_TEST(test_parser_command_MODE_R1_TO_R8_NO);
    RUN_TEST(test_parser_command_GET_STATE);
    RUN_TEST(test_parser_get_config);
    UNITY_END();
}
void loop()
{
    
}
 

