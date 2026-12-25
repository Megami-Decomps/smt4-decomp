#include "battle/BtlSelectTarget.h"

/* AI script command: targets by BTL_TARGET_OTHER. */
extern "C" s32 scrComm_Battle_TargetOther(void)
{
    scrSelectTarget(BTL_TARGET_OTHER, 0);
    return 1;
}
