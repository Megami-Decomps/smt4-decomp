#ifndef BATTLE_BTLSTATUSFLAGS_H
#define BATTLE_BTLSTATUSFLAGS_H

/* Bits of a combatant's statusFlags the damage code tests, the same in both games. The names say what the bit does
 * there; only the smirk is told from its effects (charged attacks, dropped after use) as the state the games show. */
#define BTL_STATUS_HEALS_ONE 0x8       /* healing restores 1 point at most */
#define BTL_STATUS_SMIRK 0x10
#define BTL_STATUS_TAKES_MORE 0x80     /* takes 25% more damage */
#define BTL_STATUS_BOUND 0x100        /* cannot evade, as with the bits above and below */
#define BTL_STATUS_DEALS_LESS 0x200    /* deals 25% less damage */

#endif
