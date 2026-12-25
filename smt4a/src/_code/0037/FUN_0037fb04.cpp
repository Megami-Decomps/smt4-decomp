#include "battle/BtlMainAccess.h"
#include "shard/W5_W5Match7_BattleMask.h"
#include "shard/W6_W6Match7_BattleCandidateMasks.h"
#include "shard/W6_W6Match3_BtlCombatantEntryA.h"
#include "util/SlotRangeSelect.h"

extern "C" {
u32 scrGetArg(u32 index);
s32 btlResolveEntryChoice(u32 choice);
void scrSetResult(s32 result);
BtlCombatantEntryA *btlFindFirstEntryMatchingCategoryAndRequiredMask(BtlMainStateA *battle); // declcheck: local (kept as drafted until this unit is rewritten)

// Test whether any eligible selected combatant has a zero encoded stat level.
u32 FUN_0037fb04(void)
{
    u32 stat = scrGetArg(0);
    s32 choice = btlResolveEntryChoice(scrGetArg(1));
    if (stat < 21) {
        s32 first, count;
        btlGetEntryChoiceRange(choice, &first, &count);
        for (s32 index = first; index < first + count; ++index) {
            BtlCombatantEntryA *entry = &btlGetMainState()->entries[index];
            if ((entry->flags & g_btlCandidateMasks.unavailable) == 0 &&
                (entry->flags & g_btlCandidateMasks.required) != 0 &&
                (entry->flags & g_btlCandidateMasks.excluded) == 0 &&
                (entry->data.values[stat] & 0xfc00) == 0) {
                scrSetResult(1);
                return 1;
            }
        }
        if (btlGetMainState()->unk4cd1) {
            BtlCombatantEntryA *entry = btlFindFirstEntryMatchingCategoryAndRequiredMask(btlGetMainState());
            if (entry != NULL && (entry->data.values[stat] & 0xfc00) == 0) {
                scrSetResult(1);
                return 1;
            }
        }
    }
    scrSetResult(0);
    return 1;
}
}
