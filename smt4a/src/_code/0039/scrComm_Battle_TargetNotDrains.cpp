#include "battle/BtlSelectTarget.h"
#include "script/ScriptArgs.h"

/* AI script command: targets by BTL_TARGET_NOT_DRAINS, with argument 0. */
extern "C" s32 scrComm_Battle_TargetNotDrains(void)
{
    scrSelectTarget(BTL_TARGET_NOT_DRAINS, scrGetArg(0));
    return 1;
}
