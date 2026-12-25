#include "battle/BtlTurns.h"

/* The acting entry's index (BtlMainState.resolution.kind) in the part of the state that starts at 0x1F00. */
struct ActingEntryView {
    /* 0x00 */ u8 unk00[0xC8];
    /* 0xC8 */ u16 entry;
};

extern "C" {

/* Moves on to the next combatant in the turn order, and starts a new round of it when it runs out. */
void btlTurnOrderAdvance(BtlMainState *battle)
{
    if (battle->turnOrder.cursor < 0) {
        battleInitializeTurnOrder(battle);
        return;
    }
    do {
        battle->turnOrder.cursor++;
        if (battle->turnOrder.cursor >= 12) {
            battleInitializeTurnOrder(battle);
            break;
        }
    } while (battle->turnOrder.order[battle->turnOrder.cursor] < 0);
    ActingEntryView *view = (ActingEntryView *)((u8 *)battle + 0x1F00);
    s32 acting;
    if (battle->turnOrder.cursor >= 0) {
        acting = (u16)battle->turnOrder.order[battle->turnOrder.cursor];
    } else {
        acting = -1;
        battle->turnOrder.cursor = 0;
    }
    view->entry = acting;
}

} /* extern "C" */
