#include "common.h"
#include "code/Code004d_Smt4a.h"
#include "shard/W6_W6Match8_BattleRosterRecordA.h"

extern "C" {

/* A debug hook armlink removed (the jump to it became a nop). */
__declspec(noreturn) __weak void FUN_004d7a60_hook(void *event, int op, int entryIndex, int queryOnly);

/* Whether the battle event script has a trigger for the target's defeat (operation 5); `queryOnly`: without starting
 * it. */
s32 btlEventSelectDefeatTrigger(void *event, const BattleRosterRecordA *target, s32 queryOnly)
{
    FUN_004d7a60_hook(event, 5, target->action.combatantIndex, queryOnly);
}

} /* extern "C" */
