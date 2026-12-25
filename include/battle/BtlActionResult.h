#ifndef BATTLE_BTLACTIONRESULT_H
#define BATTLE_BTLACTIONRESULT_H

/* What an action does to its side's press turns (BtlUnit.turnResult). The highest value among the action's targets
 * counts, so one repelled target outweighs any number of weaknesses. */
enum BtlTurnResult {
    BTL_TURN_NORMAL = 0,
    BTL_TURN_WEAKNESS = 2,
    BTL_TURN_CRITICAL = 3,
    BTL_TURN_NO_EFFECT = 4,
    BTL_TURN_MISSED = 5,
    BTL_TURN_NULLED = 6,
    BTL_TURN_REPELLED = 7,
    BTL_TURN_DRAINED = 8
};

/* What an action did to one target (BtlUnitTargetPair.value). */
enum BtlTargetResult {
    BTL_TARGET_MISSED = 1,       /* or nothing happened to it */
    BTL_TARGET_WASTED = 2,       /* the action had nothing left to change */
    BTL_TARGET_AFFECTED = 3
};

/* The kind of a pending command that answers an action with a passive skill. */
#define BTL_COMMAND_COUNTER 4

#endif
