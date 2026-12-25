/* NON_MATCHING: only the mask-pair load differs: retail reads it through a pre-indexed `ldr ip, [r6, #88]!` base (r6), the build through r7 without writeback. */
/* Marks the requested descending-HP rank among eligible combatants as a target. */
#include "battle/btlMain.h"
#include "battle/btlAction.h"
#include "battle/btlUnit.h"
#include "shard/W6_W6Match3_BtlCombatantEntryA.h"
#include "gamedata/RankedSelection.h"
#include "battle/BattleUnit.h"
#include "battle/BtlGlobals.h"
#include "battle/BattleHpRank.h"

extern "C" {
void qsort(void *entries, u32 count, u32 size, s32 (*compare)(const void *, const void *));

void btlMarkUnitByHpRank(BtlMainStateA **owner, s32 rank)
{
    /* The eligibility mask and target flags extend beyond their shared prefixes. */
    struct TargetView { u8 unk00[0x38]; u8 targets[109]; };
    RankedSelection entries[109];
    s32 count = 0;
    BtlCombatantEntryA *combatants = (*owner)->entries;
    for (s32 i = 0; i < 109; ++i) {
        if ((combatants[i].flags & g_btlAction.entryTargetable) != 0) {
            entries[count].index = combatants[i].selectionIndex;
            entries[count].score = combatants[i].data.hp;
            ++count;
        }
    }
    if (count >= rank) {
        qsort(entries, count, sizeof(*entries), reinterpret_cast<s32 (*)(const void *, const void *)>(callbackCompareDescendingState));
        ((TargetView *)btlUnitGet(owner))->targets[entries[rank - 1].index] = 1;
    } else {
        ((TargetView *)btlUnitGet(owner))->targets[entries[0].index] = 1;
    }
}
}
