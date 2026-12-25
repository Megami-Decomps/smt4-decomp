#include "battle/BtlMainAccess.h"
#include "battle/BtlEntryLookup.h"
#include "shard/W6_W6Match3_BtlCombatantEntryA.h"
#include "battle/BattleHelpers_Smt4a.h"
#include "code/Code004c_Smt4a.h"

extern "C" {


/* Changes property `property` of the battle entry `id` by `delta`, clamped to its range (left alone when `preview` is set); returns the change. */
s32 btlAdjustPropertyClamped(u32 id, s32 property, s32 delta, s32 preview)
{
    BtlCombatantEntryA *entry = btlMainFindEntryByListedId(btlGetMainState(), id);

    if (entry == NULL) {
        return 0;
    }
    s32 old = entry->properties[property];
    s32 value = old + delta;

    if (value < btlGetStatMinimum(property)) {
        value = btlGetStatMinimum(property);
    } else {
        value = value > btlGetStatMaximum(property) ? btlGetStatMaximum(property) : value;
    }
    if (preview == 0) {
        entry->properties[property] = value;
    }
    return value - old;
}

} /* extern "C" */
