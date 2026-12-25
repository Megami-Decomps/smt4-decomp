#include "battle/BtlSelectTarget.h"
#include "script/ScriptArgs.h"

/* AI script command: targets by BTL_TARGET_ID, with argument 0. */
extern "C" s32 scrComm_Battle_TargetId(void)
{
    scrSelectTarget(BTL_TARGET_ID, scrGetArg(0));
    return 1;
}
