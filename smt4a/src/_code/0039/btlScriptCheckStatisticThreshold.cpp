#include "battle/BtlMainAccess.h"
#include "common.h"

struct BattleMainState;
struct BattleEntity {
    u8 unk000[0x27a];
    u16 statistic; // 0x27a
};

extern "C" {
s32 scrGetArg(u32 index);
BattleEntity *btlFindFirstEntryMatchingCategoryAndRequiredMask(BattleMainState *); // declcheck: local (the shared declaration does not compile here or changes this unit)
void scrSetResult(s32);

// Compare the selected battle entity's statistic with the script threshold.
u32 btlScriptCheckStatisticThreshold(void)
{
    s32 threshold = scrGetArg(0);
    BattleEntity *entity = btlFindFirstEntryMatchingCategoryAndRequiredMask(reinterpret_cast<BattleMainState *>(btlGetMainState()));
    if (entity != NULL) {
        s32 statistic = entity->statistic;
        scrSetResult(threshold <= statistic);
    } else {
        scrSetResult(0);
    }
    return 1;
}
}
