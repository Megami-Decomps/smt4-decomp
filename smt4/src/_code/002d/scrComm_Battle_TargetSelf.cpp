#include "battle/BtlSelectTarget.h"

/* AI script command: targets by BTL_TARGET_SELF. */
extern "C" s32 scrComm_Battle_TargetSelf(void)
{
    scrSelectTarget(BTL_TARGET_SELF, 0);
    return 1;
}
