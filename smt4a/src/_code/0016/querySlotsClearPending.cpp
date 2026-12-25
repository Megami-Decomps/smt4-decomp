/* NON_MATCHING: only the base-pointer and zero registers are swapped (retail base in ip, zero in r3). */
#include "sound/VoiceLoadQueue.h"

extern "C" {
/* Clears the completion mark of a slot that may lose it (flag 4 clear); returns whether it did. */
static __inline u32 querySlotClearPending(VoiceLoadRequest *slot)
{
    if (slot->completed != 0 && !(slot->flags & 4)) {
        slot->completed = 0;
        return 1;
    }
    return 0;
}

// Clears unprotected pending flags and reports whether any slot was changed.
u32 querySlotsClearPending()
{
    u32 changed = 0;
    for (s32 index = 0; index < 4; ++index) {
        if (querySlotClearPending(g_soundObjectTable.at(index))) {
            changed = 1;
        }
    }
    return changed;
}
}
