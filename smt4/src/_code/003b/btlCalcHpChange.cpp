/* NON_MATCHING: the logic is retail's (tools/behave.py: same calls and result in every run); the code is not yet. */
#include "battle/BtlMainAccess.h"
#include "battle/BtlDamage.h"
#include "battle/BtlEntryLookup.h"
#include "battle/BtlStatusFlags.h"
#include "battle/BattleEntrySummary.h"
#include "gamedata/AffinityState.h"
#include "gamedata/ConsumableRecord.h"
#include "gamedata/EquipmentRecord.h"
#include "gamedata/FlagBitTests.h"
#include "gamedata/SkillDataLookup.h"
#include "gamedata/UnitRecordAccess.h"
#include "util/Random.h"

extern "C" {

void btlEntryBuildSummary(BattleEntrySummary *summary, BtlMainState *battle, const BtlEntry *entry);
f32 battleGetPassiveAffinityMultiplier(u32 listedId, u32 affinity);
u32 playerGetSkillRank(u32 skillId);

/* The kind of passive skill that strengthens healing (battleGetPassiveAffinityMultiplier). */
#define PASSIVE_KIND_HEALING 20

/* Damage after the two status bits that change it. */
static __inline s32 applyStatusToDamage(s32 damage, const BtlEntry *attacker, const BtlEntry *target)
{
    if (attacker->data.statusFlags & BTL_STATUS_DEALS_LESS)
        damage -= damage * 25 / 100;
    if (target->data.statusFlags & BTL_STATUS_TAKES_MORE)
        damage += damage * 25 / 100;
    return damage;
}

/* A skill's fixed damage; `timesResists` multiplies it by the elements the target nulls, repels or drains. */
static __inline s32 fixedSkillDamage(const SkillDataRecord *skill, const BtlEntry *target)
{
    s32 damage = skill->fixedDamage;
    if (skill->timesResists) {
        s32 count = 0;
        for (s32 i = 0; i < 18; i++) {
            if (i >= 8 && i <= 16)      /* not elements: the ailments */
                continue;
            u32 state = target->data.values[i] >> 10;
            if (state != AFFINITY_NORMAL && state != AFFINITY_RESIST && state != AFFINITY_WEAK)
                count++;
        }
        damage *= count;
        if (damage >= 1000)
            damage = 999;
    }
    return damage;
}

/* The amount a healing skill restores by its power, the skill's rank and the healer's passives. */
static __inline s32 healingAmount(s32 skillId, s32 healerId, f32 power)
{
    s32 rankBonus = 0;
    if (btlMainFindEntryByListedId(btlGetMainState(), healerId)->flags & BTL_ENTRY_FLAG_PLAYER) {
        const SkillDataRecord *skill = skillDataFindById(skillId);
        if (skill != NULL)
            rankBonus = skillSumRankBonuses(skill, playerGetSkillRank(skillId), 2);
    }
    return (s32)(power * battleGetPassiveAffinityMultiplier(healerId, PASSIVE_KIND_HEALING) + (f32)rankBonus);
}

/* The HP a skill, an item or (with neither) a normal attack of `attackerId` takes from `targetId` (`wantDamage`) or
 * restores to it; -1 when that does not apply. A target id of BTL_ENTRY_COUNT and up is a unit in reserve. */
s32 btlCalcHpChange(s32 wantDamage, s32 skillId, s32 equipmentId, s32 itemId, f32 rate, s32 attackerId, s32 targetId,
                    s32 unused, s32 useKind)
{
    BtlMainState *battle = btlGetMainState();
    const SkillDataRecord *skill = skillDataFindById(skillId);
    const ConsumableRecord *item = itemTableGetItemRecord(itemId);
    BtlEntry *attacker = btlMainFindEntryByListedId(battle, attackerId);
    BtlEntry *target = btlMainFindEntryByListedId(battle, targetId);
    BattleEntrySummary summary;
    btlEntryBuildSummary(&summary, battle, attacker);

    s32 damage = -1;
    s32 healing = -1;
    bool varies = true;     /* the damage gets a random bonus */
    if (!summary.hpDrainPercent && summary.mpDrainPercent)
        return -1;          /* it drains MP only */

    if (skill != NULL) {
        u32 skillFlags = skill->rankInfo.rankFlags;
        if ((skillFlags & SKILL_FLAG_HALVES_MP) || (skillFlags & SKILL_FLAG_NO_AMOUNT))
            return -1;
        f32 power = (f32)skill->damage.power;
        switch (skill->sort.category) {
        case 0:             /* physical */
            if (skill->fixedDamage != 0) {
                damage = fixedSkillDamage(skill, target);
                varies = false;
            } else {
                damage = btlCalcPhysicalDamage(skillId, 0, attackerId, targetId, power, rate, 0, summary.maximumHits,
                                               summary.minimumHits);
                damage = applyStatusToDamage(damage, attacker, target);
            }
            break;
        case 1:             /* magic */
            if (skillFlags & SKILL_FLAG_LEAVES_ONE_HP) {
                damage = target->data.hp - 1;
                varies = false;
            } else if (skill->halvesHp) {
                damage = target->data.hp / 2 + (target->data.hp % 2 > 0);
                varies = false;
            } else if (skill->hpPercent) {
                damage = target->data.hp * skill->hpPercent / 100;
                varies = false;
            } else if (skill->fixedDamage != 0) {
                damage = fixedSkillDamage(skill, target);
                varies = false;
            } else {
                damage = btlCalcMagicDamage(skillId, attackerId, targetId, summary.maximumHits, power, rate,
                                            summary.minimumHits);
                if (summary.hpDrainPercent) {
                    damage /= 3;
                    if (damage > 100)
                        damage = 100;
                }
                damage = applyStatusToDamage(damage, attacker, target);
            }
            break;
        case 3:             /* healing */
            if (skill->use.healAmount == 4000) {
                healing = target != NULL ? target->data.maxHp : gameGetUnitRecord(targetId - BTL_ENTRY_COUNT)->maxHp;
            } else if (skill->percentCost != 0) {
                s32 maxHp = target != NULL ? target->data.maxHp : gameGetUnitRecord(targetId - BTL_ENTRY_COUNT)->maxHp;
                healing = maxHp * skill->percentCost / 100;
            } else {
                healing = healingAmount(skillId, attackerId, (f32)(u32)skill->use.healAmount);
            }
            if (target != NULL ? (target->data.statusFlags & BTL_STATUS_HEALS_ONE) != 0
                               : flagWordTestBit(gameGetUnitRecord(targetId - BTL_ENTRY_COUNT), 3) != 0) {
                if (healing > 1)
                    healing = 1;
            }
            if (healing < 0)
                healing = 1;
            break;
        case 8:
            if (skill->defeats) {
                if (target->data.hp == 1)
                    damage = 0;
                else
                    damage = useKind == 5 ? target->data.hp - 1 : 1;
                varies = false;
            }
            break;
        }
    } else if (item != NULL) {
        if (item->healHp != 0)
            healing = item->healHp;
        if (item->curesHp != 0) {
            s16 maxHp = targetId < BTL_ENTRY_COUNT ? btlFindEntryBlockByMemberId(battle, targetId)->maxHp
                                                   : gameGetUnitRecord(targetId - BTL_ENTRY_COUNT)->maxHp;
            healing = (s32)((f32)(maxHp * item->curesHp) * 0.01f);
        }
        if (targetId < BTL_ENTRY_COUNT ? (target->data.statusFlags & BTL_STATUS_HEALS_ONE) != 0
                                       : flagWordTestBit(gameGetUnitRecord(targetId - BTL_ENTRY_COUNT), 3) != 0) {
            if (healing > 1)
                healing = 1;
        }
    } else {
        s32 weapon;         /* 1: sword or claw, 2: gun */
        if (attacker->flags & (BTL_ENTRY_FLAG_PLAYER | 4))
            weapon = itemTableGetEquipmentRecord(equipmentId)->slot == 2 ? 1 : 2;
        else
            weapon = summary.element == 1 ? 2 : 1;
        damage = btlCalcPhysicalDamage(0, weapon, attackerId, targetId, 1.0f, rate, (s16)summary.power,
                                       summary.maximumHits, summary.minimumHits);
        damage = applyStatusToDamage(damage, attacker, target);
    }

    if (!(battle->battleFlags & 0x40000) && varies && damage > 0 && !(battle->editorMask & (0x40ULL << 32)) &&
        !(battle->encounter.flags & 0x20000000))
        damage += randRange(15);
    if (!wantDamage)
        return healing;
    if (summary.hpDrainPercent && damage > target->data.maxHp)
        damage = target->data.maxHp;
    return damage;
}

} /* extern "C" */
