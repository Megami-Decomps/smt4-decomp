/* NON_MATCHING: 85 lines: the bank addressing now matches (entry pointers into the 8-byte-offset bank); retail
 * keeps one zero in r7 for the kind default and the value clears (saving r7/r8), so the storage pointer stays in r0
 * and every case's scratch registers differ, and the first clamp swaps r2/r3. */
#include "shard/W5_W5Match7_EntrySort.h"
#include "gamedata/DataTableAccess_VariantE_EntrySort.h"
#include "gamedata/EquipmentUpgradeState.h"
#include "shard/ItemStackLimit.h"

static inline s32 capUpgradeBonus(s32 value, s32 maximum)
{
    return value > maximum ? maximum : value;
}

extern "C" {
EquipmentUpgradeState *FUN_00239200();

void equipmentGetCappedUpgradeBonuses(u32 id, s16 *values)
{
    const ItemCategoryEntry *range = itemCategoryFindByItemId(id);
    u8 kind = range != NULL ? range->type : 0;
    EquipmentUpgradeState *storage = FUN_00239200();
    values[0] = 0;
    values[1] = 0;
    values[2] = 0;
    values[3] = 0;
    values[4] = 0;
    values[5] = 0;
    values[6] = 0;
    u32 index;
    const EquipmentUpgradeEntry *entry;
    switch (kind) {
    case 4:
        index = id - 0x12d;
        if ((s32)index < 0) {
            return;
        }
        if (index > 119) {
            return;
        }
        entry = &storage->categories[0][index];
        values[0] = entry->power;
        values[4] = entry->secondary;
        values[6] = entry->secondary;
        break;
    case 5:
        index = id - 0x1a5;
        if ((s32)index < 0) {
            return;
        }
        if (index > 119) {
            return;
        }
        entry = &storage->categories[1][index];
        values[0] = entry->power;
        break;
    case 6:
        index = id - 0x21d;
        if ((s32)index < 0) {
            return;
        }
        if (index > 119) {
            return;
        }
        entry = &storage->categories[2][index];
        values[0] = entry->power;
        values[5] = entry->secondary;
        break;
    }
    const EquipmentRecordA *base = itemTableGetEquipmentRecord(id);
    if (base != NULL) {
        values[0] = capUpgradeBonus(values[0], 999 - base->hpBonus);
        values[4] = capUpgradeBonus(values[4], 99 - base->statBonus[2]);
        values[5] = capUpgradeBonus(values[5], 99 - base->statBonus[3]);
        values[6] = capUpgradeBonus(values[6], 99 - base->statBonus[4]);
    }
}
}
