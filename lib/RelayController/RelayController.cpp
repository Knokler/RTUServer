#include "RelayController.h"

#include <stdio.h>
#include <string.h>

RelayController::RelayController(
    RelayModel& model,
    RelayBoard& board)
    : _model(model),
      _board(board)
{
}

void RelayController::begin()
{
    _model.begin();
    _board.begin();

    setAll(false);
}

void RelayController::executeCommand(
    const char* command,
    char* response,
    size_t responseSize)
{
    if (command == NULL ||
        response == NULL ||
        responseSize == 0)
    {
        return;
    }

    if (strcmp(command, "PING") == 0)
    {
        snprintf(
            response,
            responseSize,
            "OK PONG");

        return;
    }

    if (strcmp(command, "GET INFO") == 0)
    {
        snprintf(
            response,
            responseSize,
            "OK INFO DEVICE=NET_POWER_RTU FW=0.1 HW=NANO_ENC28J60 RELAYS=4");

        return;
    }

    if (strcmp(command, "GET HEALTH") == 0)
    {
        snprintf(
            response,
            responseSize,
            "OK HEALTH SWITCHES=%lu",
            _model.getSwitchCounter());

        return;
    }

    if (strcmp(command, "GET RELAYS") == 0)
    {
        writeRelaysResponse(
            response,
            responseSize);

        return;
    }

    if (strcmp(command, "SET ALL ON") == 0)
    {
        setAll(true);

        snprintf(
            response,
            responseSize,
            "OK ALL ON");

        return;
    }

    if (strcmp(command, "SET ALL OFF") == 0)
    {
        setAll(false);

        snprintf(
            response,
            responseSize,
            "OK ALL OFF");

        return;
    }

    if (strncmp(command, "SET ", 4) == 0)
    {
        char relayText[4] = { 0 };
        char stateTextBuffer[8] = { 0 };

        int parsed =
            sscanf(
                command,
                "SET %3s %7s",
                relayText,
                stateTextBuffer);

        if (parsed != 2)
        {
            snprintf(
                response,
                responseSize,
                "ERR INVALID SET COMMAND");

            return;
        }

        uint8_t relayNumber = 0;

        if (!parseRelayNumber(
                relayText,
                &relayNumber))
        {
            snprintf(
                response,
                responseSize,
                "ERR INVALID RELAY");

            return;
        }

        bool state = false;

        if (strcmp(stateTextBuffer, "ON") == 0)
        {
            state = true;
        }
        else if (strcmp(stateTextBuffer, "OFF") == 0)
        {
            state = false;
        }
        else
        {
            snprintf(
                response,
                responseSize,
                "ERR INVALID STATE");

            return;
        }

        if (!setRelay(
                relayNumber,
                state))
        {
            snprintf(
                response,
                responseSize,
                "ERR SET FAILED");

            return;
        }

        snprintf(
            response,
            responseSize,
            "OK R%u %s",
            relayNumber,
            stateToText(state));

        return;
    }

    if (strncmp(command, "TOGGLE ", 7) == 0)
    {
        char relayText[4] = { 0 };

        int parsed =
            sscanf(
                command,
                "TOGGLE %3s",
                relayText);

        if (parsed != 1)
        {
            snprintf(
                response,
                responseSize,
                "ERR INVALID TOGGLE COMMAND");

            return;
        }

        uint8_t relayNumber = 0;

        if (!parseRelayNumber(
                relayText,
                &relayNumber))
        {
            snprintf(
                response,
                responseSize,
                "ERR INVALID RELAY");

            return;
        }

        if (!toggleRelay(relayNumber))
        {
            snprintf(
                response,
                responseSize,
                "ERR TOGGLE FAILED");

            return;
        }

        uint8_t relayIndex =
            relayNumber - 1;

        snprintf(
            response,
            responseSize,
            "OK R%u %s",
            relayNumber,
            stateToText(
                getRelayStateSafe(relayIndex)));

        return;
    }

    snprintf(
        response,
        responseSize,
        "ERR UNKNOWN COMMAND");
}

bool RelayController::setRelay(
    uint8_t relayNumber,
    bool state)
{
    if (relayNumber < 1 ||
        relayNumber > _model.getRelayCount())
    {
        return false;
    }

    uint8_t relayIndex =
        relayNumber - 1;

    if (!_model.setRelayState(
            relayIndex,
            state))
    {
        return false;
    }

    _board.setRelay(
        relayIndex,
        state);

    return true;
}

bool RelayController::toggleRelay(
    uint8_t relayNumber)
{
    if (relayNumber < 1 ||
        relayNumber > _model.getRelayCount())
    {
        return false;
    }

    uint8_t relayIndex =
        relayNumber - 1;

    bool currentState =
        getRelayStateSafe(relayIndex);

    bool newState =
        !currentState;

    return setRelay(
        relayNumber,
        newState);
}

bool RelayController::getRelayStateSafe(
    uint8_t relayIndex)
{
    bool state = false;

    _model.getRelayState(
        relayIndex,
        state);

    return state;
}

void RelayController::setAll(
    bool state)
{
    for (uint8_t relayNumber = 1;
         relayNumber <= _model.getRelayCount();
         relayNumber++)
    {
        setRelay(
            relayNumber,
            state);
    }
}

bool RelayController::parseRelayNumber(
    const char* relayText,
    uint8_t* relayNumber)
{
    if (relayText == NULL ||
        relayNumber == NULL)
    {
        return false;
    }

    if (relayText[0] != 'R')
    {
        return false;
    }

    if (relayText[1] < '1' ||
        relayText[1] > '4')
    {
        return false;
    }

    if (relayText[2] != '\0')
    {
        return false;
    }

    *relayNumber =
        relayText[1] - '0';

    return true;
}

const char* RelayController::stateToText(
    bool state)
{
    return state
        ? "ON"
        : "OFF";
}

void RelayController::writeRelaysResponse(
    char* response,
    size_t responseSize)
{
    snprintf(
        response,
        responseSize,
        "OK RELAYS R1=%s R2=%s R3=%s R4=%s",
        stateToText(getRelayStateSafe(0)),
        stateToText(getRelayStateSafe(1)),
        stateToText(getRelayStateSafe(2)),
        stateToText(getRelayStateSafe(3)));
}