#include "command_manager_mock.h"

DEFINE_FAKE_VOID_FUNC(InitCommand);
DEFINE_FAKE_VOID_FUNC(TaskCommand, void*);
DEFINE_FAKE_VALUE_FUNC(bool, StringToIDCommand, const char*, command_t*);
DEFINE_FAKE_VALUE_FUNC(commandStatus_t, SendCommand, command_t);
