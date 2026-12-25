#include "battle/BtlSelectTarget.h"
#include "script/ScriptArgs.h"

/* AI script command: targets by BTL_TARGET_NOT_NORMAL, with argument 0. */
extern "C" s32 scrComm_Battle_TargetNotNormal(void)
{
    scrSelectTarget(BTL_TARGET_NOT_NORMAL, scrGetArg(0));
    return 1;
}
