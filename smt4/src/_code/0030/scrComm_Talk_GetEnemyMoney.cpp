#include "script/ScriptArgs.h"
#include "gamedata/NkmEnemyLookup.h"

extern "C" {

/* Script command: the money of the demon in argument 0. */
u32 scrComm_Talk_GetEnemyMoney(void)
{
    scrSetResult(nkmEnemyFindById((u16)scrGetArg(0))->money);
    return 1;
}

} /* extern "C" */
