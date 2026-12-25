/* NON_MATCHING: only the operand order of the 64-bit excluded-mask test and the final reach-mask load pairing (retail ldm/ldm after add #56) differ; global-address registers now match. */
#include "battle/btlEvent.h"
#include "battle/btlAction.h"
#include "shard/W6_W6Match3_BtlCombatantEntryA.h"
#include "battle/BtlGlobals.h"

struct BattleEventCandidate {
    u32 flags;
    u8 unk04[0x1c];
    BtlCombatantEntryA *entry;
};
struct BattleEventOwnerView {
    u8 unk0000[0x2000];
    s16 available;
    u8 unk2002[0x2d6a];
    s32 pending; // 0x4d6c, beyond BtlMainStateA's shared end
};
struct BattleEventOwnerRef { BattleEventOwnerView *state; };
typedef char BattleEventCandidateOffsets[
    offsetof(BattleEventCandidate, entry) == 0x20 &&
    offsetof(BattleEventOwnerView, pending) == 0x4d6c ? 1 : -1];

extern "C" {
s32 FUN_004d7a70(BtlEvent *, s32, s32, s32);
s32 btlStateHasSelectionGateFlag(BattleEventOwnerView *); // declcheck: local (kept as drafted until this unit is rewritten)
s32 isEntryUsable(BtlEvent *);
extern BtlEvent *g_btlEvent;

// Match an eligible candidate against event types four and ten.
u32 FUN_004ea0c0(BattleEventOwnerRef *owner, const BattleEventCandidate *candidate)
{
    if (!(candidate->flags & 0x10000)) {
        BtlCombatantEntryA *entry = candidate->entry;
        if (!(entry->flags & g_btlAction.entryActive) ||
            (g_btlAction.entryBlocked & entry->flags))
            return 0;
    } else {
        if (owner->state->available <= 0)
            return 0;
    }
    if (isEntryUsable(g_btlEvent) || btlStateHasSelectionGateFlag(owner->state))
        return 0;
    if (FUN_004d7a70(g_btlEvent, 4, candidate->entry->selectionIndex, 0))
        return 1;
    if (!btlStateHasSelectionGateFlag(owner->state) && owner->state->pending <= 0 &&
        (candidate->entry->flags & g_btlAction.entryGuest) &&
        FUN_004d7a70(g_btlEvent, 10, candidate->entry->selectionIndex, 0))
        return 1;
    return 0;
}
}
