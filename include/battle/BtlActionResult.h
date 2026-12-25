#ifndef BATTLE_BTLACTIONRESULT_H
#define BATTLE_BTLACTIONRESULT_H

/* What costs or gives press turns. Up to 8 it is what an action did (BtlUnit.turnResult): the highest value among the
 * action's targets counts, so one repelled target outweighs any number of weaknesses. btlQueuePressTurnChange turns a
 * value into a change of the icons. "One" is a blinking icon, or a solid one when none blinks. */
enum BtlTurnResult {
    BTL_TURN_NORMAL = 0,         /* takes one */
    BTL_TURN_PASS = 1,           /* takes a blinking icon, or makes a solid one blink */
    BTL_TURN_WEAKNESS = 2,       /* makes a solid icon blink, or takes a blinking one */
    BTL_TURN_CRITICAL = 3,       /* as BTL_TURN_WEAKNESS */
    BTL_TURN_NO_EFFECT = 4,      /* takes one */
    BTL_TURN_MISSED = 5,         /* takes two */
    BTL_TURN_NULLED = 6,         /* takes two */
    BTL_TURN_REPELLED = 7,       /* takes all */
    BTL_TURN_DRAINED = 8,        /* takes all */
    BTL_TURN_ONE_B = 9,          /* takes one */
    BTL_TURN_KEEP = 10,          /* changes nothing */
    BTL_TURN_SUMMON = 11,        /* as BTL_TURN_PASS */
    BTL_TURN_TALK = 12,          /* takes one */
    BTL_TURN_ONE_C = 13,         /* takes one */
    BTL_TURN_TALK_FAILED = 14,   /* takes all */
    BTL_TURN_ESCAPE = 15,        /* takes all */
    BTL_TURN_GAIN_1 = 16,        /* 16 to 19 add blinking icons */
    BTL_TURN_GAIN_2 = 17,
    BTL_TURN_GAIN_3 = 18,
    BTL_TURN_GAIN_4 = 19,
    BTL_TURN_LOSE_1 = 20,        /* 20 to 23 take blinking icons first, then solid ones */
    BTL_TURN_LOSE_2 = 21,
    BTL_TURN_LOSE_3 = 22,
    BTL_TURN_LOSE_4 = 23,
    BTL_TURN_RESTORE_1 = 24,     /* Apocalypse: makes a blinking icon solid, or adds a solid one */
    BTL_TURN_RESTORE_8 = 25      /* Apocalypse: adds eight solid icons */
};

/* There are never more icons than this. */
#define BTL_PRESS_TURN_LIMIT 9

/* What an action did to one target (BtlUnitTargetPair.value). */
enum BtlTargetResult {
    BTL_TARGET_MISSED = 1,       /* or nothing happened to it */
    BTL_TARGET_WASTED = 2,       /* the action had nothing left to change */
    BTL_TARGET_AFFECTED = 3
};

/* The kind of a pending command that answers an action with a passive skill. */
#define BTL_COMMAND_COUNTER 4

#endif
