#pragma once

#include <Arduino.h>
#include <SPI.h>
#include <UIPEthernet.h>

class NetworkServer
{
    private :
        EthernetServer _server;
        uint16_t _port;

    public :
        NetworkServer(uint16_t port);
        
        bool begin (byte* macAdress);
        void maintain();

        EthernetClient Avaible();

        void printInfo();


};