#ifndef SMT4A_BATTLE_BTLTURNS_H
#define SMT4A_BATTLE_BTLTURNS_H

/* The sides' turns and their press turns (BtlMainStateA.pressTurns); docs/battle.md writes the rules out. */

#include "common.h"
#include "battle/BtlEntryA.h"
#include "battle/BtlEntryLookup.h"
#include "battle/BtlGuest.h"
#include "battle/BtlMainAccess.h"
#include "battle/btlReflect.h"

extern "C" {

/* `result` is a BtlTurnResult (battle/BtlActionResult.h), `unit` the acting unit, `frame` when it happens. */
u32 btlQueuePressTurnChange(s32 frame, u32 unit, u32 result, u32 unused, s32 animate);
/* `mode` 0: the icons change one by one, 1: at once. */
void btlShowPressTurns(BtlMainStateA *battle, s32 mode);

/* Adds icons and blinking ones to the row the UI shows: with an animation, or at once. */
void btlUiChangePressTurns(void *unused, s32 iconChange, s32 blinkingChange);
void btlUiSetPressTurns(void *unused, s8 iconChange, s8 blinkingChange);

void btlTurnStart(BtlMainStateExtA *battle);
void btlTurnEnd(BtlMainStateExtA *battle);
/* Hands the turn to the other side, or back to the party after a guest's cut-in. */
void btlPassTurn(BtlMainStateExtA *battle);
/* Builds the order the acting side's combatants take their actions in. */
void btlAiBuildTurnOrder(BtlMainStateExtA *battle);
void btlPruneTurnOrderEntries(BtlMainStateA *battle);
void btlTurnOrderAdvance(BtlMainStateExtA *battle);
/* The entry whose turn it is, -1 once the acting side has no press turns left. */
s32 btlGetActingEntry(BtlMainStateExtA *battle);
void btlClearActiveCombatantActions(BtlMainStateA *battle, s32 category);
void btlClearPartitionSlotFlags(BtlMainStateA *battle, s32 mode);
void FUN_003eafa0(BtlMainStateA *battle, s32 category);
void FUN_004c6294();

} /* extern "C" */

#endif
