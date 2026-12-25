#ifndef BATTLE_BTLAFFINITYFLAGS_H
#define BATTLE_BTLAFFINITYFLAGS_H

/* What btlSkillHitFlags (IV) and btlGetAffinity (Apocalypse) return: the damage percentage in the low half and these
 * bits. Weakness has a different bit in each game (battle/BtlRolls.h). */
#define BTL_AFFINITY_PERCENT 0xFFFF
#define BTL_AFFINITY_NULL 0x10000
#define BTL_AFFINITY_REPEL 0x20000
#define BTL_AFFINITY_DRAIN 0x40000
#define BTL_AFFINITY_RESIST 0x80000
#define BTL_AFFINITY_BLOCKS_AILMENT 0x170000   /* null, repel, drain and a bit nothing sets */
#define BTL_AFFINITY_MARKS_REPEL 0x200000      /* a repelled attack leaves a flag on the target's entry */
#define BTL_AFFINITY_MARKS_HIT 0x400000        /* so does an attack that got through */

#endif
