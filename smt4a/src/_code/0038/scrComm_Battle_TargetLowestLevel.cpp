#include "battle/BtlSelectTarget.h"

/* AI script command: targets by BTL_TARGET_LOWEST_LEVEL. */
extern "C" s32 scrComm_Battle_TargetLowestLevel(void)
{
    scrSelectTarget(BTL_TARGET_LOWEST_LEVEL, 0);
    return 1;
}
