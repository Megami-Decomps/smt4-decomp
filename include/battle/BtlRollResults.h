#ifndef BATTLE_BTLROLLRESULTS_H
#define BATTLE_BTLROLLRESULTS_H

/* What btlRollCritical returns. */
enum BtlCriticalResult {
    BTL_CRITICAL_NONE = 0,
    BTL_CRITICAL_HIT = 1,
    BTL_CRITICAL_WEAKNESS = 2,    /* not a critical: the attack meets a weakness */
    BTL_CRITICAL_RESISTED = 3,    /* nor this: the target resists it */
    BTL_CRITICAL_NO_EFFECT = 4,   /* set by btlActionApplyToTarget when the action did nothing to its target */
    BTL_CRITICAL_FINISHES = 5     /* a skill of category 8 takes a target with the ailment it needs */
};

/* The start of btlRollHit's results, the same in both games; the rest are in battle/BtlRolls.h. */
enum BtlHitResult {
    BTL_HIT = 0,
    BTL_HIT_REPELLED = 1,
    BTL_HIT_DRAINED = 2,
    BTL_HIT_NULLED = 3,
    BTL_HIT_MISSED = 5,
    BTL_HIT_KIND6 = 6,            /* from here on: not an attack, told apart by what the skill does */
    BTL_HIT_KIND7 = 7,
    BTL_HIT_KIND8 = 8,
    BTL_HIT_ESCAPE = 9,
    BTL_HIT_KIND11 = 11,
    BTL_HIT_SUMMONS = 12
};

#endif
