#ifndef BATTLE_BTLROLLS_H
#define BATTLE_BTLROLLS_H

/* The dice of a battle action: hit, critical, smirk and ailments. docs/battle.md writes the chances out. */

#define BTL_AILMENT_SLOTS 21

#include "battle/BtlMainAccess.h"
#include "battle/BtlAffinityFlags.h"
#include "battle/BtlAilmentList.h"
#include "battle/BtlBuildSummary.h"
#include "battle/BtlDamage.h"
#include "battle/BtlEntryLookup.h"
#include "battle/BtlRollResults.h"
#include "battle/BtlStatusFlags.h"
#include "battle/BattleSkillResponseMasks.h"
#include "battle/btlScript.h"
#include "gamedata/ConsumableRecordA.h"
#include "gamedata/SkillDataRecord.h"
#include "util/Random.h"
#include "AsdSDK/AsdMemUtil.h"

#define BTL_AFFINITY_WEAK 0x800000
#define BTL_AFFINITY_WEAK_DRAINED 0x1000000   /* with DRAIN: a weakness turned into draining (property 41) */

/* The rest of btlRollHit's results. */
#define BTL_HIT_KIND13 13                     /* an item with flag 0x10 */
#define BTL_HIT_CURES 14
#define BTL_HIT_KIND15 15
#define BTL_HIT_SKIPPED 16
#define BTL_HIT_KIND17 17

/* Affinity slots an instant kill rolls for without the target's deathRate. */
#define BTL_SLOT_LIGHT 6
#define BTL_SLOT_DARK 7

#define BTL_AILMENT_DAZE 12                   /* its target cannot evade; summary.dazeRate */
#define BTL_STATUS_DAZE 0x1000
/* The kinds that cannot stand beside a daze: 6, 7, 8 and 11. */
#define BTL_STATUS_EXCLUDES_DAZE 0x9C0

#define BTL_ENCOUNTER_NO_RANDOM 0x20000000    /* encounter.statusFlags */

/* SkillDataRecordA.usability.healing */
#define SKILL_HIGH_ESCAPE 0x1000
#define SKILL_HIGH_KIND15 0x2000
#define SKILL_HIGH_ALWAYS_WEAKNESS 0x4000     /* counts as hitting a weakness */

#define BTL_UNIT_FLAG_ENEMY 4                 /* BtlUnitDataA.flags: on the enemies' side */

/* BtlCombatantEntryA.properties */
#define BTL_PROPERTY_SURE_ATTACK 19           /* normal attacks always hit and are critical */
#define BTL_PROPERTY_AILMENT_GUARD 25         /* safe from every ailment that has a slot */

extern "C" {

u32 btlGetAffinity(s32 attackerId, s32 targetId, u32 element, s32 mode, s32 option);
u32 btlGetPassiveAffinityOverride(u32 listedId, u32 slot);
void source4CCopyHalves(const BtlCombatantEntryA *entry, u16 *skillIds);
void kindIdStore(u32 element, u32 *slot);

/* Whether the entry's action or a passive skill of its goes through what blocks the element. */
u32 btlEntryPiercesElement(BtlCombatantEntryA *entry, u32 element);

/* Whether the action hits: a BtlHitResult or one of the results above. `useKind` is the kind of action (1: a normal
 * attack, 8: an item), `attacksOnly` turns everything that is no attack into BTL_HIT_SKIPPED, `preview` keeps the
 * battle unchanged. `*pierced` tells whether the attack got through an affinity. */
s32 btlRollHit(u32 skillId, s32 equipmentId, s32 useKind, s32 attackerId, s32 targetId, s32 attacksOnly, s32 preview,
               u8 *pierced);

/* Whether the action is critical or meets a weakness: a BtlCriticalResult. */
s32 btlRollCritical(u32 skillId, s32 equipmentId, s32 itemId, s32 attackerId, s32 targetId, s32 preview,
                    s32 ignoreSmirk);

/* The ailments (bits of statusFlags) the action inflicts on the target. */
u16 btlRollAilments(s32 skillId, s32 itemId, s32 attackerId, s32 targetId);

} /* extern "C" */

