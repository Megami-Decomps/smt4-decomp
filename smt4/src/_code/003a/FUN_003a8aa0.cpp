#include "AsdSDK/AsdDebugHooks.h"
#include "code/Code0022_Smt4.h"
#include "classes/Obj42247c.h"
#include "classes/Obj4221a4.h"
#include "gamedata/NkmBaseRecord.h"
#include "gamedata/NkmEnemyRecord.h"
#include "gamedata/NkmEnemyLookup.h"

struct CompendiumListEntryIV {
    u8 summary[24];
    u8 registered;
    u8 unk19[3];
    const char *name;
};
struct CompendiumEntryListIV {
    s16 count;
    u8 unk02[2];
    CompendiumListEntryIV entries[1280];
};
/* The list cursor: its row count and enabled flag. */
struct CompendiumCursorIV {
    u8 unk00[8];
    s32 count;
    u8 unk0C;
    u8 active;
    u8 unk0E[0x66];
};
/* The compendium list screen, past the shared Obj42247c base. */
struct CompendiumListScreenIV {
    /* 0x0000 */ u8 unk0000[0x20];
    /* 0x0020 */ CompendiumCursorIV cursor;
    /* 0x0094 */ u8 completion;
    /* 0x0095 */ u8 unk0095[0x4C7];
    /* 0x055C */ Obj55ca08 touchSelection;
    /* 0x0598 */ u8 unk0598[0xC];
    /* 0x05A4 */ s8 mode;
    /* 0x05A5 */ u8 unk05A5[3];
    /* 0x05A8 */ CompendiumEntryListIV list;
    /* 0xA5AC */ u16 unkA5AC;
    /* 0xA5AE */ s16 total;
};
extern "C" {
void ifTouchRegionClearAll(void *window);
void releaseEntriesA(Obj55ca08 *selection); // declcheck: local (the shared declaration in code/Code0023_Smt4.h does not compile here: argument of type "Obj55ca08 *" is incompatible with parameter of type "Obj *")
void entryTableClear(void *list);
s32 itemIsCollectedWithRelated(u16 id);
void FUN_0022e17c(CompendiumListEntryIV *entry, u16 id, s32 useCurrent);
void recordAppendFloatEntry(CompendiumEntryListIV *list, const CompendiumListEntryIV *entry);
void motionPlayForMode(void *screen, s32 mode, s32 flags);
void listScrollerInitialize(CompendiumCursorIV *cursor, s32 rows, s32 count, s32 current, s32 first, s32 second);
void *jyoucyuGetTableEntry(s32 index);
void compendiumListMapEncounterDemons(void *screen);
void messageIdListInit(Obj55ca08 *selection, u32 table, u32 first, s32 count);

// Populate registered compendium entries and synchronize its list window and touch regions.
void FUN_003a8aa0(CompendiumListScreenIV *screen)
{
    ifTouchRegionClearAll(reinterpret_cast<void *>(screen->touchSelection.unk34));
    releaseEntriesA(&screen->touchSelection);
    entryTableClear(&screen->list);
    if (screen->mode == 0) {
        s32 total = 0;
        for (s32 id = 1; id < 0x500; ++id) {
            const NkmBaseRecord *devil = nkmBaseGetRecord(static_cast<u16>(id));
            const NkmEnemyRecord *base = nkmEnemyFindById(static_cast<u16>(id));
            if (devil != NULL && base != NULL && (base->flags & 1)) {
                ++total;
                if (itemIsCollectedWithRelated(devil->id)) {
                    CompendiumListEntryIV entry;
                    FUN_0022e17c(&entry, devil->id, 0);
                    entry.registered = 1;
                    recordAppendFloatEntry(&screen->list, &entry);
                }
            }
        }
        screen->total = total;
        motionPlayForMode(screen, 1, 1);
        listScrollerInitialize(&screen->cursor, 10, screen->list.count, 0, 1, 1);
        asdDebugHookPtrInt(&screen->cursor, 1);
        screen->cursor.active = 1;
        screen->completion = gaugePercent(reinterpret_cast<GaugeOwner0022e0b0 *>(&screen->list));
        jyoucyuGetTableEntry(0);
        jyoucyuGetTableEntry(0);
    } else {
        compendiumListMapEncounterDemons(screen);
    }
    Obj4221a4 *window = reinterpret_cast<Obj4221a4 *>(screen->touchSelection.unk34);
    window->initialize(&screen->cursor);
    window = reinterpret_cast<Obj4221a4 *>(screen->touchSelection.unk34);
    window->state.set(0x1000, true);
    s32 count = screen->cursor.count;
    if (screen->mode == 0) {
        count = count < 10 ? count : 10;
        messageIdListInit(&screen->touchSelection, 0x1d, 0x40e, count);
    } else {
        count = count < 10 ? count : 10;
        messageIdListInit(&screen->touchSelection, 0x1c, 0x1030, count);
    }
    screen->touchSelection.soundEnabled = 1;
}
}
