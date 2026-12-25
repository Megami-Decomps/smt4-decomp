/* NON_MATCHING: actor, target and skill values occupy different saved registers; instruction shapes match. */
#include "battle/BtlMainAccess.h"
#include "battle/ActionEvaluation.h"
#include "battle/btlMain.h"
#include "shard/W6_W6Match3_BtlCombatantEntryA.h"
#include "battle/BtlGlobals.h"
extern "C" {
void btlEntryBuildSummary(BattleActionEvaluation *result, BtlMainStateA *state, BtlCombatantEntryA *actor);
u32 btlGetAffinity(u32 actor, u32 target, u32 skill, s32 kind, s32 flags); // declcheck: local (the shared declaration does not compile here or changes this unit)
void kindIdStore(u32 skill, u32 *kind); // declcheck: local (the shared declaration does not compile here or changes this unit)
s32 btlEntryPiercesElement(BtlCombatantEntryA *actor, u32 kind); // declcheck: local (the shared declaration does not compile here or changes this unit)
f32 battleGetPassiveAffinityMultiplier(u32 actor, u32 skill);

// Combine the action's percentage and skill multiplier, flooring protected attacks at 100%.
f32 btlGetAffinityRate(u32 actorId, u32 targetId)
{
    f32 multiplier = 1.0f;
    BtlMainStateA *state = btlGetMainState();
    BtlCombatantEntryA *actor = btlMainFindEntryByListedId(btlGetMainState(), actorId);
    BattleActionEvaluation evaluation;
    btlEntryBuildSummary(&evaluation, btlGetMainState(), actor);
    u16 skill = evaluation.skill;
    if ((u32)(evaluation.kind - 3) <= 7)
        return multiplier;
    u32 result = btlGetAffinity(actorId, targetId, skill, evaluation.kind, -1);
    s32 percentage = (u16)result;
    if ((result & 0x60000) && percentage == 0)
        percentage = 100;
    actor = btlMainFindEntryByListedId(state, actorId);
    u32 kind;
    kindIdStore(skill, &kind);
    if (btlEntryPiercesElement(actor, kind & 0xFF)) {
        if (percentage < 100) {
            // This state flag is past the described battle-state fields used here.
            struct MinimumDamageView { u8 prefix[0x4BC0]; u32 applied; };
            typedef char MinimumDamageOffset[offsetof(MinimumDamageView, applied) == 0x4BC0 ? 1 : -1];
            ((MinimumDamageView *)state)->applied = 1;
            percentage = 100;
        }
    } else {
        // The per-kind byte table lies inside the combatant's opaque stats area.
        struct KindFloorView { u8 prefix[0x2F5]; u8 enabled[1]; };
        if (((KindFloorView *)actor)->enabled[kind] && percentage < 100)
            percentage = 100;
    }
    multiplier = (f32)percentage * 0.01f;
    return battleGetPassiveAffinityMultiplier(actorId, skill) * multiplier;
}
}
