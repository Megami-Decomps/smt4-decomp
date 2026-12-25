/* NON_MATCHING: the logic is retail's (tools/behave.py: same calls and result in every run); the code is not yet. */
#include "battle/BtlRolls.h"

extern "C" {
u32 FUN_003bf554(u32 targetId);
u32 playerGetSkillRank(u32 skillId);
s32 randomBetween(s32 minimum, s32 maximum);
}

/* What the player's rank in the skill adds to the chance. */
static __inline f32 ailmentRankBonus(s32 attackerId, s32 skillId)
{
    if (btlMainFindEntryByListedId(btlGetMainState(), attackerId)->flags & BTL_ENTRY_FLAG_PLAYER) {
        const SkillDataRecord *skill = skillDataFindById(skillId);
        if (skill != NULL)
            return (f32)skillSumRankBonuses(skill, playerGetSkillRank(skillId), 3);
    }
    return 0.0f;
}

/* 1 less what the target's passive skills take off the chance of an ailment kind. */
static __inline f32 ailmentResistRate(s32 targetId, u32 kind)
{
    f32 rate = 1.0f;
    BtlEntry *target = btlMainFindEntryByListedId(btlGetMainState(), targetId);
    if (target != NULL) {
        s32 resist = 0;
        u16 skillIds[10] = {0};
        btlEntryGetPassiveSkillIds(target, skillIds);
        for (s32 i = 0; i < 9; i++) {
            if (skillIds[i] == 0)
                continue;
            const PassiveSkillRecord *passive = passiveSkillLookupRecord(skillIds[i]);
            if (passive != NULL && passive->rolls.ailmentResist && kind != BTL_AILMENT_DEATH && kind != 2 &&
                kind != BTL_AILMENT_SMIRK && kind != 10)
                resist += passive->rolls.ailmentResist;
        }
        rate -= (f32)resist * 0.01f;
    }
    return rate;
}

/* A skill with one of two flags takes its ailments from FUN_003bf554, which has none. */
static __inline bool hasExtraAilments(const SkillDataRecord *skill)
{
    return skill->use.curesNothing || (skill->costs.fixedCostHigh & 2);
}

extern "C" u32 btlRollAilments(s32 skillId, s32 equipmentId, s32 itemId, f32 affinityRate, s32 attackerId, s32 targetId,
                               s32 unused)
{
    BtlMainState *battle = btlGetMainState();
    const SkillDataRecord *skill = skillDataFindById(skillId);
    const ConsumableRecord *item = itemTableGetItemRecord(itemId);
    if (item != NULL && item->skillId != 0)
        skill = skillDataFindById(item->skillId);
    BtlEntry *attacker = btlMainFindEntryByListedId(battle, attackerId);
    BtlEntry *target = btlMainFindEntryByListedId(battle, targetId);
    BattleEntrySummary summary;
    btlEntryBuildSummary(&summary, battle, attacker);
    u32 ailment = summary.ailment;
    if (ailment == 0) {
        if (skill == NULL)
            return 0;
        if (hasExtraAilments(skill))
            return FUN_003bf554(targetId);
        if (skill->attack.ailment == 0)
            return 0;
    }
    f32 rate = (f32)(u32)summary.ailmentRate;

    BtlEntry *actor = btlMainFindEntryByListedId(btlGetMainState(), attackerId);
    BattleEntrySummary action;
    btlEntryBuildSummary(&action, btlGetMainState(), actor);
    AilmentList list;
    u32 flags[BTL_AILMENT_SLOTS];
    memClear(list.slots, sizeof(list.slots));
    memClear(flags, sizeof(flags));
    ailmentListFill(&list, ailment, summary.element, false);
    s32 skillElement = -1;
    if (skill != NULL && skill->sort.category == 1)
        skillElement = skill->attackProperties.element;

    /* A rate of 255 never fails; else one ailment the target is safe from stops them all. */
    if (summary.ailmentRate != 255) {
        for (s32 i = 0; i < list.count; i++) {
            flags[i] = ailmentGetHitFlags(targetId, list.slots[i], action.category, skillElement);
            if (flags[i] & BTL_AFFINITY_BLOCKS_AILMENT)
                return 0;
        }
    }
    u32 inflicted = ailmentListMask(&list);
    if (target->flags & BTL_ENTRY_FLAG_GUEST)
        return 0;
    if (summary.ailmentRate == 255)
        return inflicted;
    if (battle->editorControl.flags & BTL_EDITOR_NO_AILMENTS)
        return 0;
    if (battle->editorControl.flags & BTL_EDITOR_ALWAYS_WORKS)
        return inflicted;
    if (battle->battleFlags & BTL_BATTLE_NO_RANDOM)
        inflicted &= ~0x400;
    if (skill != NULL && skill->sureAilment)
        return inflicted;

    const BtlUnitData *attackerData = btlFindEntryBlockByMemberId(battle, attackerId);
    const BtlUnitData *targetData = btlFindEntryBlockByMemberId(battle, targetId);
    f32 agility = (f32)(attackerData->agility - targetData->agility) * 0.25f;
    f32 luck = (f32)(attackerData->luck - targetData->luck) * 0.5f;
    for (s32 i = 0; i < list.count; i++) {
        u32 kind = list.kinds[i];
        f32 affinity = (f32)(flags[i] & BTL_AFFINITY_PERCENT) * 0.01f;
        u32 slot = 0;
        selectionCopySupportedValue(list.slots[i], &slot);

        f32 chance = rate + agility + luck + ailmentRankBonus(attackerId, skillId);
        f32 variation = (f32)randomBetween(-5, 5);
        if (battle->battleFlags & BTL_BATTLE_NO_RANDOM)
            variation = 0.0f;
        chance += variation * 0.01f * chance;
        chance *= ailmentResistRate(targetId, kind);
        if (chance < rate * 0.5f)
            chance = rate * 0.5f;
        if (chance > rate * 2.0f)
            chance = rate * 2.0f;
        chance *= affinity;
        if (!(targetData->flags & BTL_UNIT_FLAG_ENEMY))
            chance = btlGetBalanceRow()->partyAilmentRate * chance;

        s32 bonus = 0;
        u32 favoured = battle->favouredAilment.kind;
        if (kind == favoured) {
            if ((favoured == 1 || favoured == 5) && (targetData->flags & BTL_UNIT_FLAG_ENEMY))
                bonus = battle->favouredAilment.bonus;
            if ((favoured == 3 || favoured == 5) && !(targetData->flags & BTL_UNIT_FLAG_ENEMY))
                bonus = battle->favouredAilment.bonus;
        }
        if (kind == BTL_AILMENT_DEATH && list.slots[i] != BTL_SLOT_LIGHT && list.slots[i] != BTL_SLOT_DARK &&
            (s32)randRange(99) >= targetData->deathRate) {
            chance = -1.0f;
            bonus = -1;
        }
        if (!(battle->battleFlags & BTL_BATTLE_NO_RANDOM) && (s32)chance + bonus < (s32)randRange(99))
            inflicted &= ~(1u << kind);
    }
    if (skill != NULL && hasExtraAilments(skill))
        inflicted |= FUN_003bf554(targetId);
    return inflicted;
}
