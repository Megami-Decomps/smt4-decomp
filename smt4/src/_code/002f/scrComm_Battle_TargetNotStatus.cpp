#include "battle/BtlSelectTarget.h"
#include "script/ScriptArgs.h"

/* AI script command: targets by BTL_TARGET_NOT_STATUS, with argument 0. */
extern "C" u32 scrComm_Battle_TargetNotStatus(void)
{
    scrSelectTarget(BTL_TARGET_NOT_STATUS, scrGetArg(0));
    return 1;
}
