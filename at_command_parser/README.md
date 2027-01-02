# AT Command Parser

Character-by-character AT command parser for embedded C (C99+). The parser consumes one input byte at a time and emits parsed command payloads through callbacks.

## Features

- **Streaming parser** - feed one character per call
- **Finite-state parsing** - prefix, command, modifier, and numeric data stages
- **Table-driven command matching** - plain-text command names with per-command metadata
- **Parsed-command callback** - delivers command index, modifier index, and data array
- **Error callback** - called on invalid syntax
- **Optional status polling** - one-byte API can return `in progress` / `parsed` / `error`
- **C++ compatible** - parser header guarded with `extern "C"`

## Files

| File | Description |
|------|-------------|
| `at_command_parser.h` | Parser types, singleton declarations, and API |
| `at_command_parser.c` | Parser implementation |
| `at_commands_example.h/.c` | Example command/modifier tables (optional reference) |

## Required Command Definition Header

`at_command_parser.h` includes `at_commands.h`, which is not supplied as a concrete file in this repository. Provide your own `at_commands.h`, or reuse/adapt `at_commands_example.h/.c`.

Expected definitions:

- `AT_COMMAND_LIST_MAX_SIZE`
- `AT_MODIFIER_LIST_MAX_SIZE`
- `AT_ModifierAssign`, `AT_ModifierQuery` (modifier enum values)
- `ATCommandDefinition` table entries in `AT_CommandList[]`:
  - `name`
  - `minArguments`
  - `maxArguments`
  - `allowedModifiersMask`
- `AT_ModifierList[]`

## Public Structures

```c
typedef struct ATCommandStruct {
    uint8_t commandIndex;
    uint8_t modifierIndex;
    int16_t data[AT_DATA_MAX_SIZE];
    uint8_t dataIndex;
} ATCommand;
```

`ATCommand` carries indexed results; command/modifier meaning is defined by your `AT_CommandList` and `AT_ModifierList`.

## API Reference

### `AT_Ticker()`

```c
void AT_Ticker(ATCommandParser *me, ATCharacter currentCharacter);
```

Feeds one input character to the parser state machine.

### `AT_TickerWithStatus()`

```c
ATParserStatus AT_TickerWithStatus(ATCommandParser *me, ATCharacter currentCharacter);
```

Feeds one input character and returns:

- `AT_ParserStatusInProgress`
- `AT_ParserStatusParsed`
- `AT_ParserStatusError`

## Expected Input Shape

Supported frame format:

```text
AT[+]<COMMAND><MODIFIER><DATA>\r or \n
```

Examples (depending on your command table):

- `ATLEDSTATE=1\r`
- `ATLEDPULSE=100,100,10\n`
- `ATLEDSTATE?\r`

## Initialization Notes

The implementation provides globals:

- `atCommandParserSingleton`
- `atCommandSingleton`

Assign callbacks before use:

- `atCommandParserSingleton.callbackFn`
- `atCommandParserSingleton.errorCallbackFn`

or initialize explicitly:

```c
ATCommandParserConfig config = {
    .callbackFn = OnParsed,
    .errorCallbackFn = OnError,
    .parsedCommand = &atCommandSingleton
};
AT_Parser_Init(&atCommandParserSingleton, &config);
```

## Usage Example

```c
#include "at_command_parser/at_command_parser.h"

static void OnParsed(ATCommand *cmd) { (void)cmd; }
static void OnError(void) { }

void Parser_Init(void)
{
    atCommandParserSingleton.callbackFn = OnParsed;
    atCommandParserSingleton.errorCallbackFn = OnError;
}

void UART_RxByte(char c)
{
    AT_Ticker(&atCommandParserSingleton, c);
}
```

## Limits

- Command token length: `AT_COMMAND_TOKEN_MAX_SIZE` (16)
- Number token length: `AT_NUMBER_TOKEN_MAX_SIZE` (8)
- Data slots per command: `AT_DATA_MAX_SIZE` (10)

## Requirements

- **C standard:** C99 or later
- **No heap allocation**
- **No OS dependencies**
- User must provide a matching command-definition module

## License

Licensed under the [Apache License, Version 2.0](../LICENSE).
