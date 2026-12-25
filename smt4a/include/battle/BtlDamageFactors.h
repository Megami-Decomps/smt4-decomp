#ifndef BATTLE_BTLDAMAGEFACTORS_H
#define BATTLE_BTLDAMAGEFACTORS_H

/* The factors btlCalcPhysicalDamage and btlCalcMagicDamage have in common. */

#include "battle/BtlMainAccess.h"
#include "battle/BtlDamage.h"
#include "battle/BtlEntryA.h"
#include "battle/BtlStatusFlags.h"
#include "battle/BtlBuildSummary.h"
#include "battle/BattleSkillResponseMasks.h"
#include "battle/BtlGlobals.h"
#include "gamedata/SkillDataRecord.h"

/* Bit of BtlUnitDataA.flags: the unit is on the enemies' side. */
#define BTL_UNIT_FLAG_ENEMY 4

extern "C" {
f32 btlCalcAilmentRateScale(u32 sourceId, u32 targetId);
}

/* What both formulas share before the base power: the penalty for a target of a higher level, 2.5% a level and 25%
 * at most, */
static __inline f32 levelPenalty(const BtlUnitDataA *attacker, const BtlUnitDataA *target)
{
    f32 difference = (f32)(u32)attacker->level - (f32)(u32)target->level;
    if (difference < -10.0f)
        difference = -10.0f;
    f32 penalty = 1.0f + difference * 0.025f;
    if (penalty > 1.0f)
        penalty = 1.0f;
    else if (penalty < 0.75f)
        penalty = 0.75f;
    return penalty;
}

/* the attack's own rate against a target whose motionState is set, */
static __inline f32 motionStateRate(u32 attackerId, u32 targetId)
{
    f32 rate = 1.0f;
    BtlMainStateA *battle = btlGetMainState();
    BtlCombatantEntryA *attacker = btlMainFindEntryByListedId(battle, attackerId);
    if (attacker != NULL) {
        BtlCombatantEntryA *target = btlMainFindEntryByListedId(battle, targetId);
        if (target != NULL && target->data.motionState != 0) {
            BattleEntrySummaryA summary;
            btlEntryBuildSummary(&summary, battle, attacker);
            if (summary.unk24 != 0) {
                if (summary.unk24 == 1)
                    rate = 1.5f;
                else if (summary.unk24 == 2)
                    rate = 5.0f;
            }
        }
    }
    return rate;
}

/* and after it: the skill's rank bonus, the difficulty, what the target takes more, and the skill's own rates. */
static __inline f32 finishDamage(f32 damage, u32 skillId, s32 rankBonus, BtlMainStateA *battle,
                                 const BtlUnitDataA *attacker, const BtlUnitDataA *target, s32 targetId,
                                 const BattleEntrySummaryA &summary)
{
    if (rankBonus != 0)
        damage = (1.0f + (f32)rankBonus * 0.01f) * damage;
    if ((battle->stateFlags64.bits & g_btlSkillResponseMasks.alwaysProc) == 0) {
        btlGetBalanceRow();
        if (target->flags & BTL_UNIT_FLAG_ENEMY)
            damage = btlGetBalanceRow()->damageToEnemies * damage;
        else
            damage = btlGetBalanceRow()->damageToParty * damage;
    }
    s32 bonus = btlMainFindEntryByListedId(battle, targetId)->damageTakenBonus;
    if (bonus != 0)
        damage = (f32)(u32)(bonus + 100) * 0.01f * damage;
    if (skillId != 0) {
        const SkillDataRecordA *skill = skillDataFindById(skillId);
        if (skill != NULL && skill->damage.scalesWithSlot6)
            damage = damage * btlGetAffinityPowerScale(target->values[6] >> 10);
    }
    u32 percent = summary.base.targetTypePercent[target->targetType];
    if (percent != 0)
        damage = damage * ((f32)percent * 0.01f);
    return damage;
}

#endif
