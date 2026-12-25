#include "battle/BtlMainAccess.h"
#include "shard/W4_W4Match2_BtlUnits.h"
#include "script/ScriptArgs.h"

extern "C" {

extern BtlEntry *btlMainFindActiveEntry(BtlMainState *state); // declcheck: local (kept as drafted until this unit is rewritten)

extern s32 btlScriptResolveGroupArg(s32 group);
extern void btlSideGetEntryRange(u32 group, s32 *first, s32 *count);

/* Script command: pushes 1 when a live unit of the current group (or the active entry) has kind
 * 1 in its slot argument 0, else 0; returns 1. */
s32 FUN_002f7418(void)
{
    s32 slot = scrGetArg(0);
    s32 first;
    s32 count;
    s32 i;

    btlSideGetEntryRange(btlScriptResolveGroupArg(scrGetArg(1)), &first, &count);
    for (i = first; i < first + count; i++) {
        BtlEntry *unit = &btlGetMainState()->entries[i];

        if ((unit->flags & 0x10) == 0 && (unit->flags & 1) != 0 && (unit->flags & 0x40) == 0
            && unit->data.values[slot] >> 10 == 1) {
            scrSetResult(1);
            return 1;
        }
    }
    if (btlGetMainState()->hasActiveEntry != 0) {
        BtlEntry *active = btlMainFindActiveEntry(btlGetMainState());

        if (active != NULL && active->data.values[slot] >> 10 == 1) {
            scrSetResult(1);
            return 1;
        }
    }
    scrSetResult(0);
    return 1;
}

} /* extern "C" */
