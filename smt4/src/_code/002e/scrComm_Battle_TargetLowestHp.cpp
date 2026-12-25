#include "battle/BtlSelectTarget.h"

/* AI script command: targets by BTL_TARGET_LOWEST_HP. */
extern "C" s32 scrComm_Battle_TargetLowestHp(void)
{
    scrSelectTarget(BTL_TARGET_LOWEST_HP, 0);
    return 1;
}
