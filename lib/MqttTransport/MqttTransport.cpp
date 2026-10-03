#include <SerialDiagnostics.h>
#include "MqttTransport.h"
#if POWER_MQTT_ENABLED
#include <string.h>
#include <avr/pgmspace.h>

static_assert(MQTT_MAX_PACKET_SIZE >= 128, "MQTT packet buffer must fit topics, will and commands");
MqttTransport* MqttTransport::_instance = nullptr;

namespace {
bool whitespace(byte c) { return c == ' ' || c == '\t' || c == '\r' || c == '\n'; }
bool copyCommand(const byte* payload, unsigned int length, char* command) {
    // Reject rather than truncate: a truncated actuator command must never execute.
    if (!payload || !length || length >= MqttConfig::TextCapacity) return false;
    unsigned int start = 0, end = length;
    while (start < end && whitespace(payload[start])) ++start;
    while (end > start && whitespace(payload[end - 1])) --end;
    if (start == end) return false;
    for (unsigned int i = start; i < end; ++i) {
        if (payload[i] == 0 || payload[i] == '\r' || payload[i] == '\n') return false;
    }
    memcpy(command, payload + start, end - start);
    command[end - start] = '\0';
    return true;
}
}

MqttTransport::MqttTransport()
    : _mqtt(_socket), _handler(nullptr), _lastAttempt(0), _lastStateCheck(0),
      _attempted(false), _stateDirty(true), _wasConnected(false) {
    _lastState[0] = '\0';
}

void MqttTransport::begin(CommandHandler handler) {
    _handler = handler;
    _instance = this;
    _socket.setConnectionTimeout(MqttConfig::ConnectTimeoutMs);
    _mqtt.setServer(IPAddress(MqttConfig::BrokerIp[0], MqttConfig::BrokerIp[1],
                              MqttConfig::BrokerIp[2], MqttConfig::BrokerIp[3]), MqttConfig::BrokerPort);
    _mqtt.setCallback(callback);
    _mqtt.setKeepAlive(MqttConfig::KeepAliveSeconds);
    _mqtt.setSocketTimeout(MqttConfig::SocketTimeoutSeconds);
}

bool MqttTransport::connect() {
    if (!_mqtt.connect(MqttConfig::ClientId, MqttConfig::AvailabilityTopic, 1, true, "offline")) {
#if POWER_STATUS_LOG_ENABLED
        char line[28];
        snprintf_P(line, sizeof(line), PSTR("MQTT CONNECT FAILED: %d"), _mqtt.state());
        StatusDiagnostics::writeLine(line);
#endif
        POWER_LOG(DiagnosticSerial.print(F("MQTT CONNECT FAILED: ")));
        POWER_LOG(DiagnosticSerial.println(_mqtt.state()));
        return false;
    }
    if (!_mqtt.subscribe(MqttConfig::CommandTopic) ||
        !_mqtt.publish(MqttConfig::AvailabilityTopic, "online", true)) {
        // No graceful DISCONNECT: let the broker deliver the registered offline will.
        _socket.stop();
#if POWER_STATUS_LOG_ENABLED
        StatusDiagnostics::writeLine_P(PSTR("MQTT SUBSCRIBE/PUBLISH FAIL"));
#endif
        return false;
    }
    _lastState[0] = '\0'; // Always refresh retained state after reconnect.
    _stateDirty = true;
    _wasConnected = true;
#if POWER_STATUS_LOG_ENABLED
    StatusDiagnostics::writeLine_P(PSTR("MQTT CONNECTED"));
#endif
    POWER_LOG(DiagnosticSerial.println(F("MQTT CONNECTED")));
    return true;
}

void MqttTransport::poll() {
    if (!_handler) return;
    if (!_mqtt.connected()) {
        if (_wasConnected) {
#if POWER_STATUS_LOG_ENABLED
            StatusDiagnostics::writeLine_P(PSTR("MQTT DISCONNECTED"));
#endif
            _wasConnected = false;
        }
        if (_attempted && millis() - _lastAttempt < MqttConfig::RetryIntervalMs) return;
        _attempted = true;
        const bool ready = connect();
        _lastAttempt = millis(); // Retry interval starts after the bounded connection attempt.
        if (!ready) return;
    }
    if (!_mqtt.loop()) {
#if POWER_STATUS_LOG_ENABLED
        StatusDiagnostics::writeLine_P(PSTR("MQTT DISCONNECTED"));
#endif
        _wasConnected = false;
        return;
    }
    if (_stateDirty || millis() - _lastStateCheck >= MqttConfig::StateIntervalMs) {
        publishState();
    }
}

void MqttTransport::markStateDirty() { _stateDirty = true; }

bool MqttTransport::publishAdc(uint8_t channel, uint16_t value, AdcMetric metric) {
    if (channel > 7 || value > 1023 || !_mqtt.connected()) return false;
    const char* suffix;
    switch (metric) {
        case AdcMetric::Raw: suffix = ""; break;
        case AdcMetric::Min: suffix = "/min"; break;
        case AdcMetric::Max: suffix = "/max"; break;
        case AdcMetric::Average: suffix = "/avg"; break;
        default: return false;
    }
    char topic[56];
    char payload[5];
    snprintf_P(topic, sizeof(topic), PSTR("powerswitch/%s/adc/A%u%s"), MQTT_DEVICE_ID,
             static_cast<unsigned>(channel), suffix);
    snprintf_P(payload, sizeof(payload), PSTR("%u"), value);
    // Measurements are live data; never leave a stale retained value at the broker.
    if (_mqtt.publish(topic, payload, false)) return true;
    _socket.stop();
    return false;
}

void MqttTransport::callback(char* topic, byte* payload, unsigned int length) {
    if (_instance) _instance->receive(topic, payload, length);
}

void MqttTransport::receive(char* topic, byte* payload, unsigned int length) {
    if (!_handler || strcmp(topic, MqttConfig::CommandTopic) != 0) return;
    char command[MqttConfig::TextCapacity] = {};
    char response[MqttConfig::TextCapacity] = "ERR";
    if (copyCommand(payload, length, command)) {
        _handler(command, response, sizeof(response));
        response[sizeof(response) - 1] = '\0';
        _stateDirty = true;
    }
    // Neither response nor command aliases PubSubClient's shared receive/write buffer.
    if (!_mqtt.publish(MqttConfig::ResponseTopic, response, false)) _socket.stop();
}

void MqttTransport::publishState() {
    char command[] = "GET STATE";
    char state[MqttConfig::TextCapacity] = {};
    _handler(command, state, sizeof(state));
    state[sizeof(state) - 1] = '\0';
    _lastStateCheck = millis();
    _stateDirty = false;
    if (strcmp(state, _lastState) == 0) return;
    if (_mqtt.publish(MqttConfig::StateTopic, state, true)) {
        strcpy(_lastState, state);
    } else {
        _socket.stop();
    }
}
#endif
