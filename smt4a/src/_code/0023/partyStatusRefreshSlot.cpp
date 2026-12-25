/* NON_MATCHING: the slot switch and slot-indexed stores follow IV's matched partyStatusRefreshSlot; retail still keeps
   the -1/-4 reset value in a register (mvn) and the slot-4 base differently, and allocates the per-slot bases otherwise. */
#include "common.h"
#include "code/Code0018.h"
#include "gamedata/GamePlayerData.h"
#include "gamedata/SaveSlotRecord.h"
#include "gamedata/SaveSlotTable.h"

extern "C" {

/* The screen block's per-slot arrays (five slots each). */
typedef struct SlotScreen {
    /* 0x0000 */ u8 unk0000[0x3874];
    /* 0x3874 */ u32 job;
    /* 0x3878 */ u8 unk3878[0x860];
    /* 0x40D8 */ u8 locked[5];
    /* 0x40DD */ u8 unk40dd[0x10B];
    /* 0x41E8 */ u8 pending[5];
    /* 0x41ED */ u8 unavailable[5];
    /* 0x41F2 */ u16 statA[5];
    /* 0x41FC */ u16 statB[5];
    /* 0x4206 */ u16 statC[5];
    /* 0x4210 */ s16 slotRef[5];
    /* 0x421A */ u8 unk421a[2];
    /* 0x421C */ u32 word[5];
    /* 0x4230 */ u8 unk4230[0x97C];
    /* 0x4BAC */ s32 mode;
    /* 0x4BB0 */ s32 counts[5];
} SlotScreen;

SlotRecordA *btlMainGetUnk14(void);
s32 btlScriptUnitHasFlags(u32 job);
s32 uiEntryGetState(u32 job, s32 slot);
s32 bitsAt60Test(SlotRecordA *record, u32 bit);
void btlQueueActionMessage(s32 a, s32 b, u32 id, s32 c, s32 d, s32 e, s32 f); // declcheck: local (the shared declaration does not compile here or changes this unit)

/* Refreshes slot `slot` of the screen: clears its stats, then fills them from the player, the
 * battle unit or the stock record the slot points at, marking it unavailable when it cannot be used. */
void partyStatusRefreshSlot(SlotScreen *screen, s32 slot, s32 reset)
{
    s32 value = 0xFFFF;

    screen->statA[slot] = 0xFFFF;
    screen->statB[slot] = 0xFFFF;
    screen->statC[slot] = 0xFFFF;
    if (reset != 0) {
        value = 0xFFFC;
    }
    screen->word[slot] = 0;
    if (reset != 0) {
        screen->slotRef[slot] = value;
    }
    switch (slot) {
    case 0:
        if (screen->mode == 0) {
            PlayerDataA *player = gameGetPlayerData();

            screen->statA[slot] = player->hp;
            screen->statB[slot] = player->mp;
            screen->statC[slot] = player->level;
            screen->slotRef[slot] = 0xFFFF;
            screen->word[slot] = 0xFFFFFFFF;
            screen->unavailable[slot] = (player->ailments & 2) != 0 ? 1 : 0;
            return;
        }
        if (screen->mode == 1) {
            SlotRecordA *unit = btlMainGetUnk14();

            if (unit == NULL) {
                screen->unavailable[slot] = 1;
                return;
            }
            if (reset != 0) {
                screen->slotRef[slot] = 0xFFFE;
            }
            screen->statA[slot] = unit->hp;
            screen->statB[slot] = unit->mp;
            screen->statC[slot] = unit->level;
            screen->word[slot] = unit->id;
            screen->unavailable[slot] = bitsAt60Test(unit, 1) != 0 ? 1 : 0;
            return;
        }
        break;
    case 4: {
        PartySlotA *saved = saveSlotFindSelected();

        if (partySlotIsOccupied(saved) == 0) {
            return;
        }
        screen->statA[slot] = saved->record.hp;
        screen->slotRef[slot] = 0xFFFD;
        screen->word[slot] = saved->record.id;
        return;
    }
    }
    SaveSlotTableA *table = gameGetSlotTable();

    if (screen->counts[slot] > 0) {
        if (reset != 0) {
            screen->slotRef[slot] = table->reserve[slot - 1];
        }
        if (screen->slotRef[slot] >= 0) {
            SlotRecordA *record = gameGetSlotRecord(screen->slotRef[slot]);

            if ((record->ailments & 0x400) != 0) {
                table->reserve[slot - 1] = (s8)0xFF;
                screen->unavailable[slot] = 1;
                if (btlScriptUnitHasFlags(screen->job) == 0) {
                    btlQueueActionMessage(0, 0, 0x1000295, 0, 1, 0, 0);
                }
            } else {
                screen->statA[slot] = record->hp;
                screen->statB[slot] = record->mp;
                screen->statC[slot] = record->level;
                screen->word[slot] = record->id;
                screen->unavailable[slot] = 0;
                if (bitsAt60Test(record, 1) != 0 && uiEntryGetState(screen->job, slot) == 0) {
                    screen->unavailable[slot] = 1;
                }
            }
        } else if (screen->locked[slot] == 0) {
            if (screen->pending[slot] != 0) {
                return;
            }
            screen->unavailable[slot] = 1;
        }
    }
}

}
