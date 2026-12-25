#include "battle/BtlSelectTarget.h"
#include "script/ScriptArgs.h"

/* AI script command: targets by BTL_TARGET_HP_PERCENT, with argument 0. */
extern "C" s32 scrComm_Battle_TargetHpPercent(void)
{
    scrSelectTarget(BTL_TARGET_HP_PERCENT, scrGetArg(0));
    return 1;
}
