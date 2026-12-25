/* NON_MATCHING: 22 lines, registers only: retail loads the first mask with two ldr around the flags and the second with
 * ldrd, this build the other way round. */
#include "battle/btlMain.h"
#include "shard/W6_W6Match3_BtlCombatantEntryA.h"
#include "battle/BtlGlobals.h"

extern "C" {

bool FUN_003ec6d8(const BtlMainStateA *state, u32 id)
{
    const BtlMainGlobalsA *main = &g_btlMain;
    for (s32 index = 0; index < 109; ++index) {
        const BtlCombatantEntryA *unit = &state->entries[index];
        if (unit != NULL && (main->combatantMasks.required & unit->flags) && !(main->exclusionMask & unit->flags) && (main->actorCategories[1] & unit->flags) && unit->data.id == id) {
            return true;
        }
    }
    return false;
}
}
