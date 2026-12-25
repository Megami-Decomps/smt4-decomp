#ifndef BATTLE_BTLDAMAGE_H
#define BATTLE_BTLDAMAGE_H

#include "common.h"

/* The damage calculation; docs/battle.md writes the formulas out. */

/* Bits of a skill's rankInfo.rankFlags that decide what it does to HP and MP. */
#define SKILL_FLAG_HALVES_MP 0x8000
#define SKILL_FLAG_NO_AMOUNT 0x7F0000      /* any of these: the skill changes neither HP nor MP */
#define SKILL_FLAG_LEAVES_ONE_HP 0x800000

extern "C" {

/* Rate of one of a combatant's buff steps: `stat` 7 physical attack, 8 magic attack, 10 defense (9, 11: used by the
 * hit chance, 9 of evasion and 11 of accuracy). The combatant's id travels as a float. */
f32 btlGetStatStepRate(s32 stat, f32 listedId);

/* Rate of the attacker's passive skills against a target with entry flag 0x100. */
f32 btlGetPassiveTargetFlagRate(u32 attackerId, u32 targetId);

/* Damage of the magic skill `skillId`; `power` is the skill's, `rate` the affinity multiplier. */
s32 btlCalcMagicDamage(u32 skillId, s32 attackerId, s32 targetId, s32 maximumHits, f32 power, f32 rate, s32 minimumHits);

/* Damage of the physical skill `skillId`, or for 0 of a normal attack with a weapon of `weaponPower`. */
s32 btlCalcPhysicalDamage(s32 skillId, s32 weapon, s32 attackerId, s32 targetId, f32 power, f32 rate, s32 weaponPower,
                          s32 maximumHits, s32 minimumHits);

/* HP a skill, an item or (with neither) a normal attack takes from the target (`wantDamage`) or gives it. -1: none. */
s32 btlCalcHpChange(s32 wantDamage, s32 skillId, s32 equipmentId, s32 itemId, f32 rate, s32 attackerId, s32 targetId,
                    s32 unused, s32 useKind);

/* The same for MP. */
s32 btlCalcMpChange(s32 wantDamage, s32 skillId, u32 equipmentId, s32 itemId, f32 rate, s32 attackerId, s32 targetId);

} /* extern "C" */

#endif