/* Bit of the acting unit's flags: a smirk does not make its attacks critical, nor property 19. */
static __inline bool actingUnitIgnoresSmirk()
{
    return (btlUnitGet((BtlMainStateA *const *)g_btlScriptUnit)->flags & 0x200) != 0;
}

/* The bonus of a difference in agility or luck: `slope` for each point up to `limit`; what lies beyond counts as a
 * share of the lower value, times `farScale`. */
static __inline f32 statGapBonus(s32 mine, s32 theirs, f32 limit, f32 farScale, f32 slope)
{
    f32 gap = (f32)(mine - theirs);
    f32 beyond = 0.0f;
    f32 bonus = 0.0f;
    if (gap > limit) {
        beyond = gap - limit;
        bonus = beyond / (f32)theirs * farScale;
    } else if (gap < -limit) {
        beyond = gap + limit;
        bonus = beyond / (f32)mine * farScale;
    }
    return bonus + (gap - beyond) * slope;
}

/* Lists the ailment kinds of a skill's `ailment`. The critical roll leaves kind 9 out of group 32. */
static __inline void ailmentListFill(AilmentList *list, u32 ailment, u32 element, bool forCritical)
{
    list->count = 0;
    switch (ailment) {
    case 0:
        break;
    case BTL_AILMENT_DEATH:
        list->kinds[0] = ailment;
        list->slots[0] = element;
        list->count = 1;
        break;
    case 29:
    case 30:
    case 32:
        ailmentListAdd(list, 5);
        ailmentListAdd(list, 6);
        ailmentListAdd(list, 7);
        ailmentListAdd(list, 8);
        if (ailment != 32 || !forCritical)
            ailmentListAdd(list, 9);
        if (ailment == 32)
            ailmentListAdd(list, 3);
        break;
    case 33:
        ailmentListAdd(list, 5);
        ailmentListAdd(list, 9);
        ailmentListAdd(list, 8);
        break;
    case 34:
        ailmentListAdd(list, 11);
        ailmentListAdd(list, 6);
        ailmentListAdd(list, 7);
        break;
    case 35:
        ailmentListAdd(list, 11);
        ailmentListAdd(list, 5);
        ailmentListAdd(list, 8);
        break;
    case 36:
        ailmentListAdd(list, 11);
        ailmentListAdd(list, 6);
        ailmentListAdd(list, 8);
        break;
    case 37:
        ailmentListAdd(list, 1);
        ailmentListAdd(list, 3);
        ailmentListAdd(list, 5);
        ailmentListAdd(list, 6);
        ailmentListAdd(list, 7);
        ailmentListAdd(list, 8);
        ailmentListAdd(list, 9);
        ailmentListAdd(list, 11);
        ailmentListAdd(list, 12);
        ailmentListAdd(list, 13);
        break;
    default:
        ailmentListAdd(list, ailment);
        break;
    }
}

/* The statusFlags bits of a skill's `ailment`: one kind or a group of them. */
static __inline u32 ailmentGroupMask(u32 ailment)
{
    switch (ailment) {
    case 0:
        return 0;
    case 29:
    case 30:
        return 0x3E0;
    case 32:
        return 0x3E8;
    case 33:
        return 0x320;
    case 34:
        return 0x8C0;
    case 35:
        return 0x920;
    case 36:
        return 0x940;
    case 37:
        return 0x3BEA;
    default:
        return 1u << ailment;
    }
}

/* The affinity flags an ailment meets, the target's passive skills and its guard included. */
static __inline u32 ailmentGetHitFlags(s32 attackerId, s32 targetId, u32 slot, s32 category, s32 skillElement)
{
    u32 flags = btlGetAffinity(attackerId, targetId, slot, category, skillElement);
    flags |= btlGetPassiveAffinityOverride(targetId, slot);
    if (!(flags & BTL_AFFINITY_BLOCKS_AILMENT)) {
        BtlCombatantEntryA *target = btlMainFindEntryByListedId(btlGetMainState(), targetId);
        if (target != NULL && target->properties[BTL_PROPERTY_AILMENT_GUARD] != 0) {
            switch (slot) {
            case 9:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 17:
            case 18:
            case 19:
                flags |= BTL_AFFINITY_NULL;
                break;
            }
        }
    }
    return flags;
}

#endif
