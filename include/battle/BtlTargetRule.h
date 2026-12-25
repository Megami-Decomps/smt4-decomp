/* The rules the battle AI picks an action's target by (btlSelectTargetByRule). An AI script names a rule with one of the
 * scrComm_Battle_Target* commands. Among the combatants the action can reach, the rule keeps those that fit and one of
 * them is drawn at random, unless noted. `argument` is the script's argument. */
#ifndef BATTLE_BTLTARGETRULE_H
#define BATTLE_BTLTARGETRULE_H

#include "common.h"

enum BtlTargetRule {
    BTL_TARGET_HP_RANK = 0x01,         /* mostly the highest HP, sometimes the second or third highest */
    BTL_TARGET_RANDOM = 0x02,          /* anyone */
    BTL_TARGET_LOWEST_HP = 0x03,       /* no draw */
    BTL_TARGET_HIGHEST_HP = 0x04,      /* no draw */
    BTL_TARGET_LOWEST_MP = 0x05,       /* no draw */
    BTL_TARGET_HIGHEST_MP = 0x06,      /* no draw */
    BTL_TARGET_STATUS = 0x07,          /* has the status `argument` (a bit number) */
    BTL_TARGET_NOT_STATUS = 0x08,
    BTL_TARGET_STATUS_B = 0x09,        /* the same as 0x07; no script command uses it */
    BTL_TARGET_NOT_STATUS_B = 0x0A,    /* the same as 0x08; no script command uses it */
    BTL_TARGET_GUEST = 0x0B,           /* the guest that fights beside the party */
    BTL_TARGET_NOT_GUEST = 0x0C,
    BTL_TARGET_ID = 0x0D,              /* the combatants whose id is `argument` */
    BTL_TARGET_NOT_ID = 0x0E,
    BTL_TARGET_SELF = 0x0F,            /* the acting unit itself; no draw */
    BTL_TARGET_OTHER = 0x10,           /* anyone but the acting unit */
    BTL_TARGET_REPELS = 0x11,          /* 0x11-0x18, 0x1B: by the affinity to element `argument` */
    BTL_TARGET_DRAINS = 0x12,
    BTL_TARGET_NULLS = 0x13,
    BTL_TARGET_WEAK = 0x14,
    BTL_TARGET_NOT_REPELS = 0x15,
    BTL_TARGET_NOT_DRAINS = 0x16,
    BTL_TARGET_NOT_NULLS = 0x17,
    BTL_TARGET_NOT_WEAK = 0x18,
    BTL_TARGET_STAT_RAISED = 0x19,     /* battle stat `argument` is raised */
    BTL_TARGET_STAT_LOWERED = 0x1A,
    BTL_TARGET_CAN_HURT = 0x1B,        /* neither nulls, repels nor drains element `argument` */

    /* Apocalypse only */
    BTL_TARGET_HP_LOST = 0x1C,         /* has lost at least `argument` HP */
    BTL_TARGET_HP_PERCENT = 0x1D,      /* has at most `argument` percent of its HP */
    BTL_TARGET_SLOT_FLAG = 0x1E,       /* the flag of element `argument` is set (BtlUnitDataA.slotFlags) */
    BTL_TARGET_WEAK_OR_NORMAL = 0x1F,  /* 0x1F-0x23: by the affinity to element `argument` */
    BTL_TARGET_RESISTS = 0x20,
    BTL_TARGET_NOT_RESISTS = 0x21,
    BTL_TARGET_NORMAL = 0x22,
    BTL_TARGET_NOT_NORMAL = 0x23,
    BTL_TARGET_MP_PERCENT = 0x24,      /* has at most `argument` percent of its MP */
    BTL_TARGET_LOWEST_LEVEL = 0x25
};

#endif
