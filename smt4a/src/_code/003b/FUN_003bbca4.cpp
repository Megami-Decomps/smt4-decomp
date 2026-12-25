/* NON_MATCHING: the mask loads now match; the excluded-mask AND/OR register grouping and the
 * loop-bound comparison operand order (retail `cmp index, end; blt`) still differ. */
#include "battle/BtlMainAccess.h"
#include "shard/W6_W6Match3_BtlCombatantEntryA.h"
#include "shard/W6_W6Match7_BattleCandidateMasks.h"
#include "util/SlotRangeSelect.h"

extern "C" {
s32 scrGetArg(s32 index);
s32 btlResolveEntryChoice(s32 choice);
void scrSetResult(s32 value);
BtlCombatantEntryA *btlFindFirstEntryMatchingCategoryAndRequiredMask(BtlMainStateA *state); // declcheck: local (kept as drafted until this unit is rewritten)
}

static inline s32 candidateThresholdStat(BtlCombatantEntryA *entry, s32 index)
{
    // An s32 array cannot be added to the canonical padding union beginning at +0xA without shifting it.
    struct StatView { u8 unk000[0x74]; s32 values[12]; };
    typedef char StatOffsetCheck[offsetof(StatView, values) == 0x74 ? 1 : -1];
    return ((StatView *)entry)->values[index];
}

// Test whether any requested eligible unit's selected battle stat is below the script threshold.
extern "C" u32 FUN_003bbca4(void)
{
    s32 kind = scrGetArg(0);
    s32 stat = 0;
    if (kind == 0) {
        stat = 7;
    } else if (kind == 1) {
        stat = 8;
    } else if (kind == 2) {
        stat = 10;
    } else if (kind == 3) {
        stat = 11;
    }
    s32 threshold = scrGetArg(1);
    s32 choice = btlResolveEntryChoice(scrGetArg(2));
    s32 first;
    s32 count;
    btlGetEntryChoiceRange(choice, &first, &count);
    for (s32 index = first; index < count + first; ++index) {
        BtlCombatantEntryA *entry = &btlGetMainState()->entries[index];
        if ((g_btlCandidateMasks.unavailable & entry->flags) == 0 &&
            (entry->flags & g_btlCandidateMasks.required) != 0 &&
            (g_btlCandidateMasks.excluded & entry->flags) == 0 && candidateThresholdStat(entry, stat) < threshold) {
            scrSetResult(1);
            return 1;
        }
    }
    if (btlGetMainState()->unk4cd1 != 0) {
        BtlCombatantEntryA *entry = btlFindFirstEntryMatchingCategoryAndRequiredMask(btlGetMainState());
        if (entry != NULL && candidateThresholdStat(entry, stat) < threshold) {
            scrSetResult(1);
            return 1;
        }
    }
    scrSetResult(0);
    return 1;
}
