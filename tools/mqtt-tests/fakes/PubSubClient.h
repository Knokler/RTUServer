#pragma once
#include <EthernetBackend.h>
#define MQTT_MAX_PACKET_SIZE 128
struct Publication { char topic[48]; char payload[64]; bool retained; };
class PubSubClient {
public:
    static PubSubClient* instance;
    EthernetClient& socket;
    bool connectOk = true, subscribeOk = true, publishOk = true;
    unsigned connects = 0, subscriptions = 0, count = 0;
    uint16_t keepAlive = 0, timeout = 0, port = 0;
    char clientId[32] = {}, willTopic[48] = {}, willPayload[16] = {}, subscribed[48] = {};
    bool willRetain = false;
    uint8_t willQos = 0;
    Publication sent[3];
    byte* incoming = nullptr;
    unsigned incomingSize = 0;
    void (*callback)(char*, byte*, unsigned int) = nullptr;
    explicit PubSubClient(EthernetClient& value) : socket(value) { instance = this; }
    PubSubClient& setServer(IPAddress, uint16_t p) { port = p; return *this; }
    PubSubClient& setCallback(void (*cb)(char*, byte*, unsigned int)) { callback = cb; return *this; }
    PubSubClient& setKeepAlive(uint16_t v) { keepAlive = v; return *this; }
    PubSubClient& setSocketTimeout(uint16_t v) { timeout = v; return *this; }
    bool connected() { return socket.open; }
    int state() { return -2; }
    bool connect(const char* id, const char* topic, uint8_t qos, bool retain, const char* payload) {
        connects++; strcpy(clientId, id); strcpy(willTopic, topic); strcpy(willPayload, payload);
        willQos = qos; willRetain = retain; socket.open = connectOk; return connectOk;
    }
    bool subscribe(const char* topic, uint8_t = 0) {
        subscriptions++; strcpy(subscribed, topic); return subscribeOk;
    }
    bool publish(const char* topic, const char* payload, bool retained = false) {
        if (!socket.open || !publishOk || count >= 3) return false;
        // PubSubClient reuses its receive buffer when publishing from a callback.
        if (incoming) memset(incoming, '?', incomingSize);
        strcpy(sent[count].topic, topic); strcpy(sent[count].payload, payload);
        sent[count++].retained = retained; return true;
    }
    bool loop() { return socket.open; }
    void receive(const char* topic, byte* payload, unsigned length) {
        char mutableTopic[48]; strcpy(mutableTopic, topic);
        incoming = payload; incomingSize = length;
        callback(mutableTopic, payload, length);
        incoming = nullptr;
    }
};
