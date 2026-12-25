#include "battle/BtlEntry.h"
#include "battle/btlMain.h"

extern "C" {

/* Empties every turn-order slot whose entry is no longer active or is blocked. */
void btlPruneInvalidQueuedEntries(BtlMainState *state)
{
    for (s32 i = 0; i < 12; i++) {
        if (state->turnOrder.order[i] >= 0) {
            if ((state->entries[state->turnOrder.order[i]].flags & BTL_ENTRY_FLAG_ACTIVE) == 0) {
                state->turnOrder.order[i] = -1;
            } else if (state->entries[state->turnOrder.order[i]].flags & BTL_ENTRY_FLAG_BLOCKED) {
                state->turnOrder.order[i] = -1;
            }
        }
    }
}

} /* extern "C" */
