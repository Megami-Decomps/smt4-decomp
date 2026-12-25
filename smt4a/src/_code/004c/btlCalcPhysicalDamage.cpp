/* NON_MATCHING: the logic is retail's (tools/behave.py: same calls and result in every run); the code is not yet. */
#include "battle/BtlDamageFactors.h"

extern "C" {

/* Damage of a physical skill, or of a normal attack (skill 0) with a `weaponPower`: from the attacker's level and
 * strength (with a little dexterity and luck; a gun, `weapon` 2 or element 1, swaps the two). docs/battle.md writes the
 * formula out. */
s32 btlCalcPhysicalDamage(s32 skillId, s32 weapon, s32 attackerId, s32 targetId, f32 power, f32 rate, s32 weaponPower,
                          s32 maximumHits, s32 minimumHits)
{
    BtlMainStateA *battle = btlGetMainState();
    const BtlUnitDataA *attacker = btlFindEntryBlockByMemberId(battle, attackerId);
    const BtlUnitDataA *target = btlFindEntryBlockByMemberId(battle, targetId);
    f32 level = (f32)(u32)attacker->level;
    f32 strength = (f32)attacker->strength;
    f32 dexterity = (f32)attacker->dexterity;
    f32 luck = (f32)attacker->luck;
    f32 levelTerm = level + 6.0f;
    if (levelTerm < 1.0f)
        levelTerm = 1.0f;
    f32 penalty = levelPenalty(attacker, target);
    f32 sideFactor = attacker->flags & BTL_UNIT_FLAG_ENEMY ? 0.6f : 0.8f;

    f32 stats = btlGetStatStepRate(7, (f32)attackerId) * btlGetStatStepRate(10, (f32)targetId);
    stats = stats * btlGetPassiveTargetFlagRate(attackerId, targetId);
    stats = stats * motionStateRate(attackerId, targetId);
    stats = stats * btlCalcAilmentRateScale(attackerId, targetId);

    BattleEntrySummaryA summary;
    btlEntryBuildSummary(&summary, battle, btlMainFindEntryByListedId(battle, attackerId));
    s32 rankBonus = btlGetSkillPowerBonus(attackerId, skillId);
    f32 averageHits = (f32)(maximumHits + minimumHits) * 0.5f;
    f32 percent = (f32)(u32)summary.base.powerPercent * 0.01f;

    bool gun = skillId > 0 ? summary.base.element == 1 : weapon != 1;
    f32 stat;
    if (gun)
        stat = levelTerm * 0.45f + strength * 0.05f + dexterity * 0.45f + luck * 0.05f;
    else
        stat = levelTerm * 0.45f + strength * 0.45f + dexterity * 0.05f + luck * 0.05f;
    f32 damage;
    if (skillId > 0)
        damage = (power * power * 0.001f + stat * power * 0.01f) * rate * stats * sideFactor * percent * penalty / averageHits;
    else
        damage = (stat + (f32)weaponPower) * (1.0f / 3.0f) * power * rate * stats * sideFactor * percent * penalty;
    return (s32)finishDamage(damage, skillId, rankBonus, battle, attacker, target, targetId, summary);
}

} /* extern "C" */
