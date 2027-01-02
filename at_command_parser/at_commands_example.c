#include "at_commands.h"
#include <stdint.h>

const ATCommandDefinition AT_CommandList[AT_COMMAND_LIST_MAX_SIZE] = {
    {
        .name = "LEDSTATE",
        .minArguments = 1,
        .maxArguments = 1,
        .allowedModifiersMask = (1u << AT_ModifierAssign) | (1u << AT_ModifierQuery)
    },
    {
        .name = "LEDPULSE",
        .minArguments = 3,
        .maxArguments = 3,
        .allowedModifiersMask = (1u << AT_ModifierAssign) | (1u << AT_ModifierQuery)
    }
};

const uint8_t AT_ModifierList[AT_MODIFIER_LIST_MAX_SIZE] = {
    '=',
    '?'
};