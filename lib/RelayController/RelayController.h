#ifndef RELAY_CONTROLLER_H
#define RELAY_CONTROLLER_H

#include <Arduino.h>
#include <RelayModel.h>
#include <RelayBoard.h>

/**
 * @brief Контроллер команд реле.
 */
class RelayController
{
public:

    RelayController(
        RelayModel& model,
        RelayBoard& board);

    void begin();

    void executeCommand(
        const char* command,
        char* response,
        size_t responseSize);

private:

    RelayModel& _model;
    RelayBoard& _board;

    bool setRelay(
        uint8_t relayNumber,
        bool state);

    bool toggleRelay(
        uint8_t relayNumber);

    bool getRelayStateSafe(
        uint8_t relayIndex);

    void setAll(
        bool state);

    bool parseRelayNumber(
        const char* relayText,
        uint8_t* relayNumber);

    const char* stateToText(
        bool state);

    void writeRelaysResponse(
        char* response,
        size_t responseSize);
};

#endif