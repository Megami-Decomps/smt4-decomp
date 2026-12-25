/* NON_MATCHING: the logic is retail's (tools/behave.py: same calls and result in every run); the code is not yet. */
#include "battle/BtlRolls.h"

/* The result once nothing stands in the way. */
static __inline s32 hitResult(bool cures)
{
    return cures ? BTL_HIT_CURES : BTL_HIT;
}

static __inline void markRepelled(u32 affinity, s32 preview, BtlEntry *target)
{
    if ((affinity & BTL_AFFINITY_MARKS_REPEL) && !preview)
        target->flags |= BTL_ENTRY_FLAG_REPELLED;
}

extern "C" s32 btlRollHit(u32 skillId, s32 equipmentId, s32 useKind, s32 attackerId, s32 targetId, s32 attacksOnly,
                          s32 preview, u8 *pierced)
{
    BtlMainState *battle = btlGetMainState();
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
    const SkillDataRecord *skill = skillDataFindById(skillId);
    bool cures = false;
    if ((s32)skillId > 0) {
        u32 category = skill->sort.category;
        if (attacksOnly) {
            u32 targeting = skill->attackProperties.targeting;
            if (category == 7 || category == 9 || category == 11 || targeting == 7 || targeting == 8 ||
                skill->attack.ailment == BTL_AILMENT_SMIRK)
                return BTL_HIT_SKIPPED;
        }
        if (category == 7 || category == 9)
            return BTL_HIT_KIND6;
        if (category == 11)
            return BTL_HIT_KIND16;
        if (skill->costs.fixedCostHigh & SKILL_HIGH_ESCAPE)
            return BTL_HIT_ESCAPE;
        if (skill->unk4A)
            return BTL_HIT_KIND7;
        if (skill->needsMenuRoom)
            return BTL_HIT_SUMMONS;
        if (skill->costs.fixedCostHigh & SKILL_HIGH_KIND14)
            return BTL_HIT_KIND14;
        cures = skill->rankInfo.rankFlags & 0x7F0000;
    }
    if (!cures && (battle->editorControl.flags & BTL_EDITOR_ALWAYS_REPELLED))
        return BTL_HIT_REPELLED;
    if (battle->editorControl.flags & BTL_EDITOR_ALWAYS_WORKS)
        return hitResult(cures);

    BtlEntry *attacker = btlMainFindEntryByListedId(btlGetMainState(), attackerId);
    BtlEntry *target = btlMainFindEntryByListedId(btlGetMainState(), targetId);
    BattleEntrySummary summary;
    btlEntryBuildSummary(&summary, btlGetMainState(), attacker);
    if ((s32)skillId <= 0 && useKind != 1)
        return BTL_HIT;
    f32 accuracy = (f32)(s16)summary.accuracy * 0.01f;
    if (summary.category == 3 || summary.category == 4)
        return BTL_HIT;

    /* The target's affinity to the element. */
    u32 affinity = btlSkillHitFlags(targetId, summary.element, summary.category, -1);
    u32 slot;
    selectionCopySupportedValue(summary.element, &slot);
    if (btlEntryPiercesElement(attacker, (u8)slot)) {
        if (affinity & (BTL_AFFINITY_NULL | BTL_AFFINITY_DRAIN | BTL_AFFINITY_RESIST)) {
            if (!preview)
                battle->affinity.minimumPercentApplied = 1;
            *pierced = 1;
        }
        if (affinity & BTL_AFFINITY_REPEL) {
            markRepelled(affinity, preview, target);
            return BTL_HIT_REPELLED;
        }
    } else {
        if (affinity & BTL_AFFINITY_DRAIN)
            return BTL_HIT_DRAINED;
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
            memClear(list.slots, sizeof(list.slots));
            memClear(flags, sizeof(flags));
            ailmentListFill(&list, skill->attack.ailment, summary.element, false);
            for (s32 i = 0; i < list.count; i++) {
                flags[i] = ailmentGetHitFlags(targetId, list.slots[i], skill->sort.category, -1);
                if (flags[i] & BTL_AFFINITY_BLOCKS_AILMENT)
                    return BTL_HIT_NULLED;
            }
            return BTL_HIT;
        }
        if (skill->sort.category == 8)
            return BTL_HIT;
    }

    /* These targets cannot evade. */
    if (target->data.statusFlags & (BTL_STATUS_DEALS_LESS | BTL_STATUS_TAKES_MORE | BTL_STATUS_BOUND))
        return hitResult(cures);
    if (battle->encounter.flags & BTL_ENCOUNTER_NO_RANDOM)
        return hitResult(cures);
    if (battle->battleFlags & BTL_BATTLE_NO_RANDOM)
        return hitResult(cures);

    f32 hitStep = btlGetStatStepRate(11, (f32)attackerId);
    f32 evadeStep = btlGetStatStepRate(9, (f32)targetId);
    f32 chance = (f32)(attacker->data.agility - target->data.agility) * 0.35f + 95.0f +
                 (f32)(attacker->data.luck - target->data.luck) * 0.1f;
    chance = chance * (hitStep * evadeStep) * accuracy;
    if (chance < 50.0f)
        chance = 50.0f;
    else if (chance > 98.0f)
        chance = 98.0f;
    if (!(attacker->flags & BTL_ENTRY_FLAG_ENEMY))
        chance = btlGetBalanceRow()->partyHitRate * chance;
    if (attacker->data.statusFlags & BTL_STATUS_SMIRK) {
        if (!(target->data.statusFlags & BTL_STATUS_SMIRK))
            chance = 100.0f;
    } else if (target->data.statusFlags & BTL_STATUS_SMIRK) {
        chance = 15.0f;
    }
    if ((s32)randRange(99) > (s32)chance)
        return BTL_HIT_MISSED;
    return hitResult(cures);
}
