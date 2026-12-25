/* NON_MATCHING: the logic is retail's (tools/behave.py: same calls and result in every run); the code is not yet.
 * Retail also asks, among the attacks that pierce, for a repelled one that pierces nothing, which cannot happen. */
#include "battle/BtlDamageAmount.h"
#include "battle/BtlRolls.h"

/* The result once nothing stands in the way. */
static __inline s32 hitResult(bool cures)
{
    return cures ? BTL_HIT_CURES : BTL_HIT;
}

static __inline void markRepelled(u32 affinity, s32 preview, BtlCombatantEntryA *target)
{
    if ((affinity & BTL_AFFINITY_MARKS_REPEL) && !preview)
        target->flags |= g_btlSkillResponseMasks.unk068;
}

extern "C" s32 btlRollHit(u32 skillId, s32 equipmentId, s32 useKind, s32 attackerId, s32 targetId, s32 attacksOnly,
                          s32 preview, u8 *pierced)
{
    BtlMainStateA *battle = btlGetMainState();
    BtlCombatantEntryA *attacker = btlMainFindEntryByListedId(battle, attackerId);
    BtlCombatantEntryA *target = btlMainFindEntryByListedId(battle, targetId);
    *pierced = 0;
    switch (useKind) {
    case 9:
    case 10:
    case 12:
        return BTL_HIT_KIND6;
    case 11:
        return BTL_HIT_KIND11;
    case 14:
        return BTL_HIT_KIND8;
    }
    if (skillId == 0xFFFF)
        return BTL_HIT_KIND6;

    /* Skills that are no attack have a result of their own. */
    const SkillDataRecordA *skill = skillDataFindById(skillId);
    bool cures = false;
    if ((s32)skillId > 0) {
        u32 category = skill->sort.category;
        if (attacksOnly) {
            u32 targeting = skill->effectProperties.targeting;
            if (category == 7 || category == 9 || category == 11 || targeting == 7 || targeting == 8 ||
                skill->usability.target == BTL_AILMENT_SMIRK)
                return BTL_HIT_SKIPPED;
        }
        if (category == 7 || category == 9)
            return BTL_HIT_KIND6;
        if (category == 11)
            return BTL_HIT_KIND17;
        if (skill->usability.healing & SKILL_HIGH_ESCAPE)
            return BTL_HIT_ESCAPE;
        if (skill->hitEffect.unk56)
            return BTL_HIT_KIND7;
        if (skill->usabilityTail.summons)
            return BTL_HIT_SUMMONS;
        if (skill->usability.healing & SKILL_HIGH_KIND15)
            return BTL_HIT_KIND15;
        cures = skill->flags & 0x7F000;
        /* A skill made for a target with an ailment misses all others. */
        u32 needed = skill->usabilityTail.secondCure;
        if (needed != 0 && !(target->data.statusFlags & ailmentGroupMask(needed)))
            return BTL_HIT_MISSED;
    }
    if (!cures) {
        if (battle->markerMasks.bits & g_btlSkillResponseMasks.unk110)
            return BTL_HIT_MISSED;
        if (battle->markerMasks.bits & g_btlSkillResponseMasks.unk0C8)
            return BTL_HIT_REPELLED;
    }
    if (battle->markerMasks.bits & g_btlSkillResponseMasks.tierForced)
        return hitResult(cures);

    BattleEntrySummaryA summary;
    btlEntryBuildSummary(&summary, btlGetMainState(), attacker);
    if ((s32)skillId <= 0 && useKind != 1) {
        if (useKind == 8) {
            const ConsumableRecordA *item = itemTableGetItemRecord(attacker->data.actionArg);
            if (item != NULL && (item->flags & 0x10))
                return BTL_HIT_KIND13;
        }
        return BTL_HIT;
    }
    f32 accuracy = (f32)(s16)summary.base.accuracy * 0.01f;
    if (summary.base.category == 3 || summary.base.category == 4)
        return BTL_HIT;

    /* The target's affinity to the element. */
    u32 affinity = btlGetAffinity(attackerId, targetId, summary.base.element, summary.base.category, -1);
    u32 slot;
    kindIdStore(summary.base.element, &slot);
    if (btlEntryPiercesElement(attacker, (u8)slot)) {
        if (affinity & (BTL_AFFINITY_NULL | BTL_AFFINITY_REPEL | BTL_AFFINITY_DRAIN | BTL_AFFINITY_RESIST)) {
            if (!preview)
                battle->encounterExclusions.minimumPercentApplied = 1;
            *pierced = 1;
        }
    } else {
        if (affinity & BTL_AFFINITY_DRAIN) {
            if (affinity & BTL_AFFINITY_WEAK_DRAINED)
                target->flags |= g_btlSkillResponseMasks.allyKind;
            return BTL_HIT_DRAINED;
        }
        if (affinity & BTL_AFFINITY_REPEL) {
            markRepelled(affinity, preview, target);
            return BTL_HIT_REPELLED;
        }
        if (affinity & BTL_AFFINITY_NULL)
            return BTL_HIT_NULLED;
    }

    if (skill != NULL) {
        if (skill->sort.category == 2) {
            /* An ailment skill: null if the target is safe from one of its ailments. The ailment itself is rolled by
             * btlRollAilments. */
            AilmentList list;
            u32 flags[BTL_AILMENT_SLOTS];
            sysMemClear(list.slots, sizeof(list.slots));
            sysMemClear(flags, sizeof(flags));
            ailmentListFill(&list, skill->usability.target, summary.base.element, false);
            for (s32 i = 0; i < list.count; i++) {
                flags[i] = ailmentGetHitFlags(attackerId, targetId, list.slots[i], skill->sort.category, -1);
                if (flags[i] & BTL_AFFINITY_BLOCKS_AILMENT)
                    return BTL_HIT_NULLED;
            }
            return BTL_HIT;
        }
        if (skill->sort.category == 8)
            return BTL_HIT;
    }
    if (summary.powerPerAilment != 0 && flagsCountSelectedBits(target->data.statusFlags) == 0)
        return BTL_HIT_MISSED;

    /* These targets cannot evade. */
    if (target->data.statusFlags & (BTL_STATUS_DEALS_LESS | BTL_STATUS_TAKES_MORE | BTL_STATUS_BOUND | BTL_STATUS_DAZE))
        return hitResult(cures);
    if (battle->encounter.statusFlags & BTL_ENCOUNTER_NO_RANDOM)
        return hitResult(cures);
    if (battle->stateFlags64.bits & g_btlSkillResponseMasks.alwaysProc)
        return hitResult(cures);
    if (attacker->flags & g_btlSkillResponseMasks.unk078) {
        if ((skill != NULL && skill->sort.category == 0) || attacker->data.actionKind == 1)
            return BTL_HIT;
    }
    if (!actingUnitIgnoresSmirk()) {
        BtlCombatantEntryA *entry = btlMainFindEntryByListedId(btlGetMainState(), attackerId);
        if (entry != NULL && entry->properties[BTL_PROPERTY_SURE_ATTACK] > 0)
            return hitResult(cures);
    }

    f32 hitStep = btlGetStatStepRate(11, (f32)attackerId);
    f32 evadeStep = btlGetStatStepRate(9, (f32)targetId);
    f32 chance = statGapBonus(attacker->data.agility, target->data.agility, 50.0f, 10.0f, 0.35f) + 95.0f +
                 statGapBonus(attacker->data.luck, target->data.luck, 50.0f, 3.0f, 0.1f);
    chance = chance * (hitStep * evadeStep) * accuracy;
    if (chance < 50.0f)
        chance = 50.0f;
    else if (chance > 98.0f)
        chance = 98.0f;
    /* The party's own units miss more below level 16: by 10 at level 1. */
    if ((attacker->data.record != NULL || attacker->data.sourceId != 0) && attacker->data.level < 16) {
        f32 penalty = -10.0f;
        for (s32 level = 1; level < attacker->data.level; level++)
            penalty += 0.625f;
        chance += penalty;
    }
    if (!(attacker->flags & g_btlSkillResponseMasks.demonKind))
        chance = btlGetBalanceRow()->partyHitRate * chance;
    if ((attacker->data.statusFlags & BTL_STATUS_SMIRK) && !(target->data.statusFlags & BTL_STATUS_SMIRK))
        chance = 100.0f;
    if ((s32)lcgRandomRange(99) > (s32)chance)
        return BTL_HIT_MISSED;
    return hitResult(cures);
}
