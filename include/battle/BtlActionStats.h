#ifndef BATTLE_BTLACTIONSTATS_H
#define BATTLE_BTLACTIONSTATS_H

/* The combatant counters an action reads and changes: indices of BtlEntry.stat and of BtlCombatantEntryA.properties. */
#define BTL_STAT_HITS_BLOCKED 1      /* hits the combatant repelled, drained or nulled; numbers the pop-ups */
#define BTL_STAT_DAMAGE_TAKEN 2
#define BTL_STAT_ACTIONS_TAKEN 3     /* actions that hit it */
#define BTL_STAT_ATTACK 7            /* the buff steps, -3 to +3 */
#define BTL_STAT_MAGIC 8
#define BTL_STAT_EVASION 9
#define BTL_STAT_DEFENSE 10
#define BTL_STAT_ACCURACY 11

#endif
