#pragma once

#include <arduino.h>
#include <EthernetBackend.h>

class TcpCommandView
{
    public : 
        bool readline (EthernetClient& client, char* buffer, size_t buffer_size);
        void writeline (EthernetClient& client, const char* line);

    private :
        void trim(char* value);
        void trimRight(char* value);
        void trimLeft(char* value);


};
