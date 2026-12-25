#include "battle/BtlMainAccess.h"
#include "shard/W4_W4Match2_BtlUnits.h"

extern "C" {

extern BtlEntry *btlMainFindActiveEntry(void); // declcheck: local (the shared declaration does not compile here or changes this unit)
extern s32 scrGetArg(u32 index);
extern s32 scrSetResult(s32 value);
extern s32 btlScriptResolveGroupArg(s32 group);
extern s32 btlSideGetEntryRange(u32 group, s32 *start, s32 *count);

/* Script command: pushes whether the average level of the present, non-excluded units of the current group (and the
 * active entry) is at most argument 0. */
u32 scrCommBtlGroupAverageLevelWithin(void)
{
    s32 limit = scrGetArg(0);
    s32 start;
    s32 count;
    s32 sum;
    s32 units;
    u32 group;
    s32 index;

    group = btlScriptResolveGroupArg(scrGetArg(1));
    sum = 0;
    units = 0;
    btlSideGetEntryRange(group, &start, &count);
    index = start;
    if (index < count + start) {
        do {
            BtlEntry *unit = &btlGetMainState()->entries[index];

            if (!(unit->flags & 0x10) && (unit->flags & 1) && !(unit->flags & 0x40)) {
                units++;
                sum += unit->data.level;
            }
            index++;
        } while (index < start + count);
    }
    if (btlGetMainState()->hasActiveEntry != 0) {
        BtlEntry *active;

        btlGetMainState();
        active = btlMainFindActiveEntry();
        if (active != NULL) {
            units++;
            sum += active->data.level;
        }
    }
    scrSetResult(limit <= sum / units);
    return 1;
}

} /* extern "C" */
