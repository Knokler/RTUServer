#include <MqttTransport.h>
#include <CommandParser.h>
#include <CommandProcessor.h>
#include <DeviceController.h>

unsigned long testMillis = 0;
TestSerial Serial;
PubSubClient* PubSubClient::instance = nullptr;
volatile unsigned testsRun = 0, failures = 0, firstFailureLine = 0;
#define CHECK(condition) do { testsRun++; if (!(condition)) { failures++; if (!firstFailureLine) firstFailureLine = __LINE__; } } while (0)

class Hardware : public IRelayHardware {
public:
    bool coils[9] = {};
    unsigned writes = 0;
    void setCoil(uint8_t c, bool value) override { coils[c] = value; writes++; }
    bool getCoil(uint8_t c) const override { return coils[c]; }
} hardware;
DeviceController device(hardware, 0x01);
CommandParser parser;
CommandProcessor processor(device);
void execute(char* command, char* response, size_t capacity) {
    snprintf(response, capacity, "%s", processor.process(parser.parse(command)));
}
void receive(const char* command) {
    byte bytes[96]; size_t length = strlen(command);
    memcpy(bytes, command, length); // Deliberately no trailing NUL.
    PubSubClient::instance->receive("powerswitch/rtu01/command", bytes, length);
}
void setupSession(MqttTransport& transport) {
    testMillis = 0;
    transport.begin(execute);
    transport.poll();
}
void test_session_and_state() {
    MqttTransport transport; setupSession(transport);
    auto& mqtt = *PubSubClient::instance;
    CHECK(mqtt.connects == 1 && mqtt.subscriptions == 1);
    CHECK(strcmp(mqtt.clientId, "powerswitch-rtu01") == 0);
    CHECK(strcmp(mqtt.willTopic, "powerswitch/rtu01/availability") == 0);
    CHECK(strcmp(mqtt.willPayload, "offline") == 0 && mqtt.willRetain && mqtt.willQos == 1);
    CHECK(mqtt.port == 1883 && mqtt.timeout == 1 && mqtt.keepAlive == 15);
    CHECK(mqtt.socket.timeout == 1000);
    CHECK(strcmp(mqtt.subscribed, "powerswitch/rtu01/command") == 0);
    CHECK(mqtt.count == 2);
    CHECK(strcmp(mqtt.sent[0].payload, "online") == 0 && mqtt.sent[0].retained);
    CHECK(strcmp(mqtt.sent[1].topic, "powerswitch/rtu01/state") == 0 && mqtt.sent[1].retained);
    CHECK(strcmp(mqtt.sent[1].payload, "STATE R1=ON R2=OFF R3=OFF R4=OFF R5=OFF R6=OFF R7=OFF R8=OFF") == 0);
    mqtt.count = 0;
    receive(" \tGET STATE\r\n");
    CHECK(mqtt.count == 1 && !mqtt.sent[0].retained);
    CHECK(strcmp(mqtt.sent[0].topic, "powerswitch/rtu01/response") == 0);
    CHECK(strncmp(mqtt.sent[0].payload, "STATE R1=ON", 11) == 0);
    mqtt.count = 0;
    receive("SET R1 OFF"); // NC maps load OFF to coil ON, unchanged existing logic.
    CHECK(hardware.coils[1] && strcmp(mqtt.sent[0].payload, "OK") == 0);
    transport.poll();
    CHECK(mqtt.count == 2 && strncmp(mqtt.sent[1].payload, "STATE R1=OFF", 12) == 0);
    mqtt.count = 0;
    char response[64], command[] = "SET R2 ON";
    execute(command, response, sizeof(response)); // Simulate the same handler called by TCP.
    transport.markStateDirty(); transport.poll();
    CHECK(mqtt.count == 1 && strstr(mqtt.sent[0].payload, "R2=ON"));
    mqtt.count = 0; testMillis += 1000; transport.poll();
    CHECK(mqtt.count == 0); // No duplicate retained state if nothing changed.
    receive("SET R2 OFF");
    CHECK(!hardware.coils[2] && strcmp(mqtt.sent[0].payload, "OK") == 0);
}
void test_invalid_payloads() {
    MqttTransport transport; setupSession(transport);
    auto& mqtt = *PubSubClient::instance;
    const unsigned before = hardware.writes;
    const char* bad[] = {"", " \r\n", "SET R1 ON\nSET R2 ON", "SET R1 ON\rSET R2 ON", "NOT A COMMAND"};
    for (auto text : bad) {
        mqtt.count = 0; receive(text);
        CHECK(mqtt.count == 1 && strcmp(mqtt.sent[0].payload, "ERR") == 0);
    }
    byte embedded[] = {'S','E','T',' ','R','1',' ','O','N',0,'x'};
    mqtt.count = 0; mqtt.receive("powerswitch/rtu01/command", embedded, sizeof(embedded));
    CHECK(mqtt.count == 1 && strcmp(mqtt.sent[0].payload, "ERR") == 0);
    byte oversized[64]; memset(oversized, 'A', sizeof(oversized));
    memcpy(oversized, "SET R1 ON", 9);
    mqtt.count = 0; mqtt.receive("powerswitch/rtu01/command", oversized, sizeof(oversized));
    CHECK(mqtt.count == 1 && strcmp(mqtt.sent[0].payload, "ERR") == 0);
    mqtt.count = 0;
    byte valid[] = {'S','E','T',' ','R','1',' ','O','N'};
    mqtt.receive("powerswitch/other/command", valid, sizeof(valid));
    CHECK(mqtt.count == 0 && hardware.writes == before);
    receive("GET CONFIG");
    CHECK(strncmp(mqtt.sent[0].payload, "CONFIG R1=NC R2=NO", 18) == 0);
}
void test_retry_and_reconnect() {
    MqttTransport transport;
    auto& mqtt = *PubSubClient::instance;
    mqtt.connectOk = false; testMillis = 0;
    transport.begin(execute); transport.poll();
    CHECK(mqtt.connects == 1);
    testMillis = 9999; transport.poll(); CHECK(mqtt.connects == 1);
    testMillis = 10000; transport.poll(); CHECK(mqtt.connects == 2);
    mqtt.connectOk = true; testMillis = 20000; transport.poll();
    CHECK(mqtt.connected() && mqtt.count == 2);
    mqtt.socket.stop(); mqtt.count = 0;
    testMillis = 30000; transport.poll();
    CHECK(mqtt.subscriptions == 2 && mqtt.count == 2);
    mqtt.socket.stop(); mqtt.subscribeOk = false; mqtt.count = 0;
    testMillis = 40000; transport.poll();
    CHECK(!mqtt.connected() && mqtt.count == 0);
    mqtt.subscribeOk = true; mqtt.publishOk = false;
    testMillis = 50000; transport.poll(); CHECK(!mqtt.connected());
    mqtt.publishOk = true; testMillis = 60000; transport.poll();
    CHECK(mqtt.connected());
    mqtt.publishOk = false; receive("GET STATE"); CHECK(!mqtt.connected());
}
void test_millis_wrap() {
    MqttTransport transport; auto& mqtt = *PubSubClient::instance;
    mqtt.connectOk = false; testMillis = 0xFFFFFF00UL;
    transport.begin(execute); transport.poll();
    testMillis += 9999UL; transport.poll(); CHECK(mqtt.connects == 1);
    testMillis += 1; transport.poll(); CHECK(mqtt.connects == 2);
}
void test_adc_publication() {
    MqttTransport transport;
    CHECK(!transport.publishAdc(0, 205)); // Offline: no stale data queued.
    setupSession(transport);
    auto& mqtt = *PubSubClient::instance;
    mqtt.count = 0;
    CHECK(transport.publishAdc(0, 205));
    CHECK(strcmp(mqtt.sent[0].topic, "powerswitch/rtu01/adc/A0") == 0);
    CHECK(strcmp(mqtt.sent[0].payload, "205") == 0 && !mqtt.sent[0].retained);
    mqtt.count = 0;
    CHECK(transport.publishAdc(7, 1023, MqttTransport::AdcMetric::Max));
    CHECK(strcmp(mqtt.sent[0].topic, "powerswitch/rtu01/adc/A7/max") == 0);
    CHECK(strcmp(mqtt.sent[0].payload, "1023") == 0);
    mqtt.count = 0;
    CHECK(transport.publishAdc(1, 0, MqttTransport::AdcMetric::Min));
    CHECK(strcmp(mqtt.sent[0].topic, "powerswitch/rtu01/adc/A1/min") == 0);
    CHECK(transport.publishAdc(1, 123, MqttTransport::AdcMetric::Average));
    CHECK(strcmp(mqtt.sent[1].topic, "powerswitch/rtu01/adc/A1/avg") == 0);
    mqtt.count = 0;
    CHECK(!transport.publishAdc(8, 100));
    CHECK(!transport.publishAdc(0, 1024));
    CHECK(!transport.publishAdc(0, 100, static_cast<MqttTransport::AdcMetric>(99)));
    CHECK(mqtt.count == 0);
    mqtt.publishOk = false;
    CHECK(!transport.publishAdc(0, 100) && !mqtt.connected());
    mqtt.publishOk = true; testMillis = 10000; transport.poll();
    CHECK(mqtt.connected());
    mqtt.count = 0;
    CHECK(transport.publishAdc(0, 101) && strcmp(mqtt.sent[0].payload, "101") == 0);
}
__attribute__((noinline)) void tests_done() { asm volatile("nop"); }
int main() {
    test_session_and_state(); test_invalid_payloads(); test_retry_and_reconnect(); test_millis_wrap();
    test_adc_publication();
    tests_done();
    for (;;) {}
}
