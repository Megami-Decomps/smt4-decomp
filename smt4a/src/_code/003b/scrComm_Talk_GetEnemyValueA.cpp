#include "script/ScriptArgs.h"
#include "gamedata/NkmEnemyLookup.h"

extern "C" {

/* Script command: talkValueA of the demon in argument 0. */
u32 scrComm_Talk_GetEnemyValueA(void)
{
    scrSetResult(nkmEnemyFindById((u16)scrGetArg(0))->talkValueA);
    return 1;
}

} /* extern "C" */
