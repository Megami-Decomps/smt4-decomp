#include "battle/BtlSelectTarget.h"
#include "script/ScriptArgs.h"

/* AI script command: targets by BTL_TARGET_SLOT_FLAG, with argument 0. */
extern "C" s32 scrComm_Battle_TargetSlotFlag(void)
{
    scrSelectTarget(BTL_TARGET_SLOT_FLAG, scrGetArg(0));
    return 1;
}
