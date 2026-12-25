#include "battle/BtlSelectTarget.h"

/* AI script command: targets by BTL_TARGET_HIGHEST_MP. */
extern "C" s32 scrComm_Battle_TargetHighestMp(void)
{
    scrSelectTarget(BTL_TARGET_HIGHEST_MP, 0);
    return 1;
}
