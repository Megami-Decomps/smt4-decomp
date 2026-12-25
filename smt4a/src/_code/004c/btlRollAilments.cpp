/* NON_MATCHING: the logic is retail's (tools/behave.py: same calls and result in every run); the code is not yet. */
#include "battle/BtlDamageAmount.h"
#include "battle/BtlRolls.h"
#include "battle/BtlSkillModifiers.h"
#include "code/Code0019_Smt4a.h"
#include "gamedata/GameDataAccess_VariantG.h"
#include "shard/W9_W9Match7_ModifierLists.h"

extern "C" {
s32 FUN_003f21ec(BtlMainStateA *battle);
s32 lcgRandomBetween(s32 minimum, s32 maximum);
s32 skillSumAffinityBonuses(const SkillDataRecordA *skill, s32 affinity, s32 kind);
s32 skillSumRankBonuses(const SkillDataRecordA *skill, s32 rank, s32 kind);
}

/* The bonus kinds of a skill that raise the chance of its ailments. */
#define BONUS_AILMENT 3
#define BONUS_AILMENT_MORE 6

/* SkillDataRecordA.smirkCondition */
#define SMIRK_FOR_AILMENT 1
#define SMIRK_FOR_DAZE 3

/* The skill whose ailments have a chance of their own: 60%, or 20% with battle state bit unk0B8. */
#define FIXED_CHANCE_SKILL 0x189

/* Whether a demon of the party has a negative affinity for the skill. */
static __inline bool isBadAtSkill(const BtlCombatantEntryA *attacker, s32 skillId)
{
    return (attacker->flags & g_btlSkillResponseMasks.sourceKind) &&
           demonGetSkillAffinity(attacker->data.sourceId, skillId) < 0;
}

/* Whether the attacker's smirk gives a skill its extra effect. */
static __inline bool smirkWorks(const BtlCombatantEntryA *attacker, s32 skillId)
{
    return !isBadAtSkill(attacker, skillId) && (attacker->data.statusFlags & BTL_STATUS_SMIRK);
}

/* What the player's rank in the skill, or a demon's affinity for it, adds to the chance. */
static __inline f32 ailmentSkillBonus(s32 attackerId, s32 skillId)
{
    BtlCombatantEntryA *attacker = btlMainFindEntryByListedId(btlGetMainState(), attackerId);
    if (attacker->flags & g_btlSkillResponseMasks.mappedKind) {
        const SkillDataRecordA *skill = skillDataFindById(skillId);
        if (skill != NULL)
            return (f32)skillSumRankBonuses(skill, playerGetSkillRank(skillId), BONUS_AILMENT);
    } else if (attacker->flags & g_btlSkillResponseMasks.sourceKind) {
        const SkillDataRecordA *skill = skillDataFindById(skillId);
        if (skill != NULL) {
            u32 demon = attacker->data.sourceId;
            f32 bonus = (f32)skillSumAffinityBonuses(skill, demonGetSkillAffinity(demon, skillId), BONUS_AILMENT);
            return (f32)skillSumAffinityBonuses(skill, demonGetSkillAffinity(demon, skillId), BONUS_AILMENT_MORE) +
                   bonus;
        }
    } else if (attacker->flags & g_btlSkillResponseMasks.demonKind) {
        const SkillDataRecordA *skill = skillDataFindById(skillId);
        if (skill != NULL) {
            f32 bonus = (f32)skillSumAffinityBonuses(skill, demonCategoryModifier(attacker->data.id, skill),
                                                     BONUS_AILMENT);
            return (f32)skillSumAffinityBonuses(skill, demonCategoryModifier(attacker->data.id, skill),
                                                BONUS_AILMENT_MORE) + bonus;
        }
    }
    return 0.0f;
}

/* 1 less what the target's passive skills take off the chance of an ailment kind. */
static __inline f32 ailmentResistRate(s32 targetId, u32 kind)
{
    f32 rate = 1.0f;
    BtlCombatantEntryA *target = btlMainFindEntryByListedId(btlGetMainState(), targetId);
    if (target != NULL) {
        s32 resist = 0;
        u16 skillIds[10] = {0};
        source4CCopyHalves(target, skillIds);
        for (s32 i = 0; i < 9; i++) {
            if (skillIds[i] == 0)
                continue;
            const Table04ExtraRecord *passive = dataTable41FindById(skillIds[i]);
            if (passive != NULL && passive->rolls.ailmentResist && kind != BTL_AILMENT_DEATH &&
                kind != BTL_AILMENT_SMIRK && kind != 10)
                resist += passive->rolls.ailmentResist;
        }
        rate -= (f32)resist * 0.01f;
    }
    return rate;
}

