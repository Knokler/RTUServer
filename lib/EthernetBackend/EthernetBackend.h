#pragma once

// Select with a project-wide build flag, so every translation unit agrees.
#define NET_ETH_ENC28J60 1
#define NET_ETH_W5100 2
#define NET_ETH_W5500 3

#ifndef ETHERNET_BACKEND
#define ETHERNET_BACKEND NET_ETH_ENC28J60
#endif

#if ETHERNET_BACKEND == NET_ETH_ENC28J60
#include <UIPEthernet.h>
#elif ETHERNET_BACKEND == NET_ETH_W5100 || ETHERNET_BACKEND == NET_ETH_W5500
#include <Ethernet.h>
#else
#error Unsupported ETHERNET_BACKEND: select NET_ETH_ENC28J60, NET_ETH_W5100 or NET_ETH_W5500
#endif

namespace EthernetBackend
{
    // The WIZnet library auto-detects its chip; additionally check that the
    // detected hardware matches the board selected at compile time.
    constexpr bool matchesHardware(EthernetHardwareStatus status)
    {
#if ETHERNET_BACKEND == NET_ETH_ENC28J60
        return status == EthernetENC28J60;
#elif ETHERNET_BACKEND == NET_ETH_W5100
        return status == EthernetW5100;
#elif ETHERNET_BACKEND == NET_ETH_W5500
        return status == EthernetW5500;
#endif
    }
}
