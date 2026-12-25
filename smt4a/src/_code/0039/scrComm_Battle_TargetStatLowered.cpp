#include "battle/BtlSelectTarget.h"
#include "script/ScriptArgs.h"

extern "C" {

/* AI script command: targets by BTL_TARGET_STAT_LOWERED; argument 0 numbers the battle stats a skill can change. */
s32 scrComm_Battle_TargetStatLowered(void)
{
    s32 slot = scrGetArg(0);
    s32 index = 0;

    if (slot == 0) {
        index = 7;
    } else if (slot == 1) {
        index = 8;
    } else if (slot == 2) {
        index = 10;
    } else if (slot == 3) {
        index = 0xB;
    }

    scrSelectTarget(BTL_TARGET_STAT_LOWERED, index);
    return 1;
}

} /* extern "C" */
