#ifndef SMT4_BATTLE_BTLTURNS_H
#define SMT4_BATTLE_BTLTURNS_H

/* The press turns of the side that acts (BtlMainState.pressTurns); docs/battle.md writes the rules out. */

#include "common.h"
#include "battle/btlMain.h"

extern "C" {

/* `result` is a BtlTurnResult (battle/BtlActionResult.h), `unit` the acting unit, `frame` when it happens. */
u32 btlQueuePressTurnChange(s32 frame, u32 unit, u32 result, u32 unused, s32 animate);
/* `mode` 0: the icons change one by one, 1: at once. */
void btlShowPressTurns(BtlMainState *battle, s32 mode);

/* Ends an action: the next combatant in the order acts, or the side's turn is over. The turn's start is main state 10
 * (battleMainEnterState). */
void btlTurnEnd(BtlMainState *battle);
/* Builds the order the acting side's combatants take their actions in. */
void battleInitializeTurnOrder(BtlMainState *battle);
void btlTurnOrderAdvance(BtlMainState *battle);
/* The entry whose turn it is, -1 once the acting side has no press turns left. */
s32 btlGetActingEntry(BtlMainState *battle);

} /* extern "C" */

#endif
