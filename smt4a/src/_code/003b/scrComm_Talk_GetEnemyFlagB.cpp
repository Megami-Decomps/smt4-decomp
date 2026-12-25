#include "script/ScriptArgs.h"
#include "gamedata/NkmEnemyLookup.h"

extern "C" {

/* Script command: whether the demon in argument 0 has flag TALK_B (NkmEnemyFlag). */
u32 scrComm_Talk_GetEnemyFlagB(void)
{
    NkmEnemyRecordA *record = nkmEnemyFindById((u16)scrGetArg(0));

    scrSetResult((record->flags & 0xf) / NKM_ENEMY_A_TALK_B);
    return 1;
}

} /* extern "C" */
