    #include"CommandParser.h"
    CommandRequest CommandParser::parse(const char* input) const
    {
        CommandRequest request;
        request.type = CommandType::Unknow;
        request.channelNumber = 0;
        request.loadOn = false;
        request.normallyClosed = false;

        if(strncmp(input,"MODE R",6) == 0 &&
            input[6] >= '1' &&
            input[6] <= '8'
            )
        {
            const uint8_t channelNumber = input[6] - '0';
            const char* modeText = input +7;
            
            if(strcmp (modeText, " NC") == 0)
            {
                request.type = CommandType::SetMode;
                request.channelNumber = channelNumber;
                request.normallyClosed = true;
                return request;
            }
            if(strcmp (modeText, " NO") == 0)
            {
                request.type = CommandType::SetMode;
                request.channelNumber = channelNumber;
                request.normallyClosed = false;
                return request;
            }
        }

        if(strcmp(input,"PING")==0)
        {
            request.type = CommandType::Ping;
            return request;
        }
        if(strcmp(input,"GET STATE") == 0)
        {
            request.type = CommandType::GetState;
            return request;
        }
        if (strcmp(input, "GET CONFIG") == 0)
        {
            request.type = CommandType::GetConfig;
            return request;
        }
        if(strcmp(input,"SET ALL OFF")==0)
        {
            request.type = CommandType::SetAllOff;
            request.channelNumber = 0;
            request.loadOn = false;
            return request;
        }
        if (strncmp(input,"SET R", 5) == 0 &&
                input[5] >= '1' &&
                input[5] <= '8' 
            )
        {
            const uint8_t channelNumber = input[5]-'0';
            const char* stateText = input + 6;

            if(strcmp(stateText," ON") == 0)
            {
                request.type = CommandType::SetLoadState;
                request.channelNumber = channelNumber;
                request.loadOn = true;
                return request;
            }
            if(strcmp(stateText," OFF") == 0)
            {
                request.type = CommandType::SetLoadState;
                request.channelNumber = channelNumber;
                request.loadOn = false;
                return request;
            }
        }
        return request;
    }
        