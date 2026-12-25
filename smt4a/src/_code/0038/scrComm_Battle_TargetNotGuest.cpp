#include "battle/BtlSelectTarget.h"

/* AI script command: targets by BTL_TARGET_NOT_GUEST. */
extern "C" s32 scrComm_Battle_TargetNotGuest(void)
{
    scrSelectTarget(BTL_TARGET_NOT_GUEST, 0);
    return 1;
}
