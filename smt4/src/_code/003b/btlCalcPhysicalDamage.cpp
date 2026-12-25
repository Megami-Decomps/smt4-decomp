/* NON_MATCHING: 174 lines: float register allocation differs (retail keeps scale in s16, power in s17), retail keeps
 * the 0.0 adjustment in s24 and adds it (this build folds it), and the 0x44a0 flag word is addressed through a separate
 * add. */
#include "battle/BtlMainAccess.h"
#include "common.h"
#include "gamedata/SkillDataLookup.h"
#include "battle/BattleBalanceRow.h"
#include "battle/BtlGlobals.h"
#include "battle/BtlDamage.h"
#include "battle/BattleEntrySummary.h"

extern "C" {

BattleEntrySummary btlEntryBuildSummary(BtlMainState* main, BtlEntry* entry); // declcheck: local (returns the summary by value, as this unit compiles best)
void selectionCopySupportedValue(u32 id, u32* out); // declcheck: local (the shared declaration does not compile here or changes this unit)
s32 playerGetSkillRank(s32 id);

// Damage of a physical skill: (power + (dexterity + strength / 2) * 4.5) / 3 per average hit; of a normal attack
// (skill 0): (strength + weapon power) / 3 for a sword (`weapon` 1), with dexterity for a gun. Then as btlCalcMagicDamage.
s32 btlCalcPhysicalDamage(s32 skillId, s32 weapon, s32 attackerId, s32 defenderId, f32 power, f32 rate,
                 s32 weaponPower, s32 maximumHits, s32 minimumHits)
{
    f32 adjust = 0.0f;
    f32 scale = 1.0f;
    BtlMainState* main = btlGetMainState();
    BtlUnitData* attacker = btlFindEntryBlockByMemberId(main, attackerId);
    BtlUnitData* defender = btlFindEntryBlockByMemberId(main, defenderId);
    if (attacker->flags & 4) scale = 0.8f;

    f32 dexterity = (f32)attacker->dexterity;
    f32 strength = (f32)attacker->strength;
    f32 rateA = btlGetStatStepRate(7, (f32)attackerId);
    f32 rateB = btlGetStatStepRate(10, (f32)defenderId);
    f32 base = rateA * rateB * btlGetPassiveTargetFlagRate(attackerId, defenderId);

    BattleEntrySummary rates = btlEntryBuildSummary(main, btlMainFindEntryByListedId(main, attackerId));
    u32 supported = 0;
    selectionCopySupportedValue(rates.element, &supported);

    s32 rankBonus = 0;
    if ((btlMainFindEntryByListedId(btlGetMainState(), attackerId)->flags & 2) != 0) {
        const SkillDataRecord* record = skillDataFindById(skillId);
        if (record != NULL) rankBonus = skillSumRankBonuses(record, playerGetSkillRank(skillId), 1);
    }

    f32 percent = (f32)(u32)rates.powerPercent * 0.01f;
    f32 divisor = (f32)(maximumHits + minimumHits) * 0.5f;
    f32 damage;
    if (skillId <= 0) {
        if (weapon != 1) {
            damage = (dexterity + (f32)weaponPower) * 0.33333334f * power * rate * base * scale * percent;
        } else {
            damage = (strength + (f32)weaponPower) * 0.33333334f * power * rate * base * scale * percent;
        }
    } else {
        f32 stat = dexterity + strength * 0.5f;
        damage = (power + stat * 4.5f) * 0.33333334f * rate * base * scale * percent / divisor;
    }
    damage = damage + adjust + (f32)rankBonus;

    if ((main->battleFlags & 0x40000) == 0) {
        if (attacker->flags & 4) {
            if (defender->flags & 4) {
                adjust = btlGetBalanceRow()->damageToEnemies;
            } else {
                adjust = btlGetBalanceRow()->damageToParty;
            }
        } else if (defender->flags & 4) {
            adjust = btlGetBalanceRow()->damageToEnemies;
        } else {
            adjust = btlGetBalanceRow()->damageToParty;
        }
        damage = adjust * damage;
    }
    u32 targetPercent = rates.targetTypePercent[defender->targetType];
    if (targetPercent != 0) damage = damage * ((f32)targetPercent * 0.01f);
    return (s32)damage;
}

} /* extern "C" */
