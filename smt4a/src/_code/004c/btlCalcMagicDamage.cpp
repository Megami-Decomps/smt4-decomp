/* NON_MATCHING: the logic is retail's (tools/behave.py: same calls and result in every run); the code is not yet. */
#include "battle/BtlDamageFactors.h"

extern "C" {

/* Damage of a magic skill: from the attacker's level and magic (with a little agility and luck), or for a skill that
 * `usesLevel` from the level alone, and the power, which counts squared. docs/battle.md writes the formula out. */
s32 btlCalcMagicDamage(u32 skillId, s32 attackerId, s32 targetId, s32 maximumHits, f32 power, f32 rate, s32 minimumHits)
{
    BtlMainStateA *battle = btlGetMainState();
    const BtlUnitDataA *attacker = btlFindEntryBlockByMemberId(battle, attackerId);
    const BtlUnitDataA *target = btlFindEntryBlockByMemberId(battle, targetId);
    f32 level = (f32)(u32)attacker->level;
    f32 magic = (f32)attacker->magic;
    f32 agility = (f32)attacker->agility;
    f32 luck = (f32)attacker->luck;
    f32 levelTerm = level + 6.0f;
    if (levelTerm < 1.0f)
        levelTerm = 1.0f;
    f32 penalty = levelPenalty(attacker, target);
    f32 sideFactor = attacker->flags & BTL_UNIT_FLAG_ENEMY ? 0.6f : 0.8f;

    f32 stats = btlGetStatStepRate(8, (f32)attackerId) * btlGetStatStepRate(10, (f32)targetId);
    stats = stats * btlGetPassiveTargetFlagRate(attackerId, targetId);
    stats = stats * motionStateRate(attackerId, targetId);
    stats = stats * btlCalcAilmentRateScale(attackerId, targetId);

    BattleEntrySummaryA summary;
    btlEntryBuildSummary(&summary, battle, btlMainFindEntryByListedId(battle, attackerId));
    s32 rankBonus = btlGetSkillPowerBonus(attackerId, skillId);
    f32 averageHits = (f32)(maximumHits + minimumHits) * 0.5f;
    f32 percent = (f32)(u32)summary.base.powerPercent * 0.01f;

    f32 squared = power * power * (1.0f / 150.0f);
    f32 base;
    if (summary.usesLevel)
        base = (level + 6.0f) * 0.5f + level * 0.5f * power * 0.01f;
    else
        base = (levelTerm * 0.45f + magic * 0.45f + agility * 0.05f + luck * 0.05f) * power * 0.01f;
    f32 damage = (base + squared) * rate * stats * sideFactor * percent * penalty / averageHits;
    return (s32)finishDamage(damage, skillId, rankBonus, battle, attacker, target, targetId, summary);
}

} /* extern "C" */
