#ifndef AT_COMMANDS_H
#define AT_COMMANDS_H

#define AT_COMMAND_LIST_MAX_SIZE 2
#define AT_MODIFIER_LIST_MAX_SIZE 2

#include <stdint.h>

typedef enum {
    AT_ModifierAssign = 0,
    AT_ModifierQuery,
    AT_ModifierCount
} ATModifierKind;

typedef struct {
    const char *name;
    uint8_t minArguments;
    uint8_t maxArguments;
    uint8_t allowedModifiersMask;
} ATCommandDefinition;

extern const ATCommandDefinition AT_CommandList[AT_COMMAND_LIST_MAX_SIZE];
extern const uint8_t AT_ModifierList[AT_MODIFIER_LIST_MAX_SIZE];

#endif /*AT_COMMANDS_H*/