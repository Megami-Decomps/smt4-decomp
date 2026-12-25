#include "battle/BtlSelectTarget.h"

/* AI script command: targets by BTL_TARGET_HP_RANK. */
extern "C" u32 scrComm_Battle_TargetHpRank(void)
{
    scrSelectTarget(BTL_TARGET_HP_RANK, 0);
    return 1;
}
