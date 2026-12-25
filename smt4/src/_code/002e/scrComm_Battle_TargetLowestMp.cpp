#include "battle/BtlSelectTarget.h"

/* AI script command: targets by BTL_TARGET_LOWEST_MP. */
extern "C" u32 scrComm_Battle_TargetLowestMp(void)
{
    scrSelectTarget(BTL_TARGET_LOWEST_MP, 0);
    return 1;
}
