#pragma once
#include <MqttConfig.h>
#if POWER_MQTT_ENABLED
#include <EthernetBackend.h>
#include <PubSubClient.h>

// One transport instance per device. Owns one Ethernet socket and one MQTT buffer.
class MqttTransport {
public:
    typedef void (*CommandHandler)(char*, char*, size_t);
    MqttTransport();
    void begin(CommandHandler handler);
    void poll();
    void markStateDirty();
    MqttTransport(const MqttTransport&) = delete;
    MqttTransport& operator=(const MqttTransport&) = delete;
private:
    EthernetClient _socket;
    PubSubClient _mqtt;
    CommandHandler _handler;
    unsigned long _lastAttempt, _lastStateCheck;
    bool _attempted, _stateDirty, _wasConnected;
    char _lastState[MqttConfig::TextCapacity];
    static MqttTransport* _instance;
    static void callback(char* topic, byte* payload, unsigned int length);
    void receive(char* topic, byte* payload, unsigned int length);
    bool connect();
    void publishState();
};
#endif