/* A daze and the ailments it excludes: one of them on the target keeps a daze away, a new one ends the target's daze,
 * and of both at once the daze is dropped. */
static __inline u16 settleDaze(u32 inflicted, BtlUnitDataA *target)
{
    if ((target->statusFlags & BTL_STATUS_EXCLUDES_DAZE) && (inflicted & BTL_STATUS_DAZE))
        inflicted &= ~BTL_STATUS_DAZE;
    if (inflicted & BTL_STATUS_EXCLUDES_DAZE) {
        if (target->statusFlags & BTL_STATUS_DAZE)
            target->statusFlags &= ~BTL_STATUS_DAZE;
        inflicted &= ~BTL_STATUS_DAZE;
    }
    return inflicted;
}

extern "C" u16 btlRollAilments(s32 skillId, s32 itemId, s32 attackerId, s32 targetId)
{
    BtlMainStateA *battle = btlGetMainState();
    const SkillDataRecordA *skill = skillDataFindById(skillId);
    const ConsumableRecordA *item = itemTableGetItemRecord(itemId);
    if (item != NULL && item->skillId != 0)
        skill = skillDataFindById(item->skillId);
    BtlCombatantEntryA *attacker = btlMainFindEntryByListedId(battle, attackerId);
    BtlCombatantEntryA *target = btlMainFindEntryByListedId(battle, targetId);
    BattleEntrySummaryA summary;
    btlEntryBuildSummary(&summary, battle, attacker);
    u32 ailment = summary.base.ailment;
    if (ailment == 0) {
        if (skill != NULL ? skill->usability.target == 0 && skill->usability.unk30[1] == 0 : summary.base.dazeRate == 0)
            return 0;
    }

    f32 rate = (f32)(u32)summary.base.ailmentRate;
    bool fixedChance = false;
    const BtlUnitDataA *acting = btlUnitGet((BtlMainStateA *const *)g_btlScriptUnit)->data;
    if ((u16)acting->actionKind == 2 && acting->actionArg == FIXED_CHANCE_SKILL &&
        !(battle->stateFlags64.bits & g_btlSkillResponseMasks.unk098)) {
        rate = battle->stateFlags64.bits & g_btlSkillResponseMasks.unk0B8 ? 20.0f : 60.0f;
        fixedChance = true;
    }
    f32 dazeRate = (f32)(u32)summary.base.dazeRate;
    if (skill != NULL && skill->smirkCondition == SMIRK_FOR_DAZE && !smirkWorks(attacker, skillId))
        dazeRate = 0.0f;

    BtlCombatantEntryA *actor = btlMainFindEntryByListedId(btlGetMainState(), attackerId);
    BattleEntrySummaryA action;
    btlEntryBuildSummary(&action, btlGetMainState(), actor);
    if (skill != NULL && skill->smirkCondition == SMIRK_FOR_AILMENT && !smirkWorks(attacker, skillId))
        return 0;

    AilmentList list;
    u32 flags[BTL_AILMENT_SLOTS];
    sysMemClear(list.slots, sizeof(list.slots));
    sysMemClear(flags, sizeof(flags));
    ailmentListFill(&list, ailment, summary.base.element, false);
    if ((s32)dazeRate > 0)
        ailmentListAdd(&list, BTL_AILMENT_DAZE);
    s32 skillElement = -1;
    if (skill != NULL &&
        (skill->sort.category == 1 || (skill->sort.category == 4 && skill->usability.target != 0)))
        skillElement = skill->skillProperties.category;

    /* A rate of 255 never fails; else one ailment the target is safe from stops them all, unless it is pierced. */
    if ((s32)rate != 255) {
        for (s32 i = 0; i < list.count; i++) {
            flags[i] = ailmentGetHitFlags(attackerId, targetId, list.slots[i], action.base.category, skillElement);
            u32 slot;
            kindIdStore(list.slots[i], &slot);
            if (!btlEntryPiercesElement(attacker, (u8)slot) && (flags[i] & BTL_AFFINITY_BLOCKS_AILMENT))
                return 0;
        }
    }
    u32 inflicted = ailmentGroupMask(ailment);
    if ((s32)dazeRate > 0)
        inflicted |= BTL_STATUS_DAZE;
    if (target->flags & g_btlSkillResponseMasks.kindD)
        return 0;
    if ((s32)rate == 255)
        return settleDaze(inflicted, &target->data);
    if (battle->markerMasks.bits & g_btlSkillResponseMasks.unk0E8)
        return 0;
    if (battle->markerMasks.bits & g_btlSkillResponseMasks.tierForced)
        return settleDaze(inflicted, &target->data);
    if (battle->stateFlags64.bits & g_btlSkillResponseMasks.alwaysProc)
        inflicted &= ~0x400;
    if (skill != NULL) {
        if (skill->hitEffect.sureAilment)
            return settleDaze(inflicted, &target->data);
        /* Some enemies are only open to a smirk's ailment below 30% of their HP. */
        if (skill->smirkCondition == SMIRK_FOR_AILMENT && (attacker->data.statusFlags & BTL_STATUS_SMIRK) &&
            target->data.candidate != NULL && (target->data.candidate->flags & 0x100)) {
            if (target->data.maxHp * 30 / 100 <= target->data.hp || isBadAtSkill(attacker, skillId))
                return 0;
        }
    }

    f32 agility = statGapBonus(attacker->data.agility, target->data.agility, 30.0f, 4.0f, 0.2f);
    f32 luck = statGapBonus(attacker->data.luck, target->data.luck, 30.0f, 8.0f, 0.4f);
    for (s32 i = 0; i < list.count; i++) {
        u32 kind = list.kinds[i];
        f32 affinity = (f32)(flags[i] & BTL_AFFINITY_PERCENT) * 0.01f;
        f32 base = kind == BTL_AILMENT_DAZE ? dazeRate : rate;

        f32 chance = base + agility + luck + ailmentSkillBonus(attackerId, skillId);
        f32 variation = (f32)lcgRandomBetween(-5, 5);
        if (battle->stateFlags64.bits & g_btlSkillResponseMasks.alwaysProc)
            variation = 0.0f;
        chance += variation * 0.01f * chance;
        chance *= ailmentResistRate(targetId, kind);
        if (chance < base * 0.25f)
            chance = base * 0.25f;
        if (chance > base * 2.0f)
            chance = base * 2.0f;
        chance *= affinity;
        if ((attacker->data.flags & BTL_UNIT_FLAG_ENEMY) && summary.base.targeting == 1)
            chance -= chance * 0.35f;
        if (skill != NULL && skill->usabilityTail.secondCure && !(attacker->flags & g_btlSkillResponseMasks.demonKind))
            chance -= chance * 0.75f;
        if (!(battle->stateFlags64.bits & g_btlSkillResponseMasks.alwaysProc)) {
            if (target->data.flags & BTL_UNIT_FLAG_ENEMY) {
                if (kind == BTL_AILMENT_DEATH)
                    chance = btlGetBalanceRow()->enemyDeathRate * chance;
            } else {
                chance = btlGetBalanceRow()->partyAilmentRate * chance;
                if (kind == BTL_AILMENT_DEATH)
                    chance = btlGetBalanceRow()->partyDeathRate * chance;
            }
        }

        s32 bonus = 0;
        u32 favoured = battle->favouredAilment.kind;
        if (kind == favoured) {
            if ((favoured == 1 || favoured == 5) && (target->data.flags & BTL_UNIT_FLAG_ENEMY))
                bonus = battle->favouredAilment.bonus;
            if ((favoured == 3 || favoured == 5) && !(target->data.flags & BTL_UNIT_FLAG_ENEMY))
                bonus = battle->favouredAilment.bonus;
        }
        if (kind == BTL_AILMENT_DEATH && list.slots[i] != BTL_SLOT_LIGHT && list.slots[i] != BTL_SLOT_DARK &&
            (s32)lcgRandomRange(99) >= target->data.deathRate) {
            chance = -1.0f;
            bonus = -1;
        }
        if (kind == 10 && (target->flags & g_btlSkillResponseMasks.sourceKind)) {
            if (gameFlagIsSet(0x4B6))
                chance += 50.0f;
            if (FUN_003f21ec(battle) && !gameFlagIsSet(0x4C6))
                chance += 50.0f;
        }
        if (!(battle->stateFlags64.bits & g_btlSkillResponseMasks.alwaysProc)) {
            bool fails = (flags[i] & BTL_AFFINITY_PERCENT) == 0;
            if (!fails && fixedChance)
                fails = (s32)lcgRandomRange(99) >= target->data.deathRate;
            if (!fails)
                fails = (s32)lcgRandomRange(99) > (s32)(chance * 100.0f) / 100 + bonus;
            if (fails)
                inflicted &= ~(1u << kind);
        }
    }
    return settleDaze(inflicted, &target->data);
}
