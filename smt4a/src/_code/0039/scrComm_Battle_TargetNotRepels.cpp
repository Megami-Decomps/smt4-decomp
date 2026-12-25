#include "battle/BtlSelectTarget.h"
#include "script/ScriptArgs.h"

/* AI script command: targets by BTL_TARGET_NOT_REPELS, with argument 0. */
extern "C" s32 scrComm_Battle_TargetNotRepels(void)
{
    scrSelectTarget(BTL_TARGET_NOT_REPELS, scrGetArg(0));
    return 1;
}
