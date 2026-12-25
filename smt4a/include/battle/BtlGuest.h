#ifndef SMT4A_BATTLE_BTLGUEST_H
#define SMT4A_BATTLE_BTLGUEST_H

#include "battle/btlMain.h"

extern "C" {

/* The guest that fights with the party, NULL when there is none. */
BtlCombatantEntryA *btlFindFirstEntryMatchingCategoryAndRequiredMask(BtlMainStateA *battle);
/* Decides after how many press turns the guest cuts in (BtlMainStateExtA.guestCutInTurns). */
u32 btlRollGuestCutIn(BtlMainStateA *battle);

} /* extern "C" */

#endif
