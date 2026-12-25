#include "AsdSDK/AsdDebugHooks.h"
#include "shard/Shard004A.h"
#include "shard/W6_W6Match8_DevilRecordA.h"
#include "gamedata/NkmEnemyRecord.h"
#include "camp/UnitComparison.h"
#include "camp/CampStateQueries_UnitComparison.h"
#include "ui/ItemListSelection.h"
#include "gamedata/NkmEnemyLookup.h"
#include "classes/Obj422594.h"

namespace {
struct InventoryCursorState {
    u8 prefix[8];
    s32 count;
    u8 padding0C;
    u8 enabled;
    u8 suffix[0x56];
};
struct InventoryListView { s16 count; u16 capacity; CampUnitComparison entries[0x500]; };
struct InventoryHelpList { u8 prefix[0x10]; u8 active; u8 suffix[0x23]; };
struct InventoryOwnerView {
    u8 prefix[0x20];
    InventoryCursorState cursor;
    u8 padding84[0x10];
    u8 percentage;
    u8 padding95[0x783];
    InventoryHelpList help;
    Obj422594 *widget;
    u8 padding850[0x10];
    s8 alternate;
    u8 padding861[3];
    InventoryListView list;
    u8 paddingA868[2];
    s16 total;
};
}
extern "C" {
void releaseEntriesB(Obj422594 *widget);
void releaseEntriesA(InventoryHelpList *help);
void slotPoolResetTrackedState(InventoryListView *list);
s32 itemIsCollectedWithRelated(u16 id);
void inventoryListAppend(InventoryListView *list, const CampUnitComparison *record);
void listScrollerInitialize(InventoryCursorState *cursor, s32 visible, s32 count, s32 first, s32 mode, s32 enabled);
u8 gaugePercent(InventoryListView *list);
void *jyoucyuGetTableEntry(u32 index);
void compendiumListMapEncounterDemons(Screen4A *work);
void messageIdListSetRange(InventoryHelpList *help, u32 group, u32 image, s32 count);

/* Rebuilds the available demons, initializes the selection widget, and refreshes the help rows. */
void FUN_004a4848(InventoryOwnerView *owner)
{
    releaseEntriesB(owner->widget);
    releaseEntriesA(&owner->help);
    slotPoolResetTrackedState(&owner->list);
    if (owner->alternate == 0) {
        s32 total = 0;
        for (s32 id = 1; id < 0x500; ++id) {
            NkmBaseRecordA *candidate = nkmBaseGetRecord((u16)id);
            NkmEnemyRecordA *record = nkmEnemyFindById((u16)id);
            if (candidate != NULL && record != NULL && (record->flags & 1) != 0) {
                ++total;
                if (itemIsCollectedWithRelated(candidate->id) != 0) {
                    CampUnitComparison entry;
                    campFillUnitComparison(&entry, candidate->id, 0);
                    entry.unk18[0] = 1;
                    inventoryListAppend(&owner->list, &entry);
                }
            }
        }
        owner->total = total;
        itemListSelectVariant((ItemListSelectionOwner *)owner, 1, 1);
        listScrollerInitialize(&owner->cursor, 10, owner->list.count, 0, 1, 1);
        asdDebugHookPtrInt(&owner->cursor, 1);
        owner->cursor.enabled = 1;
        owner->percentage = gaugePercent(&owner->list);
        jyoucyuGetTableEntry(0);
        jyoucyuGetTableEntry(0);
    } else {
        compendiumListMapEncounterDemons((Screen4A *)owner);
    }
    owner->widget->initialize(&owner->cursor);
    owner->widget->state.set(0x1000, true);
    s32 count = owner->cursor.count;
    if (owner->alternate == 0) {
        count = count < 10 ? count : 10;
        messageIdListSetRange(&owner->help, 0x14, 0x40E, count);
    } else {
        count = count < 10 ? count : 10;
        messageIdListSetRange(&owner->help, 0x13, 0x1030, count);
    }
    owner->help.active = 1;
}
} /* extern "C" */
