/* NON_MATCHING: 29 lines: the pad branch is FUN_0027dbc8 inlined (its argument registers and the shared returns now
 * match); retail reads the battle flags there with add/add rather than the pooled 0x44A0 offset and keeps the 0 for
 * the NULL argument in r0. */
#include "battle/BtlEntry.h"
#include "battle/btlMain.h"
#include "battle/btlHelp.h"
#include "battle/BtlMainAccess.h"
#include "code/Code0029_Smt4.h"

extern "C" {
u32 btlSubmitAction(u32 message, BtlEntry *entry, u32 context);

/* FUN_0027dbc8's body: opens help `request` on the battle's message unless a battle guard flag is set. */
static __inline u32 battleHelpRequest(u32 request, u8 value)
{
    BtlMainState *state = btlGetMainState();
    u32 flags = state->battleFlags;

    if ((flags & 0x40) != 0) {
        return 0;
    }
    if ((flags & 0x100) != 0) {
        return 0;
    }
    s32 mode = -1;
    u32 target = state->dialog.messageHandle;
    return (u32)btlHelpEntryCreate(0, 0, request, target, NULL, value, mode);
}

u32 FUN_003c0484(BtlEntry *entry, u32 ignoredConditions, u8 context)
{
    u32 flags = btlGetMainState()->battleFlags;
    if ((flags & 0x40) != 0)
        return 0;
    if ((flags & 0x100) != 0)
        return 0;
    if ((flags & 0x200) != 0)
        return 0;
    u32 result = 0;
    if ((entry->data.statusFlags & 8) != 0 && (ignoredConditions & 8) == 0) {
        return btlSubmitAction(0x24, entry, context);
    }
    if ((entry->data.statusFlags & 0x200) != 0) {
        return btlSubmitAction(0x13, entry, context);
    }
    if ((entry->data.statusFlags & 0x20) != 0) {
        return btlSubmitAction(0x14, entry, context);
    }
    if (battleGetEntryHalfword(entry->ids[0], 13) > 0) {
        return btlSubmitAction(0x1f, entry, context);
    }
    if ((entry->flags & 8) != 0 && playerPadTestBit(1) != 0) {
        return battleHelpRequest(0x15, context);
    }
    return result;
}
}
