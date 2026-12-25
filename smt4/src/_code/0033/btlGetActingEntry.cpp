#include "battle/BtlTurns.h"

extern "C" {

/* The entry whose turn it is, or -1 once the acting side has no press turns left. Moves the turn order on first, once
 * for each action, unless the battle editor holds it. */
s32 btlGetActingEntry(BtlMainState *battle)
{
    s32 value;

    if ((battle->editorControl.flags & 0x10) == 0 && (battle->battleMask & 0x1000000) == 0) {
        btlTurnOrderAdvance(battle);
        battle->battleMask |= 0x1000000;
    }
    value = battle->resolution.kind;
    if ((battle->battleMask & 0x1004) == 0) {
        if (battle->pressTurns.shownSolid == 0 && battle->pressTurns.shownTotal == 0) {
            value = -1;
        }
    }
    return value;
}

}
