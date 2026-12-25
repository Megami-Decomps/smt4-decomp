/* NON_MATCHING: only r1/r2 are swapped while forming &battle->actions[target]; all other instructions agree. */
#include "battle/BtlMainAccess.h"
#include "battle/BtlEntry.h"
#include "battle/btlUnit.h"
#include "battle/btlAction.h"

#include "gamedata/NkmEnemyLookup.h"
#include "gamedata/UnitRecordAccess.h"
#include "gamedata/SaveSlotTableIV.h"
#include "gamedata/UnitStats.h"
#include "battle/BtlUiGlobal.h"
struct BtlUi;
/* Queued IDs and entry slots are outside the short shared prefixes. */
struct QueuedBattleUnitsView { u8 unk0000[0x1FD0]; u64 entries[1]; };
extern "C" {
void FUN_0023ebc8(BtlMainState *battle, BtlUnitData *data, const NkmEnemyRecord *definition);
s32 flagWordTestBit(const void *owner, u32 bit);
void objectFlagsClear(void *owner, u32 flags);
void btlSummaryInitializeSavedDemon(BtlMainState *battle, BtlUnitData *data, StatBlock *unit, s32 slot);
BtlEntry *FUN_002561d8(BtlMainState *battle, s32 index, u32 mode);
void btlQueueKeyedScalarReflectAction(s32 first, s32 second, u32 event, s32 fourth, s32 fifth, s32 sixth, s32 seventh); // declcheck: local (kept as drafted until this unit is rewritten)
void FUN_003ae2d0(BtlUi *ui, s32 slot, s32 partySlot, s32 immediate);
void FUN_00255e38(BtlMainState *battle, BtlUnitData *data, s32 kind, s32 target, s32 enabled);

void FUN_003c1248(s32 kind, s32 source, s32 target, s32 animate)
{
    BtlMainState *battle = btlGetMainState();
    BtlEntry summary;
    if (!kind) {
        SaveSlotTableIV *party = gameGetSlotTable();
        StatBlock *unit = gameGetUnitRecord(party->stock[source]);
        if (flagWordTestBit(unit, 1)) {
            unit->hp = unit->maxHp;
            objectFlagsClear(unit, 2);
        }
        btlSummaryInitializeSavedDemon(battle, &summary.data, unit, static_cast<s16>(source));
        if (party->stock[source] >= 0) {
            const BtlEntry *entry = FUN_002561d8(battle, target, 0);
            s32 activeIndex = entry->selectionIndex - 1;
            party->active[activeIndex] = party->stock[source];
            s32 immediate = 1;
            if (animate > 0) {
                immediate = 0;
                btlQueueKeyedScalarReflectAction(0, 0, 0x10001CF, 0, 0, 0, 0);
            }
            FUN_003ae2d0(g_btlUiBlock, entry->selectionIndex, party->stock[source], immediate);
        }
    } else {
        const NkmEnemyRecord *definition = nkmEnemyFindById(
            static_cast<u16>(reinterpret_cast<const QueuedBattleUnitsView *>(battle)->entries[source]));
        if (!definition)
            return;
        FUN_0023ebc8(battle, &summary.data, definition);
    }
    FUN_00255e38(battle, &summary.data, kind, target, 1);
    if (kind == 1) {
        BtlActionRecord *action = &battle->actions[target];
        if ((action->status & 1) && (action->status & 0x80) && !(action->status & 2)) {
            action->flags &= ~6;
            action->flags |= 1;
            action->task = 4;
            action->unk4c = 0;
        }
    }
}
}
