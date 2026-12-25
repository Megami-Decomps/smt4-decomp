/* NON_MATCHING: retail loads two of the three masks again for each entry; this build keeps all of them in registers. */
#include "battle/BtlMainMasks.h"

extern "C" {

enum { FIRST_ENEMY_SLOT = 4, END_ENEMY_SLOT = 54 };

/* The first enemy that stands, NULL when none does. */
BtlCombatantEntryA *btlFindFirstEnemy(BtlMainStateA *state)
{
    for (s32 slot = FIRST_ENEMY_SLOT; slot < END_ENEMY_SLOT; ++slot) {
        BtlCombatantEntryA *entry = &state->entries[slot];
        if ((entry->flags & g_btlMainMasks.entryPresent) != 0 && (entry->flags & g_btlMainMasks.entryDown) == 0 &&
            (entry->flags & g_btlMainMasks.entryEnemy) != 0) {
            return entry;
        }
    }
    return NULL;
}

} /* extern "C" */
