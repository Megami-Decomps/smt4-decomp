#include "battle/BtlMainMasks.h"
#include "battle/BtlTurns.h"

extern "C" {

/* The entry whose turn it is, or -1 once the acting side has no press turns left. Moves the turn order on first, once
 * for each action, unless the battle editor holds it. */
s32 btlGetActingEntry(BtlMainStateExtA *battle)
{
    if (!(battle->markerMasks.bits & g_btlMainMasks.markerHoldOrder) &&
        !(battle->stateFlags64.bits & g_btlMainMasks.orderAdvanced)) {
        btlTurnOrderAdvance(battle);
        battle->stateFlags64.bits |= g_btlMainMasks.orderAdvanced;
    }
    s32 acting = battle->commandEntry.selection;
    if (!(battle->stateFlags64.bits & g_btlMainMasks.enemyTurn) &&
        !(battle->stateFlags64.bits & g_btlMainMasks.guestTurn) &&
        !battle->pressTurns.shownSolid && !battle->pressTurns.shownTotal) {
        acting = -1;
    }
    return acting;
}
}
