#include "at_commands.h"
#include "at_command_parser.h"
#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

ATCommandParser atCommandParserSingleton = {
    .currentState = AT_Idle,
    .parsedCommand = &atCommandSingleton,
    .optionalPlusAllowed = true,
    .lastStatus = AT_ParserStatusInProgress
};

ATCommand atCommandSingleton = {
    .commandIndex = 0,
    .dataIndex = 0,
    .modifierIndex = 0
};

static void AT_CleanCommandToken(ATCommandParser *me)
{
    me->commandTokenIndex = 0;
    me->commandToken[0] = '\0';
}

static void AT_CleanNumberToken(ATCommandParser *me)
{
    me->numberTokenIndex = 0;
    me->numberToken[0] = '\0';
}

void AT_CleanCommand(ATCommand *command)
{
    command->commandIndex = 0;
    command->dataIndex = 0;
    command->modifierIndex = 0;
    for (uint8_t i = 0; i < AT_DATA_MAX_SIZE; i++) {
        command->data[i] = 0;
    }
}

static void AT_ResetInternal(ATCommandParser *me)
{
    me->prefixIndex = 0;
    me->expectingLineEnd = false;
    me->lastStatus = AT_ParserStatusInProgress;
    AT_CleanCommandToken(me);
    AT_CleanNumberToken(me);
    if (me->parsedCommand != NULL) {
        AT_CleanCommand(me->parsedCommand);
    }
}

static bool AT_IsLineEnding(ATCharacter currentCharacter)
{
    return currentCharacter == '\n' || currentCharacter == '\r';
}

static int8_t AT_FindModifierIndex(ATCharacter currentCharacter)
{
    for (uint8_t i = 0; i < AT_MODIFIER_LIST_MAX_SIZE; i++) {
        if (AT_ModifierList[i] == (uint8_t)currentCharacter) {
            return (int8_t)i;
        }
    }
    return -1;
}

static int8_t AT_FindCommandIndex(const ATCharacter *token)
{
    for (uint8_t i = 0; i < AT_COMMAND_LIST_MAX_SIZE; i++) {
        if (AT_CommandList[i].name != NULL && strcmp(AT_CommandList[i].name, token) == 0) {
            return (int8_t)i;
        }
    }
    return -1;
}

static bool AT_ParseInt16Token(const ATCharacter *token, int16_t *value)
{
    char *endPtr = NULL;
    long parsedValue = strtol(token, &endPtr, 10);
    if (token[0] == '\0' || endPtr == NULL || *endPtr != '\0') {
        return false;
    }
    if (parsedValue < INT16_MIN || parsedValue > INT16_MAX) {
        return false;
    }
    *value = (int16_t)parsedValue;
    return true;
}

static bool AT_FinishCurrentNumber(ATCommandParser *me)
{
    int16_t parsedValue = 0;
    if (me->parsedCommand == NULL) {
        return false;
    }
    if (me->parsedCommand->dataIndex >= AT_DATA_MAX_SIZE) {
        return false;
    }
    if (!AT_ParseInt16Token(me->numberToken, &parsedValue)) {
        return false;
    }

    me->parsedCommand->data[me->parsedCommand->dataIndex] = parsedValue;
    me->parsedCommand->dataIndex++;
    AT_CleanNumberToken(me);
    return true;
}

static bool AT_FinalizeCommand(ATCommandParser *me)
{
    if (me->parsedCommand == NULL) {
        return false;
    }
    if (me->parsedCommand->commandIndex >= AT_COMMAND_LIST_MAX_SIZE) {
        return false;
    }

    const ATCommandDefinition *definition = &AT_CommandList[me->parsedCommand->commandIndex];
    if (me->parsedCommand->modifierIndex == AT_ModifierAssign) {
        if (me->parsedCommand->dataIndex < definition->minArguments ||
            me->parsedCommand->dataIndex > definition->maxArguments) {
            return false;
        }
    } else {
        if (me->parsedCommand->dataIndex != 0u) {
            return false;
        }
    }

    if (me->callbackFn != NULL) {
        me->callbackFn(me->parsedCommand);
    }
    me->lastStatus = AT_ParserStatusParsed;
    return true;
}

void AT_Parser_Init(ATCommandParser *me, const ATCommandParserConfig *config)
{
    if (me == NULL || config == NULL) {
        return;
    }

    me->callbackFn = config->callbackFn;
    me->errorCallbackFn = config->errorCallbackFn;
    me->parsedCommand = config->parsedCommand;
    me->currentState = AT_Idle;
    me->optionalPlusAllowed = true;
    AT_ResetInternal(me);
}

void AT_Idle(ATCommandParser *me, ATCharacter currentCharacter)
{
    if (currentCharacter == 'A') {
        me->prefixIndex = 1u;
        me->currentState = AT_InitialParse;
    }
}

void AT_InitialParse(ATCommandParser *me, ATCharacter currentCharacter)
{
    if (me->prefixIndex == 1u && currentCharacter == 'T') {
        AT_CleanCommandToken(me);
        me->currentState = AT_CommandParse;
        return;
    }
    me->currentState = AT_Error;
}

