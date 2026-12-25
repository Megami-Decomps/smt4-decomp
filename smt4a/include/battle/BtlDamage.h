#ifndef BATTLE_BTLDAMAGE_H
#define BATTLE_BTLDAMAGE_H

#include "common.h"
#include <stddef.h>

/* The damage calculation; docs/battle.md writes the formulas out. */

/* Bits of a skill's `flags` that decide what it does to HP and MP. */
#define SKILL_FLAG_HALVES_MP 0x800
#define SKILL_FLAG_NO_AMOUNT 0x7F000       /* any of these: the skill changes neither HP nor MP */
#define SKILL_FLAG_LEAVES_ONE_HP 0x80000

/* One row (0x28 bytes) of the battle balance table, one per difficulty. Retail's rows for damage to enemies / to the
 * party: 1.0 / 1.0, 1.7 / 0.3, 0.7 / 1.3, 2.0 / 0.2 and 0.6 / 1.4. */
struct BattleBalanceRowA {
    /* 0x00 */ f32 damageToEnemies;
    /* 0x04 */ f32 partyHitRate;      /* scales the hit chance of everyone but the enemies */
    /* 0x08 */ f32 damageToParty;
    /* 0x0C */ f32 partyAilmentRate;  /* scales the chance of ailments on the party */
    /* 0x10 */ f32 partySmirkRate;    /* scales the smirk chance of the party */
    /* 0x14 */ f32 enemySmirkRate;    /* and of the enemies */
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 partyCriticalRate; /* scales the critical chance of everyone but the enemies */
    /* 0x20 */ f32 partyDeathRate;    /* scales the chance of an instant kill on the party, after partyAilmentRate */
    /* 0x24 */ f32 enemyDeathRate;    /* and on the enemies */
};
typedef char BattleBalanceRowASizeCheck[sizeof(BattleBalanceRowA) == 0x28 ? 1 : -1];

extern "C" {

/* The row of the battle balance table selected by the current difficulty. */
BattleBalanceRowA *btlGetBalanceRow(void);

/* Rate of one of a combatant's buff steps: `stat` 7 physical attack, 8 magic attack, 10 defense (9, 11: used by the
 * hit chance, 9 of evasion and 11 of accuracy). The combatant's id travels as a float. */
f32 btlGetStatStepRate(s32 stat, f32 listedId);

/* IV's rate against a target with entry flag 0x100; always 1.0 here. */
f32 btlGetPassiveTargetFlagRate(u32 attackerId, u32 targetId);

/* Percent a skill's rank (or a demon's affinity for its category) adds to its damage and to its healing. */
s32 btlGetSkillPowerBonus(u32 listedId, u32 skillId);
s32 btlGetSkillHealBonus(u32 listedId, u32 skillId);

/* Power multiplier for the target's affinity state in value slot 6: 1.8 null, 0.1 weak, 2.5 repel or drain, 1.4 resist. */
f32 btlGetAffinityPowerScale(u32 state);

/* Damage of the magic skill `skillId`; `power` is the skill's, `rate` the affinity multiplier. */
s32 btlCalcMagicDamage(u32 skillId, s32 attackerId, s32 targetId, s32 maximumHits, f32 power, f32 rate, s32 minimumHits);

/* Damage of the physical skill `skillId`, or for 0 of a normal attack with a weapon of `weaponPower`. */
s32 btlCalcPhysicalDamage(s32 skillId, s32 weapon, s32 attackerId, s32 targetId, f32 power, f32 rate, s32 weaponPower,
                          s32 maximumHits, s32 minimumHits);

/* HP a healing skill restores: `amount` plus `percent` of the target's maximum. */
s32 btlCalcHealAmount(u32 skillId, s32 sourceId, s32 targetId, s32 percent, f32 amount);

/* HP a skill, an item or (with neither) a normal attack takes from the target (`wantDamage`) or gives it. -1: none. */
s32 btlCalcHpChange(s32 wantDamage, s32 skillId, s32 equipmentId, s32 itemId, f32 rate, s32 attackerId, s32 targetId,
                    s32 unused, s32 useKind);

/* The same for MP. */
s32 btlCalcMpChange(s32 wantDamage, s32 skillId, u32 equipmentId, s32 itemId, f32 rate, s32 attackerId, s32 targetId);

} /* extern "C" */

#endif
