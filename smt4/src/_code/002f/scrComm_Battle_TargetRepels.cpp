#include "battle/BtlSelectTarget.h"
#include "script/ScriptArgs.h"

/* AI script command: targets by BTL_TARGET_REPELS, with argument 0. */
extern "C" s32 scrComm_Battle_TargetRepels(void)
{
    scrSelectTarget(BTL_TARGET_REPELS, scrGetArg(0));
    return 1;
}
