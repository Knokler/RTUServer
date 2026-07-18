#include <NetworkServer.h>

NetworkServer :: NetworkServer(uint16_t port)
        : _server(port),
        _port(port)        
{


}

bool NetworkServer::begin(byte* macAddress)
{
    Serial.println(F("Starting ENC28j60 Ethernet by DHCP"));

    int dhcpResult = Ethernet.begin(macAddress);

    if (dhcpResult == 0)
    {
        Serial.println(F("ERR DHCP_FAILED"));
        return false;
    }

    delay(1000);
    _server.begin();
    Serial.begin(F("OK DHCP"));
    printInfo();

    return true;    
}

void NetworkServer:: maintain()
{
    int result = Ethernet.maintain();

    switch (result)
    {
        case 0:          
           break;
        case 1:
            Serial.println(F("DHCP RENEW FAILED"));          
           break;
        case 2:
            Serial.println(F("DHCP RENEW OK"));
            printInfo();          
           break;
        case 3:          
            Serial.println(F("DHCP REBIND FAILED"));
           break;
        case 4:
            Serial.println(F("DHCP REBIND OK"));
            printInfo();          
            break;             
    
    }
}

EthernetClient NetworkServer :: Avaible()
{
    return _server.available();
}

void NetworkServer::printInfo()
{
    Serial.print(F("IP="));
    Serial.println(Ethernet.localIP());

    Serial.print(F("SUBNET="));
    Serial.println(Ethernet.subnetMask());

    Serial.print(F("GATEWAY="));
    Serial.println(Ethernet.gatewayIP());

    Serial.println(F("DNS="));
    Serial.println(Ethernet.dnsServerIP());

    Serial.print(F("PORT="));
    Serial.println(_port);
}