void AT_CommandParse(ATCommandParser *me, ATCharacter currentCharacter)
{
    if (me->optionalPlusAllowed && me->commandTokenIndex == 0u && currentCharacter == '+') {
        return;
    }

    if (currentCharacter >= 'A' && currentCharacter <= 'Z') {
        if (me->commandTokenIndex >= AT_COMMAND_TOKEN_MAX_SIZE) {
            me->currentState = AT_Error;
            return;
        }
        me->commandToken[me->commandTokenIndex++] = currentCharacter;
        me->commandToken[me->commandTokenIndex] = '\0';
        return;
    }

    int8_t modifierIndex = AT_FindModifierIndex(currentCharacter);
    if (modifierIndex < 0 || me->commandTokenIndex == 0u || me->parsedCommand == NULL) {
        me->currentState = AT_Error;
        return;
    }

    int8_t commandIndex = AT_FindCommandIndex(me->commandToken);
    if (commandIndex < 0) {
        me->currentState = AT_Error;
        return;
    }

    const ATCommandDefinition *definition = &AT_CommandList[commandIndex];
    if ((definition->allowedModifiersMask & (1u << (uint8_t)modifierIndex)) == 0u) {
        me->currentState = AT_Error;
        return;
    }

    me->parsedCommand->commandIndex = (uint8_t)commandIndex;
    me->parsedCommand->modifierIndex = (uint8_t)modifierIndex;
    me->parsedCommand->dataIndex = 0u;
    me->expectingLineEnd = (modifierIndex == AT_ModifierQuery);
    AT_CleanNumberToken(me);

    if (me->expectingLineEnd) {
        me->currentState = AT_CommandModifierParse;
    } else {
        me->currentState = AT_DataParse;
    }
}

void AT_CommandModifierParse(ATCommandParser *me, ATCharacter currentCharacter)
{
    if (!AT_IsLineEnding(currentCharacter)) {
        me->currentState = AT_Error;
        return;
    }

    if (!AT_FinalizeCommand(me)) {
        me->currentState = AT_Error;
        return;
    }

    me->currentState = AT_Reset;
}

void AT_DataParse(ATCommandParser *me, ATCharacter currentCharacter)
{
    if (AT_IsLineEnding(currentCharacter)) {
        if (!AT_FinalizeCommand(me)) {
            me->currentState = AT_Error;
            return;
        }
        me->currentState = AT_Reset;
        return;
    }

    if (currentCharacter == '-' || (currentCharacter >= '0' && currentCharacter <= '9')) {
        if (me->numberTokenIndex >= AT_NUMBER_TOKEN_MAX_SIZE) {
            me->currentState = AT_Error;
            return;
        }
        me->numberToken[me->numberTokenIndex++] = currentCharacter;
        me->numberToken[me->numberTokenIndex] = '\0';
        me->currentState = AT_DataParseNumber;
        return;
    }

    me->currentState = AT_Error;
}

void AT_DataParseNumber(ATCommandParser *me, ATCharacter currentCharacter)
{
    if (currentCharacter >= '0' && currentCharacter <= '9') {
        if (me->numberTokenIndex >= AT_NUMBER_TOKEN_MAX_SIZE) {
            me->currentState = AT_Error;
            return;
        }
        me->numberToken[me->numberTokenIndex++] = currentCharacter;
        me->numberToken[me->numberTokenIndex] = '\0';
        return;
    }

    if (currentCharacter == ',' || AT_IsLineEnding(currentCharacter)) {
        if (!AT_FinishCurrentNumber(me)) {
            me->currentState = AT_Error;
            return;
        }

        if (currentCharacter == ',') {
            me->currentState = AT_DataParse;
            return;
        }

        if (!AT_FinalizeCommand(me)) {
            me->currentState = AT_Error;
            return;
        }
        me->currentState = AT_Reset;
        return;
    }

    me->currentState = AT_Error;
}

void AT_Error(ATCommandParser *me, ATCharacter currentCharacter)
{
    (void)currentCharacter;
    me->lastStatus = AT_ParserStatusError;
    if (me->errorCallbackFn != NULL) {
        me->errorCallbackFn();
    }
    me->currentState = AT_Reset;
}

void AT_Reset(ATCommandParser *me, ATCharacter currentCharacter)
{
    AT_ResetInternal(me);
    me->currentState = AT_Idle;
    me->currentState(me, currentCharacter);
}

ATParserStatus AT_TickerWithStatus(ATCommandParser *me, ATCharacter currentCharacter)
{
    me->currentState(me, currentCharacter);
    ATParserStatus status = me->lastStatus;
    if (status != AT_ParserStatusInProgress) {
        me->lastStatus = AT_ParserStatusInProgress;
    }
    return status;
}

void AT_Ticker(ATCommandParser *me, ATCharacter currentCharacter)
{
    (void)AT_TickerWithStatus(me, currentCharacter);
}
