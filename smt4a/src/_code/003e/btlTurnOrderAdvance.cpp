#include "battle/BtlTurns.h"

/* The acting entry's index (BtlMainStateA.commandEntry.selection) in the part of the state that starts at 0x2000. */
struct ActingEntryView {
    /* 0x00 */ u8 unk00[4];
    /* 0x04 */ u16 entry;
};

extern "C" {

/* Moves on to the next combatant in the turn order, and starts a new round of it when it runs out. */
void btlTurnOrderAdvance(BtlMainStateExtA *battle)
{
    if (battle->turnOrder.position < 0) {
        btlAiBuildTurnOrder(battle);
        return;
    }
    do {
        battle->turnOrder.position++;
        if (battle->turnOrder.position >= 12) {
            btlAiBuildTurnOrder(battle);
            break;
        }
    } while (battle->turnOrder.indices[battle->turnOrder.position] < 0);
    ActingEntryView *view = (ActingEntryView *)((u8 *)battle + 0x2000);
    s32 acting;
    if (battle->turnOrder.position >= 0) {
        acting = (u16)battle->turnOrder.indices[battle->turnOrder.position];
    } else {
        acting = -1;
        battle->turnOrder.position = 0;
    }
    view->entry = acting;
}

} /* extern "C" */
