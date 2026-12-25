/* NON_MATCHING: 24 lines. The party loop keeps the count's address and the unit record in swapped registers
 * (retail r8 and r7), the panel's flag halfword is written back through a pre-indexed address (`ldrh r1,
 * [r0, #4]!`), and two address adds at entry are in the other order. */
#include "common.h"
#include "gamedata/NkmBaseRecordA.h"
#include "AsdSDK/AsdDebugHooks.h"
#include "event/2dEvent/2dEventTex.h"
#include "camp/UnitComparison.h"
#include "camp/CampStateQueries_UnitComparison.h"
#include "code/Code004d_Smt4a.h"
#include "gamedata/SaveSlotTable.h"

extern "C" {

class ListPanel {
public:
    virtual void v0();
    virtual void v1();
    virtual void rebuild(void *layout);
    /* 0x04 */ u16 flags;
};

typedef struct EntryList {
    /* 0x00 */ s16 count;
    /* 0x02 */ u8 unk02[0x62];
} EntryList;

typedef struct EntryScreen {
    /* 0x0000 */ u8 unk0000[0x20];
    /* 0x0020 */ u8 layout[8];
    /* 0x0028 */ s32 selected;
    /* 0x002C */ u8 unk002C;
    /* 0x002D */ u8 dirty;
    /* 0x002E */ u8 unk002E[0x66];
    /* 0x0094 */ s8 percent;
    /* 0x0095 */ u8 unk0095[0x783];
    /* 0x0818 */ u8 header[0x10];
    /* 0x0828 */ u8 headerShown;
    /* 0x0829 */ u8 unk0829[0x23];
    /* 0x084C */ ListPanel *panel;
    /* 0x0850 */ u8 unk0850[0x10];
    /* 0x0860 */ u8 mode;
    /* 0x0861 */ u8 category;
    /* 0x0862 */ u8 unk0862[2];
    /* 0x0864 */ EntryList list;
    /* 0x08C8 */ u8 unk08C8[0x9FA2];
    /* 0xA86A */ s16 listedCount;
    /* 0xA86C */ u8 unkA86C[0xA];
    /* 0xA876 */ s8 showUnowned;
} EntryScreen;

void releaseEntriesB(void *panel);
void slotPoolResetTrackedState(EntryList *list);
NkmBaseRecordA *dataTable0ProbeEntryById(u16 index);
s32 compendiumRecordMatchesSaved(const SlotRecordA *slot);
s32 compendiumEntryIsRegistered(u16 id);
u32 compendiumComputeSummonCost(u16 id, u8 category, s32 flag, s32 full, s32 extra);
void inventoryListAppend(EntryList *list, const CampUnitComparison *entry);
void entryCollectionSortByMode(EntryList *list, s32 mode);
void listScrollerInitialize(void *layout, s32 columns, s32 count, s32 a, s32 b, s32 c);
u8 gaugePercent(EntryList *list);
u8 calcPercentClamped(s32 numerator, s32 denominator);
void messageIdListSetRange(void *header, s32 a, s32 b, s32 count);
s32 gameFlagIsSet(u32 flag);
void jyoucyuGetTableEntry(s32 arg);

/* Rebuilds the demon compendium or party entry list, recalculates completion percentage, and refreshes the panel. */
void demonScreenRebuildEntryList(EntryScreen *screen)
{
    releaseEntriesB(screen->panel);
    releaseEntriesA((CountAt30 *)screen->header);
    if (screen->mode == 1) {
        slotPoolResetTrackedState(&screen->list);
        SaveSlotTableA *table = gameGetSlotTable();

        for (u16 i = 0; i < table->count; i++) {
            s32 member = table->party[i];

            if (member >= 0) {
                SlotRecordA *slot = &table->entries[member];

                if (compendiumRecordMatchesSaved(slot) == 0) {
                    NkmBaseRecordA *record = nkmBaseGetRecord(slot->id);
                    CampUnitComparison entry;

                    campFillUnitComparison(&entry, record->id, 1);
                    *(u32 *)((u8 *)&entry + 8) = compendiumComputeSummonCost(record->id, screen->category, 0, screen->percent >= 100, 0);
                    inventoryListAppend(&screen->list, &entry);
                }
            }
        }
        screen->listedCount = 24;
        listScrollerInitialize(screen->layout, 10, screen->list.count, 0, 1, 1);
        asdDebugHookPtrInt(screen->layout, 1);
        screen->dirty = 1;
        s32 owned = 0;
        s32 total = 0;

        for (s32 index = 0; index < 0x4FF; index++) {
            NkmBaseRecordA *record = dataTable0ProbeEntryById((u16)(index + 1));

            if (record != NULL && (record->flags & 1) != 0) {
                total++;
                if (compendiumEntryIsRegistered(record->id) != 0) {
                    owned++;
                }
            }
        }
        screen->percent = calcPercentClamped(owned, total);
        jyoucyuGetTableEntry(0);
    } else {
        slotPoolResetTrackedState(&screen->list);
        s32 listed = 0;

        for (s32 index = 0; index < 0x4FF; index++) {
            NkmBaseRecordA *record = nkmBaseGetRecord((u16)(index + 1));

            if (record != NULL && (record->flags & 1) != 0) {
                if (index == 9 && gameFlagIsSet(0x441) == 0) {
                    continue;
                }
                listed++;
                if (compendiumEntryIsRegistered(record->id) != 0 || screen->showUnowned != 0) {
                    CampUnitComparison entry;

                    campFillUnitComparison(&entry, record->id, 0);
                    *(u32 *)((u8 *)&entry + 8) = compendiumComputeSummonCost(record->id, screen->category, 0, screen->percent >= 100, 0);
                    inventoryListAppend(&screen->list, &entry);
                }
            }
        }
        screen->listedCount = listed;
        if (screen->list.count != 0) {
            u8 *flagsByte = saveGetUserSettingsBlock() + 0xF;
            s8 mode;

            switch (*flagsByte & 0x7F) {
            case 1:
                mode = 6;
                break;
            case 2:
                mode = 4;
                break;
            case 3:
                mode = 22;
                break;
            case 7:
                mode = 24;
                break;
            default:
                mode = 6;
                *flagsByte = (*flagsByte & ~0x7F) | 1;
                break;
            }
            if ((*flagsByte & 0x80) != 0) {
                mode++;
            }
            entryCollectionSortByMode(&screen->list, mode);
        }
        listScrollerInitialize(screen->layout, 10, screen->list.count, 0, 1, 1);
        asdDebugHookPtrInt(screen->layout, 1);
        screen->dirty = 1;
        screen->percent = gaugePercent(&screen->list);
        jyoucyuGetTableEntry(0);
    }
    screen->panel->rebuild(screen->layout);
    screen->panel->flags |= 0x1000;
    messageIdListSetRange(screen->header, 20, 0x40E, screen->selected >= 10 ? 10 : screen->selected);
    screen->headerShown = 1;
    jyoucyuGetTableEntry(0);
}

} /* extern "C" */
