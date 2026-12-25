#include "script/ScriptArgs.h"
#include "gamedata/NkmEnemyLookup.h"

extern "C" {

/* Script command: whether the demon in argument 0 has flag TALK_D (NkmEnemyFlag). */
u32 scrComm_Talk_GetEnemyFlagD(void)
{
    scrSetResult((nkmEnemyFindById((u16)scrGetArg(0))->flags >> 8) & 1);
    return 1;
}

} /* extern "C" */
