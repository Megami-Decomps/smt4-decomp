/* NON_MATCHING: 23 lines: the tests are an else-if chain as in smt4 btlPruneInvalidQueuedEntries, which gives
 * retail's loop; retail loads the masks in the opposite order (the turn-order mask first, with one ldm before
 * spilling it) where the build loads the required mask first and the turn-order mask with two ldr. */
#include "battle/btlMain.h"
#include "shard/W6_W6Match3_BtlCombatantEntryA.h"
#include "battle/BtlGlobals.h"

extern "C" {

// Remove turn-order entries whose combatants no longer pass the active masks.
void btlPruneTurnOrderEntries(BtlMainStateA* battle)
{
    u64 required = g_btlMain.combatantMasks.required;
    u64 excluded = g_btlMain.exclusionMask;
    u64 turnExcluded = g_btlMain.turnOrderMasks.excluded;
    for (s32 i = 0; i < 12; ++i) {
        s32 index = battle->turnOrder.indices[i];
        if (index >= 0) {
            if ((battle->entries[index].flags & required) == 0) {
                battle->turnOrder.indices[i] = -1;
            } else if ((battle->entries[index].flags & excluded) != 0) {
                battle->turnOrder.indices[i] = -1;
            } else if ((battle->entries[index].flags & turnExcluded) != 0) {
                battle->turnOrder.indices[i] = -1;
            }
        }
    }
}
}
