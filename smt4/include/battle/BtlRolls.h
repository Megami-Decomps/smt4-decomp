#ifndef BATTLE_BTLROLLS_H
#define BATTLE_BTLROLLS_H

/* The dice of a battle action: hit, critical, smirk and ailments. docs/battle.md writes the chances out. */

#define BTL_AILMENT_SLOTS 18

#include "battle/BtlMainAccess.h"
#include "battle/BtlAffinityFlags.h"
#include "battle/BtlAilmentList.h"
#include "battle/BtlDamage.h"
#include "battle/BtlEntryLookup.h"
#include "battle/BtlRollResults.h"
#include "battle/BtlStatusFlags.h"
#include "battle/BattleBalanceRow.h"
#include "battle/BattleEntrySummary.h"
#include "gamedata/ConsumableRecord.h"
#include "gamedata/SkillDataLookup.h"
#include "shard/PassiveSkill.h"
#include "util/Random.h"
#include "AsdSDK/AsdMemUtil.h"

#define BTL_AFFINITY_WEAK 0x80000000

/* The rest of btlRollHit's results. */
#define BTL_HIT_CURES 13
#define BTL_HIT_KIND14 14
#define BTL_HIT_SKIPPED 15
#define BTL_HIT_KIND16 16

/* Affinity slots an instant kill rolls for without the target's deathRate. */
#define BTL_SLOT_LIGHT 6
#define BTL_SLOT_DARK 7

/* Bits of BtlMainState.battleFlags, of its editorMask and of encounter.flags the rolls test. */
#define BTL_BATTLE_NO_RANDOM 0x40000          /* attacks always hit, are never critical and inflict what they can */
#define BTL_EDITOR_ALWAYS_WORKS 0x80
#define BTL_EDITOR_ALWAYS_REPELLED 0x100
#define BTL_EDITOR_NO_AILMENTS 0x4000000
#define BTL_EDITOR_ALWAYS_SMIRK (1ULL << 32)
#define BTL_ENCOUNTER_NO_RANDOM 0x20000000

#define BTL_ENTRY_FLAG_ALWAYS_CRITICAL 0x1000
#define BTL_ENTRY_FLAG_WAS_HIT 0x40000000     /* set for BTL_AFFINITY_MARKS_HIT */
#define BTL_ENTRY_FLAG_REPELLED 0x80000000    /* set for BTL_AFFINITY_MARKS_REPEL */

/* SkillDataRecord.costs.fixedCostHigh */
#define SKILL_HIGH_ESCAPE 1
#define SKILL_HIGH_KIND14 4
#define SKILL_HIGH_ALWAYS_WEAKNESS 8          /* counts as hitting a weakness */

#define BTL_UNIT_FLAG_ENEMY 4                 /* BtlUnitData.flags: on the enemies' side */

extern "C" {

void btlEntryBuildSummary(BattleEntrySummary *summary, BtlMainState *battle, const BtlEntry *entry);
u32 btlSkillHitFlags(u32 targetId, u32 element, s32 category, s32 skillElement);
u32 btlGetPassiveAffinityOverride(u32 listedId, u32 slot);
void btlEntryGetPassiveSkillIds(const BtlEntry *entry, u16 *skillIds);
void selectionCopySupportedValue(u32 element, u32 *slot);

/* Whether the entry's action or a passive skill of its goes through what blocks the element. */
u32 btlEntryPiercesElement(const BtlEntry *entry, s32 element);

/* Whether the action hits: a BtlHitResult or one of the results above. `useKind` is the kind of action (1: a normal
 * attack), `attacksOnly` turns everything that is no attack into BTL_HIT_SKIPPED, `preview` keeps the battle
 * unchanged. `*pierced` tells whether the attack got through an affinity. */
s32 btlRollHit(u32 skillId, s32 equipmentId, s32 useKind, s32 attackerId, s32 targetId, s32 attacksOnly, s32 preview,
               u8 *pierced);

/* Whether the action is critical or meets a weakness: a BtlCriticalResult. */
s32 btlRollCritical(u32 skillId, s32 equipmentId, s32 itemId, s32 attackerId, s32 targetId, s32 preview);

/* Whether the combatant smirks after an action whose btlRollCritical result was `critical`. */
u32 btlRollSmirk(s32 listedId, u32 unused, s32 critical);

/* The ailments (bits of statusFlags) the action inflicts on the target. */
u32 btlRollAilments(s32 skillId, s32 equipmentId, s32 itemId, f32 rate, s32 attackerId, s32 targetId, s32 unused);

} /* extern "C" */

/* Lists the ailment kinds of a skill's `ailment`. The critical roll leaves kind 9 out of group 22. */
static __inline void ailmentListFill(AilmentList *list, u32 ailment, u32 element, bool forCritical)
{
    list->count = 0;
    switch (ailment) {
    case BTL_AILMENT_DEATH:
        list->kinds[0] = ailment;
        list->slots[0] = element;
        list->count = 1;
        break;
    case 19:
    case 20:
    case 22:
        ailmentListAdd(list, 5);
        ailmentListAdd(list, 6);
        ailmentListAdd(list, 7);
        ailmentListAdd(list, 8);
        if (ailment != 22 || !forCritical)
            ailmentListAdd(list, 9);
        if (ailment == 22)
            ailmentListAdd(list, 3);
        break;
    default:
        ailmentListAdd(list, ailment);
        break;
    }
}

/* The affinity flags an ailment meets, the target's passive skills included. */
static __inline u32 ailmentGetHitFlags(s32 targetId, u32 slot, s32 category, s32 skillElement)
{
    u32 flags = btlSkillHitFlags(targetId, slot, category, skillElement);
    return btlGetPassiveAffinityOverride(targetId, slot) | flags;
}

#endif
