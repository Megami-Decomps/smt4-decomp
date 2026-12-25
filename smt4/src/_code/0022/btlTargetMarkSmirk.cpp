#include "common.h"
#include "battle/BtlEntryLookup.h"

/* Marks the smirk among the statuses the target gains or else loses, unless either owner disables it. */
extern "C" void btlTargetMarkSmirk(BtlMainState* owner, s32 targetId, s32 primary)
{
    if ((owner->battleFlags & 0x40000) == 0) {
        BtlUnitData* target = btlFindEntryBlockByMemberId(owner, targetId);
        if ((target->flags & 8) == 0 && target != NULL) {
            u16 flags = primary ? target->statusGained : target->statusLost;
            flags |= 0x10;
            if (primary) {
                target->statusGained = flags;
            } else {
                target->statusLost = flags;
            }
        }
    }
}
