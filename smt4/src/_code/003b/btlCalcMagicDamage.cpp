/* NON_MATCHING: same operations and call order as retail; retail keeps the 0.0f term in s22, the attacker/target ids in r6/r8 and the skill bonus in r8 across the attack-info copy, and moves base/rate with one vmov.f64; the build allocates r6-r9/fp and s17-s21 differently. */
#include "battle/BtlMainAccess.h"
#include "common.h"
#include "gamedata/SkillDataLookup.h"
#include "battle/BattleBalanceRow.h"
#include "battle/BtlGlobals.h"
#include "battle/BtlDamage.h"
#include "battle/BattleEntrySummary.h"

extern "C" {
BattleEntrySummary btlEntryBuildSummary(BtlMainState *state, BtlEntry *entry); // declcheck: local (returns the summary by value, as this unit compiles best)
void selectionCopySupportedValue(u16 value, u32 *output); // declcheck: local (the shared declaration does not compile here or changes this unit)
u32 playerGetSkillRank(u32 skillId);

// Damage of a magic skill: (power + magic * 4.5) / 3 per average hit, times the affinity rate, the buff steps of attacker
// (magic attack) and target (defense), 0.8 for an enemy, the difficulty and the skill's percentage for the target's type.
// The player's rank bonus is added before the last two.
s32 btlCalcMagicDamage(u32 skillId, s32 attackerId, s32 targetId, s32 maximumHits, f32 power, f32 rate, s32 minimumHits)
{
    f32 zero = 0.0f;
    f32 sideFactor = 1.0f;
    BtlMainState *state = btlGetMainState();
    BtlUnitData *attacker = btlFindEntryBlockByMemberId(state, attackerId);
    BtlUnitData *target = btlFindEntryBlockByMemberId(state, targetId);
    f32 magic = (f32)attacker->magic;
    if (attacker->flags & 4) {
        sideFactor = 0.8f;
    }
    f32 attackerStat = btlGetStatStepRate(8, (f32)attackerId);
    f32 targetStat = btlGetStatStepRate(10, (f32)targetId);
    f32 stats = attackerStat * targetStat * btlGetPassiveTargetFlagRate(attackerId, targetId);

    BattleEntrySummary info = btlEntryBuildSummary(state, btlMainFindEntryByListedId(state, attackerId));
    u32 supported = 0;
    selectionCopySupportedValue(info.element, &supported);

    s32 skillBonus = 0;
    if ((btlMainFindEntryByListedId(btlGetMainState(), attackerId)->flags & 2) != 0) {
        const SkillDataRecord *record = skillDataFindById(skillId);
        if (record != NULL) {
            skillBonus = skillSumRankBonuses(record, playerGetSkillRank(skillId), 1);
        }
    }

    f32 damage = (power + magic * 4.5f) * 0.33333334f * rate * stats * sideFactor * ((f32)info.powerPercent * 0.01f) /
                     ((f32)(maximumHits + minimumHits) * 0.5f) +
                 zero + (f32)skillBonus;
    if ((state->battleFlags & 0x40000) == 0) {
        if (attacker->flags & 4) {
            if ((target->flags & 4) != 0) {
                damage = btlGetBalanceRow()->damageToEnemies * damage;
            } else {
                damage = btlGetBalanceRow()->damageToParty * damage;
            }
        } else if ((target->flags & 4) != 0) {
            damage = btlGetBalanceRow()->damageToEnemies * damage;
        } else {
            damage = btlGetBalanceRow()->damageToParty * damage;
        }
    }
    u32 percent = info.targetTypePercent[target->targetType];
    if (percent != 0) {
        damage = damage * ((f32)percent * 0.01f);
    }
    return (s32)damage;
}
}
