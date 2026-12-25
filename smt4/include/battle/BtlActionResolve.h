#ifndef SMT4_BATTLE_BTLACTIONRESOLVE_H
#define SMT4_BATTLE_BTLACTIONRESOLVE_H

/* What applying an action to a target calls (btlActionApplyToTarget); docs/battle.md writes the steps out. */

#include "battle/BtlActionResult.h"
#include "battle/BtlActionStats.h"
#include "battle/BtlBuildSummary.h"
#include "battle/BtlDamage.h"
#include "battle/BtlEffectGlobal.h"
#include "battle/BtlEffectLoad.h"
#include "battle/BtlEffectTiming.h"
#include "battle/BtlEntryFlags.h"
#include "battle/BtlGlobals.h"
#include "battle/BtlMainQueries.h"
#include "battle/BtlPendingCommands.h"
#include "battle/BtlRolls.h"
#include "battle/BtlUnitTarget.h"
#include "battle/btlAction.h"

struct ReflectAction;

/* What table 0x11, section 2 adds to a skill: flags bit 1: buffs a guest without counting for it, bit 2: only curing
 * counts as an effect. */
struct SkillEffectRecord {
    /* 0x0 */ u16 skillId;
    /* 0x2 */ u8 unk02[6];
    /* 0x8 */ u32 flags;
};

extern "C" {

const SkillEffectRecord *dataTable11Sub2GetRecord(u32 skillId);

f32 btlGetAffinityRate(u32 attackerId, u32 targetId);
f32 mathScaleThreeHalves(u32 unused, s32 enabled, f32 value);
f32 btlScaleWeakness(f32 value);
u32 btlGetApplicableAilmentMask(u32 skillId, u32 itemId, u32 attackerId, s32 targetId);
f32 btlEntryGetHpDrainRate(u32 listedId);
f32 btlEntryGetMpDrainRate(u32 listedId);
u32 btlSelectSurvivalSkill(u32 listedId);
void btlMarkSurvivalSkillsUsed(u32 listedId);
u32 btlRollPassiveSkill(u32 listedId);
/* Queues the passive skills `target`'s allies answer `attacker` with. */
u32 btlQueueAllyFollowUps(BtlMainState **state, BtlUnit *unit, s32 target, s32 attacker);

s32 battleGetEntryHalfword(u32 id, u32 index);
s32 btlAdjustPropertyClamped(s32 id, s32 stat, s32 delta, s32 preview);
s32 btlGetStatMinimum(u32 stat);
u32 btlGetStatMaximum(u32 stat);
/* The statuses the target gains (`gains`) or else loses when the turn ends: marks the smirk. */
void btlTargetMarkSmirk(BtlMainState *battle, s32 listedId, s32 gains);

/* The acting unit's notes on its targets. */
void frameRangeExtend(BtlMainState **state, BtlUnit *unit, u32 target, s32 frame, s32 startOffset, s32 endOffset);
void btlUnitAddTargetResult(BtlMainState **state, s32 target, s32 result);
void btlUnitClearMatchingPairs(BtlMainState **state, s32 target, s32 result);
u32 btlUnitChangeTargetHp(BtlMainState **state, BtlUnit *unit, s32 target, s32 delta);

/* Queues one hit on `target` for the action display: the reaction, the number, the panel and the changes themselves.
 * Amounts are -1 for none, frames -1 to leave the part out. `defeatKind` is the effect kind a fallen target uses. */
u32 btlQueueHit(s32 frame, BtlUnit *unit, BtlActionRecord *target, s32 critical, s32 hp, s32 mp, s32 unused,
                u32 hpLeft, s32 maxHp, u32 ailments, u32 unk11, s32 defeated, u32 defeatKind, s32 unk14, s32 repelled,
                s32 deathFrame, s32 hitFrame, s32 panelFrame, s32 numberFrame, s32 panelId, s32 ailmentFrame,
                s32 countsForRecords, u32 unk23, u32 unk24, s32 showsNumber);
/* The same for a recovery; `cured` are the ailments it takes off. */
u32 btlQueueHeal(s32 frame, BtlUnit *unit, BtlActionRecord *target, u32 kind, s32 hp, s32 mp, s32 unused, u32 cured,
                 s32 panelFrame, s32 numberFrame, s32 panelId, u32 commandFlags, u32 clearMask);
/* The display of a repelled (value 0) or drained (1) attack. */
void btlReflectInitKind9(s32 frame, BtlUnit *unit, BtlActionRecord *target, u32 value, u32 option);
ReflectAction *btlReflectQueueTargetEntryAction(s32 frame, s32 secondary, BtlUnit *unit, BtlActionRecord *target,
                                                s32 value);
u32 btlReflectQueueTargetWithFollowup(s32 frame, BtlUnit *unit, u32 skillId, BtlActionRecord *target,
                                      s32 followUpFrame, s32 followUpValue);
void btlQueueHelpMessage(s32 frame, BtlUnit *unit, u32 value, u32 messageId, u32 checkDuplicates);
void btlQueueKeyedScalarReflectAction(s32 frame, u32 options, u32 key, s32 mode, s32 checkDuplicates, u32 parameter,
                                      u32 first);
void btlShowListedActionMessage(BtlMainState **state, BtlUnit *unit, s32 id, u32 unused, s32 baseFrame);

/* Whether the battle event script has a trigger for the target's defeat; `queryOnly`: without starting it. */
int btlEventSelectDefeatTrigger(void *event, BtlActionRecord *target, s32 queryOnly);
u16 questGetCurrentRecordValue6(void);
s32 valueRangeSameSide(s32 a, s32 b);
char *btlEffectFindNamedEntry(BtlEffectWork *effects, s32 legion);

extern void *g_btlEvent;

} /* extern "C" */

#endif
