#include "script/ScriptArgs.h"
#include "gamedata/NkmEnemyLookup.h"

extern "C" {

/* Script command: whether the demon in argument 0 has flag TALK_C (NkmEnemyFlag). */
u32 scrComm_Talk_GetEnemyFlagC(void)
{
    NkmEnemyRecordA *record = nkmEnemyFindById((u16)scrGetArg(0));

    scrSetResult((record->flags & 0x1f) / NKM_ENEMY_A_TALK_C);
    return 1;
}

} /* extern "C" */
