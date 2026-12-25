#include "battle/BtlSelectTarget.h"

/* AI script command: targets by BTL_TARGET_HIGHEST_HP. */
extern "C" s32 scrComm_Battle_TargetHighestHp(void)
{
    scrSelectTarget(BTL_TARGET_HIGHEST_HP, 0);
    return 1;
}
