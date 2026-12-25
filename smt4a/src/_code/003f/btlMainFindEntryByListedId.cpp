#include "battle/btlMain.h"
#include "shard/W6_W6Match3_BtlCombatantEntryA.h"
#include "code/Code003f_Smt4a.h"
#include "battle/BtlGlobals.h"

extern "C" {

/* Finds the slot whose id list contains `id`. */
BtlCombatantEntryA *btlMainFindEntryByListedId(BtlMainStateA *state, s32 id)
{
    BtlCombatantEntryA *record = NULL;

    for (s32 i = 0; i < 109; i++) {
        for (s32 j = 0; j < 50; j++) {
            if (state->entries[i].ids[j] < 0) {
                break;
            }
            if (state->entries[i].ids[j] == id) {
                record = &state->entries[i];
                return record;
            }
        }
    }
    return record;
}

} /* extern "C" */
