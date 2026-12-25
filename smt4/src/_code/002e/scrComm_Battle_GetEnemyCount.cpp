#include "battle/BtlMainAccess.h"
#include "common.h"
#include "script/ScriptArgs.h"


extern "C" {

/* Script command: sets the result to the number of active enemies. */
s32 scrComm_Battle_GetEnemyCount(void)
{
    scrSetResult(btlGetMainState()->activeCount.enemies);
    return 1;
}
}
