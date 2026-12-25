#include "battle/BtlTalkModule.h"
#include "script/ScriptArgs.h"

extern "C" {

/* Script command: loads the messages of the tone in argument 0; 0 (called again) until they are in. */
u32 scrComm_Talk_LoadTone(void)
{
    return btlTalkLoadTone(g_btlTalk, scrGetArg(0)) != 0;
}

} /* extern "C" */
