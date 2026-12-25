#include "battle/BtlSelectTarget.h"
#include "script/ScriptArgs.h"

/* AI script command: targets by BTL_TARGET_WEAK_OR_NORMAL, with argument 0. */
extern "C" s32 scrComm_Battle_TargetWeakOrNormal(void)
{
    scrSelectTarget(BTL_TARGET_WEAK_OR_NORMAL, scrGetArg(0));
    return 1;
}
