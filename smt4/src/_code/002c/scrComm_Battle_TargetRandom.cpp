#include "battle/BtlSelectTarget.h"

/* AI script command: targets by BTL_TARGET_RANDOM. */
extern "C" s32 scrComm_Battle_TargetRandom(void)
{
    scrSelectTarget(BTL_TARGET_RANDOM, 0);
    return 1;
}
