#include "script/ScriptArgs.h"
#include "battle/BtlTalkModule.h"

extern "C" {

/* Script command: how the talk ends: target, event and outcome (battle/btlTalk.h), taken over when the script ends. */
u32 scrComm_Talk_SetResult(void)
{
    g_btlTalk->result.outcome = 0;
    g_btlTalk->result.event = 0;
    g_btlTalk->result.target = 0;
    s32 target = scrGetArg(0);
    s32 event = scrGetArg(1);
    s32 outcome = scrGetArg(2);
    g_btlTalk->result.outcome = outcome;
    g_btlTalk->result.event = event;
    g_btlTalk->result.target = target;
    return 1;
}

} /* extern "C" */
