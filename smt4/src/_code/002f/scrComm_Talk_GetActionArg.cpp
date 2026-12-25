#include "script/ScriptArgs.h"
#include "battle/BtlTalkModule.h"

extern "C" {

/* Script command: the argument of the action that opened the talk. */
u32 scrComm_Talk_GetActionArg(void)
{
    scrSetResult(g_btlTalk->actionArg);
    return 1;
}

} /* extern "C" */
