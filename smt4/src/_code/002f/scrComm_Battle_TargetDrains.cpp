#include "battle/BtlSelectTarget.h"
#include "script/ScriptArgs.h"

/* AI script command: targets by BTL_TARGET_DRAINS, with argument 0. */
extern "C" u32 scrComm_Battle_TargetDrains(void)
{
    scrSelectTarget(BTL_TARGET_DRAINS, scrGetArg(0));
    return 1;
}
