/* NON_MATCHING: 35 lines: the add-and-cap of kinds 4 and 6 reloads the fields it just stored (retail keeps the sums in
 * registers and forms the kind-4 entry pointer only for the caps), so the scratch registers differ throughout. */
#include "gamedata/EquipmentUpgradeState.h"
#include "shard/ItemStackLimit.h"

extern "C" {
u32 equipmentIsFullyUpgraded(u32);
EquipmentUpgradeState *FUN_00239200();

/* Adds one upgrade step to an entry and caps it (999 points, 99 for the second stat): kinds 4 and 6. */
static __inline void addUpgrade(EquipmentUpgradeEntry *entry, s32 power, s32 secondary)
{
    entry->power += power;
    entry->secondary += secondary;
    entry->power = entry->power < 999 ? entry->power : 999;
    entry->secondary = entry->secondary < 99 ? entry->secondary : 99;
}

/* Applies one upgrade step to the equipment item's bank entry, unless it is already fully upgraded. */
void FUN_004803e4(u32 itemId)
{
    if (equipmentIsFullyUpgraded(itemId))
        return;
    const ItemCategoryEntry *category = itemCategoryFindByItemId(itemId);
    u8 type = category ? category->type : 0;
    EquipmentUpgradeState *upgrades = FUN_00239200();
    switch (type) {
    case 4: {
        s32 index = itemId - 301;
        if (index < 0 || static_cast<u32>(index) > 119)
            return;
        addUpgrade(&upgrades->categories[0][index], 15, 3);
        break;
    }
    case 5: {
        s32 index = itemId - 421;
        if (index < 0 || static_cast<u32>(index) > 119)
            return;
        upgrades->categories[1][index].power += 30;
        upgrades->categories[1][index].power = upgrades->categories[1][index].power < 999 ? upgrades->categories[1][index].power : 999;
        break;
    }
    case 6: {
        s32 index = itemId - 541;
        if (index < 0 || static_cast<u32>(index) > 119)
            return;
        addUpgrade(&upgrades->categories[2][index], 20, 6);
        break;
    }
    }
}
}
