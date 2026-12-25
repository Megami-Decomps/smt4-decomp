#include "battle/BtlMainAccess.h"
#include "shard/W4_W4Match2_BtlUnits.h"

extern "C" {

extern BtlEntry *btlMainFindActiveEntry(void); // declcheck: local (the shared declaration does not compile here or changes this unit)
extern u32 scrGetArg(u32 index);
extern s32 scrSetResult(s32 value);
extern u32 btlScriptResolveGroupArg(void);
extern s32 btlSideGetEntryRange(u32 group, s32 *start, s32 *count);

/* Script command: pushes whether a present, non-excluded unit of the current group (or the active entry) with the group
 * id in argument 0 has kind 3 in the value slot of argument 1. */
u32 scrCommBtlGroupUnitSlotKindIsThree(void)
{
    u32 id = scrGetArg(0);
    s32 slot = scrGetArg(1);
    s32 start;
    s32 count;
    s32 index;

    scrGetArg(2);
    btlSideGetEntryRange(btlScriptResolveGroupArg(), &start, &count);
    for (index = start; index < start + count; index++) {
        BtlEntry *unit = &btlGetMainState()->entries[index];

        if (!(unit->flags & 0x10) && (unit->flags & 1) && !(unit->flags & 0x40) && unit->data.id == id
            && unit->data.values[slot] >> 10 == 3) {
            scrSetResult(1);
            return 1;
        }
    }
    if (btlGetMainState()->hasActiveEntry != 0) {
        BtlEntry *active;

        btlGetMainState();
        active = btlMainFindActiveEntry();
        if (active != NULL && active->data.id == id && active->data.values[slot] >> 10 == 3) {
            scrSetResult(1);
            return 1;
        }
    }
    scrSetResult(0);
    return 1;
}

} /* extern "C" */
