#include "battle/BtlSelectTarget.h"
#include "script/ScriptArgs.h"

/* AI script command: targets by BTL_TARGET_CAN_HURT, with argument 0. */
extern "C" s32 scrComm_Battle_TargetCanHurt(void)
{
    scrSelectTarget(BTL_TARGET_CAN_HURT, scrGetArg(0));
    return 1;
}
