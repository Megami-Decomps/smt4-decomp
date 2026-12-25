/* NON_MATCHING: does what retail does (tests/behaviour); the queued changes are read once here, and the masks load in
 * another order. */
#include "battle/BtlTurns.h"

/* The flag masks kept behind g_btlActionReflect, one constant each. */
struct PressTurnMasks {
    /* 0x00 */ ReflectContext *context;
    /* 0x04 */ u8 unk04[0x54];
    /* 0x58 */ u64 entryNotInOrder;
    /* 0x60 */ u64 enemyTurn;
    /* 0x68 */ u8 unk68[0x18];
    /* 0x80 */ u64 guestTurn;
    /* 0x88 */ u8 unk88[0x10];
    /* 0x98 */ u64 cutInDue;      /* bit 41: the guest cuts in next */
    /* 0xA0 */ u64 turnsLost;     /* bit 42: the party lost all its press turns at once */
    /* 0xA8 */ u64 guestCutIn;
    /* 0xB0 */ u8 unkB0[0x10];
    /* 0xC0 */ u64 markerFreeTurns; /* debug editor: actions cost no press turns */
};
typedef char PressTurnMasksCheck[offsetof(PressTurnMasks, markerFreeTurns) == 0xC0 ? 1 : -1];
#define g_pressTurnMasks (*(const PressTurnMasks *)&g_btlActionReflect)

/* The first word of the battle's main process is its state block. */
struct PressTurnContext {
    BtlMainStateExtA *battle;
};

#define GUEST_ENTRY 54

extern "C" {

/* Makes the change btlQueuePressTurnChange queued (reflect action 0x27), and counts the party's press turns down to
 * the guest's cut-in. A cut-in costs no press turns. */
void btlApplyPressTurnChange(PressTurnContext *context, const ReflectAction *action)
{
    if ((g_pressTurnMasks.markerFreeTurns & context->battle->markerMasks.bits) != 0)
        return;
    if ((g_pressTurnMasks.guestCutIn & context->battle->stateFlags64.bits) != 0 || action->kind != 0x27)
        return;

    const s32 solidChange = (s16)action->first;
    const s32 totalChange = (s16)action->second;
    s32 solid = solidChange + context->battle->pressTurns.solid;
    context->battle->pressTurns.solid = solid < 0 ? 0 : solid;
    s32 total = totalChange + context->battle->pressTurns.total;
    context->battle->pressTurns.total = total < 0 ? 0 : total;
    if (action->value != 0)
        btlShowPressTurns(context->battle, 0);

    if (context->battle->guestCutInTurns <= 0)
        return;
    if ((context->battle->stateFlags64.bits & g_pressTurnMasks.enemyTurn) != 0 ||
        (context->battle->stateFlags64.bits & g_pressTurnMasks.guestTurn) != 0)
        return;
    if ((context->battle->stateFlags64.bits & g_pressTurnMasks.turnsLost) == 0) {
        s32 lost = solidChange < totalChange ? solidChange : totalChange;
        if (context->battle->pressTurns.solid != 0 || context->battle->pressTurns.total != 0) {
            context->battle->guestCutInTurns += lost;
            if (context->battle->guestCutInTurns > 0)
                return;
            context->battle->stateFlags64.bits |= g_pressTurnMasks.cutInDue;
        } else if (lost > -4) {
            context->battle->stateFlags64.bits |= g_pressTurnMasks.cutInDue;
        } else {
            context->battle->stateFlags64.bits |= g_pressTurnMasks.turnsLost;
        }
    }
    context->battle->guestCutInTurns = 0;
    context->battle->entries[GUEST_ENTRY].flags |= g_pressTurnMasks.entryNotInOrder;
    btlPruneTurnOrderEntries(context->battle);
}

} /* extern "C" */
