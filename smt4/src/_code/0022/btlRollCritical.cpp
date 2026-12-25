/* NON_MATCHING: the logic is retail's (tools/behave.py: same calls and result in every run); the code is not yet. */
#include "battle/BtlRolls.h"

extern "C" s32 mapCategoryToDestinationGroup(s32 category);

/* Whether a passive skill of the target hides its weaknesses, which it does while the target has no ailment. */
static __inline bool hidesWeakness(const BtlEntry *target)
{
    btlGetMainState();
    u16 skillIds[10] = {0};
    btlEntryGetPassiveSkillIds(target, skillIds);
    for (s32 i = 0; i < 9; i++) {
        if (skillIds[i] == 0)
            continue;
        const PassiveSkillRecord *passive = passiveSkillLookupRecord(skillIds[i]);
        if (passive != NULL && passive->rolls.hidesWeakness)
            return target->data.statusFlags == 0;
    }
    return false;
}

/* 1 plus what the passive skills of a combatant add to its critical chance. */
static __inline f32 criticalPassiveRate(s32 listedId)
{
    f32 rate = 1.0f;
    BtlEntry *entry = btlMainFindEntryByListedId(btlGetMainState(), listedId);
    if (entry != NULL) {
        s32 bonus = 0;
        u16 skillIds[10] = {0};
        btlEntryGetPassiveSkillIds(entry, skillIds);
        for (s32 i = 0; i < 9; i++) {
            if (skillIds[i] == 0)
                continue;
            const PassiveSkillRecord *passive = passiveSkillLookupRecord(skillIds[i]);
            if (passive != NULL)
                bonus += passive->rolls.criticalBonus;
        }
        rate += (f32)bonus * 0.01f;
    }
    return rate;
}

/* The result of an attack that is not critical. */
static __inline s32 plainResult(u32 affinity, s32 preview, BtlEntry *target)
{
    if ((affinity & BTL_AFFINITY_MARKS_HIT) && !preview)
        target->flags |= BTL_ENTRY_FLAG_WAS_HIT;
    return affinity & BTL_AFFINITY_RESIST ? BTL_CRITICAL_RESISTED : BTL_CRITICAL_NONE;
}

extern "C" s32 btlRollCritical(u32 skillId, s32 equipmentId, s32 itemId, s32 attackerId, s32 targetId, s32 preview)
{
    BtlMainState *battle = btlGetMainState();
    bool physical = false;
    const SkillDataRecord *skill = skillDataFindById(skillId);
    if (skill != NULL) {
        switch (skill->sort.category) {
        case 0:
            physical = true;
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 9:
        case 10:
            return BTL_CRITICAL_NONE;
        }
    }
    const ConsumableRecord *item = itemTableGetItemRecord(itemId);
    if (item != NULL && (item->healHp || item->healMp || item->curesHp || item->curesMp || (item->target & 0x7F)))
        return BTL_CRITICAL_NONE;

    const BtlUnitData *attackerData = btlFindEntryBlockByMemberId(battle, attackerId);
    const BtlUnitData *targetData = btlFindEntryBlockByMemberId(battle, targetId);
    BtlEntry *attacker = btlMainFindEntryByListedId(battle, attackerId);
    BtlEntry *target = btlMainFindEntryByListedId(battle, targetId);
    BtlEntry *actor = btlMainFindEntryByListedId(btlGetMainState(), attackerId);
    BattleEntrySummary summary;
    btlEntryBuildSummary(&summary, btlGetMainState(), actor);
    if (summary.element == 0 || summary.element == 1)
        physical = true;
    u32 affinity = btlSkillHitFlags(targetId, summary.element, summary.category, -1);

    /* A weakness counts unless the target smirks or a passive skill hides it from an attack that does not pierce. */
    if ((affinity & BTL_AFFINITY_WEAK) && !(targetData->statusFlags & BTL_STATUS_SMIRK)) {
        if (!hidesWeakness(target))
            return BTL_CRITICAL_WEAKNESS;
        u32 slot;
        selectionCopySupportedValue(summary.element, &slot);
        if (btlEntryPiercesElement(attacker, (u8)slot))
            return BTL_CRITICAL_WEAKNESS;
    }
    if (skill != NULL) {
        switch (skill->sort.category) {
        case 0:
        case 1:
            if (skill->costs.fixedCostHigh & SKILL_HIGH_ALWAYS_WEAKNESS)
                return BTL_CRITICAL_WEAKNESS;
            break;
        case 2: {
            AilmentList list;
            u32 flags[BTL_AILMENT_SLOTS];
            memClear(list.slots, sizeof(list.slots));
            memClear(flags, sizeof(flags));
            ailmentListFill(&list, skill->attack.ailment, summary.element, true);
            for (s32 i = 0; i < list.count; i++) {
                flags[i] = ailmentGetHitFlags(targetId, list.slots[i], skill->sort.category, -1);
                if ((flags[i] & BTL_AFFINITY_WEAK) && !(targetData->statusFlags & BTL_STATUS_SMIRK) &&
                    !hidesWeakness(target))
                    return BTL_CRITICAL_WEAKNESS;
            }
            break;
        }
        case 8:
            if ((s32)randRange(99) < targetData->deathRate && (targetData->statusFlags & (u16)(1 << skill->defeats)))
                return BTL_CRITICAL_FINISHES;
            break;
        }
    }

    if (btlMainFindEntryByListedId(battle, attackerId)->flags & BTL_ENTRY_FLAG_ALWAYS_CRITICAL)
        return BTL_CRITICAL_HIT;
    if ((battle->encounter.flags & BTL_ENCOUNTER_NO_RANDOM) || (battle->battleFlags & BTL_BATTLE_NO_RANDOM) ||
        !physical)
        return plainResult(affinity, preview, target);

    BattleEntrySummary attack;
    btlEntryBuildSummary(&attack, battle, attacker);
    s32 chance = (s16)attack.criticalRate + (s32)((f32)(attackerData->luck - targetData->luck) * 0.25f) + 1;
    if (chance < 1)
        chance = 1;
    else if (chance > 99)
        chance = 99;
    chance = chance * (s32)(criticalPassiveRate(attackerId) * 100.0f) / 100;
    if (targetData->statusFlags & BTL_STATUS_SMIRK) {
        chance = -1;
    } else if ((attackerData->statusFlags & BTL_STATUS_SMIRK) && attackerData->actionKind == 1) {
        /* A normal attack with a smirk: at least 70% with a gun, else 95%. */
        s32 least = attack.element == 1 ? 70 : 95;
        if (chance < least)
            chance = least;
        else if (chance > 99)
            chance = 99;
    }
    if ((s32)randRange(99) <= chance)
        return BTL_CRITICAL_HIT;
    s32 value = mapCategoryToDestinationGroup(26);
    BtlEntry *entry = btlMainFindEntryByListedId(btlGetMainState(), attackerId);
    if (entry != NULL)
        reinterpret_cast<s16 *>(entry->stat)[26] = value;
    return plainResult(affinity, preview, target);
}
