/* NON_MATCHING: 34 lines: the entry schedule (owner->current loaded after the channel pointer, the jobs offset 12
 * materialised early) and the flags word living in r1 rather than r0 differ. */
#include "battle/btlAction.h"
#include "battle/ActionStateChannels.h"
#include "shard/JobWork.h"
#include "battle/BtlGlobals.h"
#include "battle/BattleCommandController.h"
extern "C" {
s32 jobIsValid(u32 job);
s32 FUN_003d28d0(ActionStateChannels *channels, s32 state);

/* Commit a pending action state or start its transition, respecting the previous channel. */
u32 FUN_001e48d0(u32 job)
{
    s32 index;
    ActionStateChannels *channels;
    ActionStateTransition *channel;
    s32 previous;
    s32 otherState;
    u32 flags;
    s32 state;
    bool ready = true;

    index = ((ActionStateChannelOwner *)jobGetWork(job))->current;
    channels = reinterpret_cast<ActionStateChannels *>(g_btlAction.slots);
    channel = reinterpret_cast<ActionStateTransition *>(&channels->entries[index].flags);
    previous = channels->entries[0].owner->current - 1;
    if (previous < 0)
        previous = 3;
    if (!jobIsValid(channels->entries[0].owner->jobs[previous]))
        otherState = -1;
    else
        otherState = channels->entries[channels->entries[0].owner->current].state;
    flags = channel->flags;
    state = (flags & 2) ? channel->pending : channel->state;
    if (state == 11 && static_cast<u32>(otherState) <= 27)
        ready = false;
    if (!(flags & 0x40) && ready) {
        if (flags & 2) {
            if (channel->state == 35)
                return ~0u;
            ActionStateChannels *current = reinterpret_cast<ActionStateChannels *>(g_btlAction.slots);
            ActionStateChannel *active = &current->entries[current->entries[0].owner->current];
            s32 nextPhase = channel->pending;
            active->state = nextPhase;
            active->frames = 0;
            active->pending = 0;
            active->timer = 0;
            btlCommandEnterPhase(&current->entries[0].battle, nextPhase);
            channel->flags &= ~2u;
            return 0;
        }
        if (FUN_003d28d0(reinterpret_cast<ActionStateChannels *>(g_btlAction.slots), channel->state))
            channel->flags |= 2;
        if (channel->frames < 0xFFFF)
            ++channel->frames;
    }
    return 0;
}
}
