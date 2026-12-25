/* NON_MATCHING: 10 lines: retail loads the excluded mask's halves with two ldr and ands them in the other registers;
 * this build uses add+ldm. */
#include "battle/btlMain.h"
#include "shard/W6_W6Match3_BtlCombatantEntryA.h"
#include "shard/W6_W6Match7_BattleCandidateMasks.h"
#include "battle/BtlMainAccess.h"
#include "util/SlotRangeSelect.h"
#include "script/ScriptArgs.h"
extern "C" {
s32 btlResolveEntryChoice(s32 choice);
BtlCombatantEntryA *btlFindFirstEntryMatchingCategoryAndRequiredMask(BtlMainStateA *state); // declcheck: local (kept as drafted until this unit is rewritten)

/* Tests whether the named combatant has a negative value for the selected property. */
u32 FUN_003bbf60(void)
{
    u32 id = scrGetArg(0);
    s32 kind = scrGetArg(1);
    s32 property = 0;
    switch (kind) {
    case 0:
        property = 7;
        break;
    case 1:
        property = 8;
        break;
    case 2:
        property = 10;
        break;
    case 3:
        property = 11;
        break;
    }
    s32 first, count;
    btlGetEntryChoiceRange(btlResolveEntryChoice(scrGetArg(2)), &first, &count);
    for (s32 index = first; index < first + count; ++index) {
        BtlCombatantEntryA *entry = &btlGetMainState()->entries[index];
        u64 flags = entry->flags;
        if (!(flags & g_btlCandidateMasks.unavailable) &&
            (flags & g_btlCandidateMasks.required) &&
            !(flags & g_btlCandidateMasks.excluded) && entry->data.id == id &&
            entry->properties[property] <= -1) {
            scrSetResult(1);
            return 1;
        }
    }
    if (btlGetMainState()->unk4cd1) {
        BtlCombatantEntryA *entry = btlFindFirstEntryMatchingCategoryAndRequiredMask(btlGetMainState());
        if (entry && entry->data.id == id && entry->properties[property] <= -1) {
            scrSetResult(1);
            return 1;
        }
    }
    scrSetResult(0);
    return 1;
}
}
