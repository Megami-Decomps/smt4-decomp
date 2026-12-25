#include "script/ScriptArgs.h"
#include "gamedata/NkmEnemyLookup.h"

extern "C" {

/* Script command: the experience a talk with the demon in argument 0 pays. */
u32 scrComm_Talk_GetEnemyExperience(void)
{
    scrSetResult(nkmEnemyFindById((u16)scrGetArg(0))->experience >> 2);
    return 1;
}

} /* extern "C" */
