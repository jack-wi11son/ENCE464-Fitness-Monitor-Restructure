#include "fff.h"
#include "command_manager.h"

/**
 * This is a macro that allows us to perform
 * an operation on all the functions declared
 * in this mock at once for shorthand. The most
 * obvious use for this is reseting the fake 
 * objects all together in the setUp function.
 */
#define FFF_COMMAND_FAKES_LIST(FUNC) \
    FUNC(InitCommand)               \
    FUNC(TaskCommand)               \
    FUNC(StringToIDCommand)              \
    FUNC(SendCommand)              \


DECLARE_FAKE_VOID_FUNC(InitCommand);
DECLARE_FAKE_VOID_FUNC(TaskCommand, void*);
DECLARE_FAKE_VALUE_FUNC(bool, StringToIDCommand, const char*, command_t*);
DECLARE_FAKE_VALUE_FUNC(commandStatus_t, SendCommand, command_t);