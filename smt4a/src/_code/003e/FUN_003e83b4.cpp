/* NON_MATCHING: retail loads the mask and the entry's flags inside each arm (ldr/ldr then ldm, and ldm/ldm); armcc
 * loads them once above the branch. */
#include "shard/BattleFlagMasks.h"
#include "battle/BtlMainAccess.h"
#include "battle/btlMain.h"
#include "battle/BtlEntryA.h"

extern "C" {

/* Returns entry `index` when its flags intersect the entry mask (matches != 0) or do not (matches == 0); NULL otherwise or out of range. */
BtlCombatantEntryA *FUN_003e83b4(BtlMainStateA *state, s32 index, s32 matches)
{
    if (index < 0) {
        return NULL;
    }
    if (index >= 109) {
        return NULL;
    }
    if (matches != 0) {
        if ((g_btlMain.entryMask & state->entries[index].flags) != 0) {
            return &state->entries[index];
        }
    } else if ((state->entries[index].flags & g_btlMain.entryMask) == 0) {
        return &state->entries[index];
    }
    return NULL;
}

} /* extern "C" */
