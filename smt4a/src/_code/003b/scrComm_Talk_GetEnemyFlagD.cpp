#include "script/ScriptArgs.h"
#include "gamedata/NkmEnemyLookup.h"

extern "C" {

/* Script command: whether the demon in argument 0 has flag TALK_D (NkmEnemyFlag). */
u32 scrComm_Talk_GetEnemyFlagD(void)
{
    NkmEnemyRecordA *record = nkmEnemyFindById((u16)scrGetArg(0));

    scrSetResult((record->flags & 0x3f) / NKM_ENEMY_A_TALK_D);
    return 1;
}

} /* extern "C" */
