#include "common.h"
#include "battle/BtlMainAccess.h"
#include "battle/BtlEntry.h"
#include "battle/btlMain.h"
#include "script/ScriptArgs.h"

extern "C" {



extern BtlEntry *btlMainFindActiveEntry(void); // declcheck: local (kept as drafted until this unit is rewritten)
extern u32 btlScriptResolveGroupArg(void);
extern void btlSideGetEntryRange(u32 group, s32 *first, s32 *count);

/* Script command: sets the result to 1 when a live entry (or the active one) has state 2 in the argument's slot. */
s32 FUN_002f0ee0(void)
{
    s32 slot = scrGetArg(0);
    s32 first;
    s32 count;

    scrGetArg(1);
    btlSideGetEntryRange(btlScriptResolveGroupArg(), &first, &count);
    for (s32 i = first; i < first + count; i++) {
        BtlEntry *entry = &btlGetMainState()->entries[i];
        if ((entry->flags & 0x10) == 0 && (entry->flags & 1) != 0 && (entry->flags & 0x40) == 0
            && entry->data.values[slot] >> 10 == 2) {
            scrSetResult(1);
            return 1;
        }
    }
    if (btlGetMainState()->hasActiveEntry != 0) {
        btlGetMainState();
        BtlEntry *entry = btlMainFindActiveEntry();
        if (entry != NULL && entry->data.values[slot] >> 10 == 2) {
            scrSetResult(1);
            return 1;
        }
    }
    scrSetResult(0);
    return 1;
}

} /* extern "C" */
