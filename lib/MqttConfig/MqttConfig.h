#pragma once

#ifndef POWER_MQTT_ENABLED
#define POWER_MQTT_ENABLED 0
#endif
#if POWER_MQTT_ENABLED != 0 && POWER_MQTT_ENABLED != 1
#error POWER_MQTT_ENABLED must be 0 or 1
#endif

#if POWER_MQTT_ENABLED
#ifndef MQTT_DEVICE_ID
#define MQTT_DEVICE_ID "rtu01"
#endif
namespace MqttConfig {
    constexpr unsigned char BrokerIp[4] = {192, 168, 120, 6};
    constexpr unsigned short BrokerPort = 1883;
    constexpr unsigned long RetryIntervalMs = 10000UL;
    constexpr unsigned long StateIntervalMs = 1000UL;
    constexpr unsigned short KeepAliveSeconds = 15;
    constexpr unsigned short SocketTimeoutSeconds = 1;
    constexpr unsigned short ConnectTimeoutMs = 1000;
    constexpr unsigned char TextCapacity = 64;
    constexpr char ClientId[] = "powerswitch-" MQTT_DEVICE_ID;
    constexpr char CommandTopic[] = "powerswitch/" MQTT_DEVICE_ID "/command";
    constexpr char ResponseTopic[] = "powerswitch/" MQTT_DEVICE_ID "/response";
    constexpr char StateTopic[] = "powerswitch/" MQTT_DEVICE_ID "/state";
    constexpr char AvailabilityTopic[] = "powerswitch/" MQTT_DEVICE_ID "/availability";
    static_assert(sizeof(MQTT_DEVICE_ID) <= 17, "MQTT device ID must be at most 16 characters");
}
#endif
