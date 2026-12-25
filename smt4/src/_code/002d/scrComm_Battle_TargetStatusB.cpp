#include "battle/BtlSelectTarget.h"
#include "script/ScriptArgs.h"

/* AI script command: targets by BTL_TARGET_STATUS, with argument 0. */
extern "C" s32 scrComm_Battle_TargetStatusB(void)
{
    scrSelectTarget(BTL_TARGET_STATUS, scrGetArg(0));
    return 1;
}
