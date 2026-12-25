#include "battle/BtlMainAccess.h"
#include "common.h"
#include "script/ScriptArgs.h"

extern "C" {


u32 scrComm_Battle_GetPressTurns(void)
{
    BtlMainState *btl = btlGetMainState();

    scrSetResult((int)btl->pressTurns.total);
    return 1;
}

} /* extern "C" */
