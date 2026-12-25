#ifndef SMT4A_BATTLE_BTLACTIONRESOLVE_H
#define SMT4A_BATTLE_BTLACTIONRESOLVE_H

/* What applying an action to a target calls (btlActionApplyToTarget); docs/battle.md writes the steps out. */

#include "battle/BattleEventAction.h"
#include "battle/BtlActionResult.h"
#include "battle/BtlActionStats.h"
#include "battle/BtlEffectGlobal.h"
#include "battle/BtlEffectLoad.h"
#include "battle/BtlEffectNames.h"
#include "battle/BtlEffectTiming.h"
#include "battle/BtlGlobals.h"
#include "battle/BtlPendingCommandsA.h"
#include "battle/BtlRolls.h"
#include "battle/BtlUnitActions.h"
#include "battle/BattleHelpers_Smt4a.h"
#include "battle/BattleHelpers_VariantB.h"
#include "battle/btlDebug.h"
#include "code/Code003e_Smt4a.h"
#include "code/Code003f_Smt4a.h"
#include "code/Code004c_Smt4a.h"
#include "code/Code004d_Smt4a.h"
#include "gamedata/GameDataAccess_VariantG.h"
#include "gamedata/GameFlags.h"
#include "shard/W6_W6Match3_BattleTiming.h"
#include "shard/W6_W6Match8_BattleRosterRecordA.h"

/* What data table 0x11 adds to a skill: flags bit 1: buffs a guest without counting for it, bit 2: only curing counts
 * as an effect. */
struct SkillEffectRecordA {
    /* 0x0 */ u16 skillId;
    /* 0x2 */ u8 unk02[0xA];
    /* 0xC */ u32 flags;
};

extern "C" {

const SkillEffectRecordA *dataTable11FindById(u16 skillId);

f32 btlGetAffinityRate(u32 attackerId, u32 targetId);
/* The factor of a critical hit (`enabled`) or its inverse: 1.3 for the party, 1.1 for the others. */
f32 mathScaleByCategoryEnabled(s32 listedId, s32 enabled, f32 value);
/* The factor of a weakness: 1.2 for the party, 1.1 for the others. */
f32 mathScaleByCategory(s32 listedId, f32 value);
u32 btlGetCurableAilmentMaskForTarget(u32 skillId, u32 itemId, u32 attackerId, s32 targetId);
u32 btlRollSmirk(s32 listedId, s32 hit, s32 critical);
f32 btlEntryGetHpDrainRate(u32 listedId);
f32 btlEntryGetMpDrainRate(u32 listedId);
/* The element and category of the action the combatant takes. */
void btlCombatantGetSummaryValues(s32 listedId, u32 *element, s32 *category);

/* The skills a target answers an action with, 0 for none. */
u16 btlRollPassiveSkill(u32 listedId);
u16 btlRollFollowUpSkill(u32 listedId);     /* ... those of its allies */
u32 btlGetAttackAnswerSkill(u32 listedId);  /* ... to a normal attack */
u32 btlHasWeaknessAnswer(u32 listedId);     /* ... to a hit on its weakness */

s32 btlAdjustPropertyClamped(u32 listedId, s32 property, s32 delta, s32 preview);
void btlSlotSetStoreValue(u32 listedId, s32 property, u32 value);
/* Whether the entry is weak to the slot's attacks. */
u8 halfTable152TopIs2(BtlUnitDataA *data, s32 slot);
/* Whether the entry is a demon with a bad affinity for the skill. */
int FUN_004c6b8c(BtlCombatantEntryA *entry, u32 skillId);
u32 FUN_003f21ec(BtlMainStateA *battle);

/* The acting unit's notes on its targets. */
void btlUnitAddTargetResult(BtlMainGlobalsA *owner, s32 target, s32 result);
void btlUnitClearMatchingPairs(BtlMainGlobalsA *owner, s32 target, s32 result);

/* Queues one hit of `attacker` on `target` for the action display: the reaction, the number, the panel and the changes
 * themselves. Amounts are -1 for none, frames -1 to leave the part out. `defeatKind` is the effect kind a fallen target
 * uses. */
void btlQueueHit(s32 frame, BtlUnitA *unit, BattleRosterRecordA *attacker, BattleRosterRecordA *target, s32 critical,
                 s32 hp, s32 mp, s32 unused, s32 hpLeft, s32 maxHp, u32 ailments, u32 unk11, s32 defeated,
                 u32 defeatKind, s32 unk14, s32 repelled, s32 deathFrame, s32 hitFrame, s32 panelFrame,
                 s32 numberFrame, s32 panelId, s32 ailmentFrame, s32 countsForRecords, u32 unk23, u32 unk24,
                 s32 showsNumber);
/* The same for a recovery; `cured` are the ailments it takes off. */
void btlQueueHeal(s32 frame, BtlUnitA *unit, BattleRosterRecordA *source, BattleRosterRecordA *target, u32 kind, s32 hp,
                  s32 mp, s32 unused, u32 cured, s32 panelFrame, s32 numberFrame, s32 panelId, u32 commandFlags,
                  u32 clearMask, s32 unk14);
/* The display of a repelled (value 0) or drained (1) attack. */
void btlReflectInitKind10(s32 frame, BtlUnitA *unit, BattleRosterRecordA *target, u32 value, u32 option);
void btlReflectInitKind22(s32 frame, BtlUnitA *unit, u32 value, u32 skillId, BtlCombatantEntryA *entry);
void btlReflectInitKind23(s32 frame, BtlUnitA *unit, u32 value, s32 equipmentId, BtlCombatantEntryA *entry);
ReflectAction *btlReflectCreateKind41(s32 frame, BtlUnitA *unit, u32 value);
ReflectAction *btlReflectQueueTargetEntryAction(s32 frame, s32 secondary, BtlUnitA *unit, BattleRosterRecordA *target,
                                                s32 value, u32 extraId);
u32 btlReflectQueueTargetWithFollowup(s32 frame, BtlUnitA *unit, u32 skillId, BattleRosterRecordA *target,
                                      s32 followUpFrame, s32 followUpValue);
u32 btlReflectQueueParameterTargetWithFollowup(s32 frame, BtlUnitA *unit, BattleRosterRecordA *target, u32 value,
                                               u32 parameter, s32 followUpFrame, s32 followUpValue);
/* btlQueueHelpMessage with a text to fill in. */
ReflectAction *btlQueueNamedHelpMessage(s32 frame, BtlUnitA *unit, u32 messageId, BtlCombatantEntryA *entry,
                                        const char *text, s32 unique);
void btlQueueActionMessage(s32 frame, u32 options, u32 key, s32 mode, s32 checkDuplicates, u32 parameter, u32 first);

s32 btlStateHasSelectionGateFlag(const BtlMainStateA *battle);
/* Another living enemy is the same demon. */
u32 btlHasDuplicateEnemyDemonId(BtlMainStateA *battle, const BattleRosterRecordA *record);
/* ... and none of those can still fight. */
u32 FUN_003f0254(BtlMainStateA *battle, const BattleRosterRecordA *record);
s32 valueRangeSameSide(s32 a, s32 b);

} /* extern "C" */

#endif
