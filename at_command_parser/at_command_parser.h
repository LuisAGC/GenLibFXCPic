#include "at_commands.h"
#include <stdint.h>
#include <stdbool.h>

#ifndef AT_COMMAND_PARSER_H
#define AT_COMMAND_PARSER_H


#ifdef __cplusplus
extern "C" {
#endif

    #define AT_COMMAND_TOKEN_MAX_SIZE 16
    #define AT_NUMBER_TOKEN_MAX_SIZE 8
    #define AT_DATA_MAX_SIZE 10

    typedef struct ATCommandParserStruct ATCommandParser;
    typedef struct ATCommandStruct ATCommand;
    typedef char ATCharacter;

    typedef enum {
        AT_ParserStatusInProgress = 0,
        AT_ParserStatusParsed,
        AT_ParserStatusError
    } ATParserStatus;

    typedef void (*ATCommandParserStateFn)(ATCommandParser *me, ATCharacter currentCharacter);
    typedef void (*ATCommandParsedCallbackFn)(ATCommand *command);
    typedef void (*ATCommandErrorCallbackFn)(void);

    typedef struct {
        ATCommandParsedCallbackFn callbackFn;
        ATCommandErrorCallbackFn errorCallbackFn;
        ATCommand *parsedCommand;
    } ATCommandParserConfig;

    struct ATCommandParserStruct {
        ATCommandParserStateFn currentState;
        ATCommandParsedCallbackFn callbackFn;
        ATCommandErrorCallbackFn errorCallbackFn;
        ATCommand *parsedCommand;
        ATCharacter commandToken[AT_COMMAND_TOKEN_MAX_SIZE + 1];
        uint8_t commandTokenIndex;
        ATCharacter numberToken[AT_NUMBER_TOKEN_MAX_SIZE + 1];
        uint8_t numberTokenIndex;
        uint8_t prefixIndex;
        bool expectingLineEnd;
        bool optionalPlusAllowed;
        ATParserStatus lastStatus;
    };

    struct ATCommandStruct {
        uint8_t commandIndex;
        uint8_t modifierIndex;
        int16_t data[AT_DATA_MAX_SIZE];
        uint8_t dataIndex;
    };

    extern ATCommandParser atCommandParserSingleton;
    extern ATCommand atCommandSingleton;

    void AT_Parser_Init(ATCommandParser *me, const ATCommandParserConfig *config);

    void AT_Idle(ATCommandParser *me, ATCharacter currentCharacter);
    void AT_InitialParse(ATCommandParser *me, ATCharacter currentCharacter);
    void AT_CommandParse(ATCommandParser *me, ATCharacter currentCharacter);
    void AT_CommandModifierParse(ATCommandParser *me, ATCharacter currentCharacter);
    void AT_DataParse(ATCommandParser *me, ATCharacter currentCharacter);
    void AT_DataParseNumber(ATCommandParser *me, ATCharacter currentCharacter);
    void AT_Error(ATCommandParser *me, ATCharacter currentCharacter);
    void AT_Reset(ATCommandParser *me, ATCharacter currentCharacter);

    ATParserStatus AT_TickerWithStatus(ATCommandParser *me, ATCharacter currentCharacter);
    void AT_Ticker(ATCommandParser *me, ATCharacter currentCharacter);



#ifdef __cplusplus
}
#endif

#endif /*AT_COMMAND_PARSER_H*/