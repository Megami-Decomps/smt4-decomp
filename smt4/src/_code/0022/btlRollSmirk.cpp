/* NON_MATCHING: only the editor-mask test differs: retail masks the high word in r2 and moves it into r1 (`and r2, r2, #1; movs r1, r2`), the build does both in r1. */
#include "battle/BtlMainAccess.h"
#include "util/Random.h"
#include "shard/W4_W4Match2_BtlUnits.h"
#include "battle/BattleBalanceRow.h"
#include "battle/BtlGlobals.h"

extern "C" {

/* Rolls whether a combatant smirks after its action: 85% after a critical hit (`critical` is btlRollCritical's result),
 * else 30% for the party and 40% for an enemy, 70% at least for an enemy with 40% of its HP or less. An enemy whose
 * affinity to ailment kind 4, the smirk, is null never does. */
u32 btlRollSmirk(s32 listedId, u32 unused, s32 critical)
{
    BtlMainState *state = btlGetMainState();
    if (state->editorMask & (1ULL << 32))
        return 1;
    s32 chance = 40;
    BtlEntry *unit = btlMainFindEntryByListedId(state, listedId);
    if (unit != NULL) {
        if (unit->flags & 10) {
            chance = 30;
            if (critical == 1)
                chance = 85;
        } else if (!(unit->flags & 0x20) && (unit->flags & 0x10)) {
            if ((unit->data.values[10] >> 10) == 1)
                return 0;
            if (critical == 1)
                chance = 85;
        }
        if ((unit->flags & 0x10) && unit->data.hp * 100 / unit->data.maxHp <= 40 && chance < 70)
            chance = 70;
        if (unit->flags & 10)
            chance = static_cast<s32>(btlGetBalanceRow()->partySmirkRate * static_cast<f32>(chance));
        if (unit->flags & 0x10)
            chance = static_cast<s32>(btlGetBalanceRow()->enemySmirkRate * static_cast<f32>(chance));
    }
    return (s32)randRange(99) < chance;
}
}
