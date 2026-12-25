#include "script/ScriptArgs.h"
#include "gamedata/NkmEnemyLookup.h"

extern "C" {

/* Script command: talkValueB of the demon in argument 0. */
u32 scrComm_Talk_GetEnemyValueB(void)
{
    scrSetResult(nkmEnemyFindById((u16)scrGetArg(0))->talkValueB);
    return 1;
}

} /* extern "C" */
