#include "battle/BtlSelectTarget.h"
#include "script/ScriptArgs.h"

/* AI script command: targets by BTL_TARGET_NULLS, with argument 0. */
extern "C" s32 scrComm_Battle_TargetNulls(void)
{
    scrSelectTarget(BTL_TARGET_NULLS, scrGetArg(0));
    return 1;
}
