#include "battle/BtlMainAccess.h"
#include "shard/W6_W6Match3_BtlCombatantEntryA.h"

struct BtlMainStateA;

extern "C" {
u32 scrGetArg(u32);
void scrSetResult(s32);
BtlCombatantEntryA *btlFindFirstEntryMatchingCategoryAndRequiredMask(BtlMainStateA *); // declcheck: local (kept as drafted until this unit is rewritten)

u32 FUN_003a8734(void)
{
    s32 index = scrGetArg(0);
    BtlCombatantEntryA *entry = btlFindFirstEntryMatchingCategoryAndRequiredMask(btlGetMainState());
    if (entry != NULL) {
        u16 encoded = entry->data.values[index];
        if ((encoded & 0xfc00) == 0 || (encoded >> 10) == 2) {
            scrSetResult(1);
            return 1;
        }
    }
    scrSetResult(0);
    return 1;
}
}
