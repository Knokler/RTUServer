#ifndef COMMAND_PARSER_H
#define COMMAND_PARSER_H

#include<Arduino.h>
#include "CoreTypes.h"

class CommandParser
{
    public:
        /**
         * @brief Разбирает входную строку команнды
         * 
         * @param input Нуль терминированая строка команды.
         * @return Структурированная команда.
         */
        CommandRequest parse(const char* input) const;
};

#endif