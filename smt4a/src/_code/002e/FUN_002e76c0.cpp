/* NON_MATCHING: 41 lines, registers only past the branch targets one row off: retail keeps the id of the slot
 * in other scratch registers and takes the lookup's 0 from a saved register. */
#include "common.h"
#include "gamedata/SaveSlotTable.h"

struct PartyChoices {
    PartySlotA records[12];
    /* 0xE70 */ u16 selectedId;
    /* 0xE72 */ u8 unkE72[2];
};
struct PartySelectionWork {
    /* 0x000 */ u8 unk000[0x260];
    /* 0x260 */ u8 menu[0x64];
    /* 0x2C4 */ u32 indices[12];
    /* 0x2F4 */ s32 firstVisible;
    /* 0x2F8 */ u8 unk2f8[0x2c];
    /* 0x324 */ s32 count;
    /* 0x328 */ s32 selected;
    /* 0x32C */ s32 current;
};
struct PartySelectionOwner {
    u32 unk00;
    PartySelectionWork *work;
};
extern "C" {
void __aeabi_memset4(void *destination, u32 size, s32 value);
extern PartySelectionOwner g_callbackOwnerSlots;
void gridNavigationConfigure(u8 *menu, s32 count, s32 visible, s32 a, s32 b, s32 c);
void scrollListSetSelectionTracked(u8 *menu);

/* Builds the party menu from a value copy of the supplied record set. */
void FUN_002e76c0(PartyChoices input)
{
    PartySelectionWork *work = g_callbackOwnerSlots.work;
    if (work != NULL) {
        PartyChoices choices = input;
        work->selected = -1;
        __aeabi_memset4(work->indices, sizeof(work->indices), -1);
        s32 count = 0;
        for (s32 i = 0; i < 12; ++i) {
            u16 id = choices.records[i].id;
            if (id != 0) {
                if (id == choices.selectedId && choices.selectedId != 0)
                    work->selected = count;
                work->indices[count++] = partyFindStockIndex(&choices.records[i]);
            }
        }
        work->count = count;
        gridNavigationConfigure(work->menu, count, count, 1, 1, 1);
        if (work->selected >= 0) {
            scrollListSetSelectionTracked(work->menu);
            work->current = work->selected;
            work->firstVisible = work->selected;
        }
    }
}
}
