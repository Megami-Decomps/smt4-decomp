#include "battle/BtlSelectTarget.h"
#include "script/ScriptArgs.h"

/* AI script command: targets by BTL_TARGET_RESISTS, with argument 0. */
extern "C" s32 scrComm_Battle_TargetResists(void)
{
    scrSelectTarget(BTL_TARGET_RESISTS, scrGetArg(0));
    return 1;
}
