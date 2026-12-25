#include "battle/BtlEntry.h"
#include "battle/btlMain.h"
#include "battle/BtlMainAccess.h"
#include "util/SlotRangeSelect.h"
#include "script/ScriptArgs.h"
extern "C" {
s32 btlScriptResolveGroupArg(s32 group);
BtlEntry *btlMainFindActiveEntry(BtlMainState *state); // declcheck: local (kept as drafted until this unit is rewritten)

// Test whether a selected combatant has either alternate pending effect.
u32 FUN_00327a24(void)
{
    s32 first;
    s32 count;
    btlSideGetEntryRange(btlScriptResolveGroupArg(scrGetArg(0)), &first, &count);
    for (s32 index = first; index < first + count; ++index) {
        BtlEntry *entry = &btlGetMainState()->entries[index];
        if (!(entry->flags & BTL_ENTRY_FLAG_ENEMY) &&
            (entry->flags & BTL_ENTRY_FLAG_ACTIVE) &&
            !(entry->flags & BTL_ENTRY_FLAG_BLOCKED)) {
            s16 effect = entry->effects.primaryAlternate;
            if (effect <= 0)
                effect = entry->effects.secondaryAlternate;
            if (effect > 0) {
                scrSetResult(1);
                return 1;
            }
        }
    }
    if (btlGetMainState()->hasActiveEntry) {
        BtlEntry *entry = btlMainFindActiveEntry(btlGetMainState());
        if (entry && (entry->effects.primaryAlternate > 0 || entry->effects.secondaryAlternate > 0)) {
            scrSetResult(1);
            return 1;
        }
    }
    scrSetResult(0);
    return 1;
}
}
