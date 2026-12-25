/* NON_MATCHING: 43 lines (shape 19): the party slot range (btlRosterGroupRange group 0) gives retail's counted loop
 * and its separate bit tests; retail keeps `first` in r2 (copied into the index) where the build starts the index at
 * #0, and the stock search's count/address registers (r2/r3) are swapped. */
/* Adds a stock demon to an available battle-party action slot. */
#include "battle/BtlMainAccess.h"
#include "battle/btlMain.h"
#include "battle/btlAction.h"
#include "gamedata/SaveSlotTableIV.h"
#include "script/ScriptArgs.h"
#include "util/SlotRangeSelect.h"

/* unit-local: these fields follow the shared battle-state and party-slot prefixes. */
struct BattlePartyView {
    u8 unk0000[0x1E98];
    BtlActionRecord *actions;
    u8 unk1E9C[0x128];
    s16 activeCount;
};

extern "C" {
void FUN_0024b888(s32 first, s32 second, s32 third, s32 stockIndex, s32 actionIndex, s32 enabled);

u32 scrBtlAddStockDemonToPartySlot(void)
{
    s32 id = scrGetArg(0);
    BattlePartyView *state = (BattlePartyView *)btlGetMainState();
    if (id < 109 || state->activeCount >= 4)
        return 1;
    s32 slot = -1;
    s32 first = 0;
    s32 count = 0;
    btlRosterGroupRange(0, first, count);
    for (s32 i = first; i < first + count; ++i) {
        BtlActionRecord *action = &state->actions[i];
        if (!(action->status & 1)) {
            if (!(action->status & 0x80)) {
                slot = i;
                break;
            }
        }
    }
    if (slot < 0)
        return 1;
    s32 stockIndex = -1;
    s32 stockId = id - 109;
    SaveSlotTableIV *party = gameGetSlotTable();
    for (s32 i = 0; i < party->stockCount; ++i) {
        if (party->stock[i] == stockId) {
            stockIndex = i;
            break;
        }
    }
    FUN_0024b888(0, 0, 0, stockIndex, slot, 1);
    return 1;
}
}
