#include "script/ScriptArgs.h"
#include "gamedata/NkmEnemyLookup.h"

extern "C" {

/* Script command: whether the demon in argument 0 has flag TALK_A (NkmEnemyFlag). */
u32 scrComm_Talk_GetEnemyFlagA(void)
{
    NkmEnemyRecord *record = nkmEnemyFindById((u16)scrGetArg(0));

    scrSetResult((record->flags & 0x3f) / NKM_ENEMY_TALK_A);
    return 1;
}

} /* extern "C" */
