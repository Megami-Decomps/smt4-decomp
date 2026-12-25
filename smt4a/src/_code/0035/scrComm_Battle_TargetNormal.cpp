#include "battle/BtlSelectTarget.h"
#include "script/ScriptArgs.h"

/* AI script command: targets by BTL_TARGET_NORMAL, with argument 0. */
extern "C" s32 scrComm_Battle_TargetNormal(void)
{
    scrSelectTarget(BTL_TARGET_NORMAL, scrGetArg(0));
    return 1;
}
