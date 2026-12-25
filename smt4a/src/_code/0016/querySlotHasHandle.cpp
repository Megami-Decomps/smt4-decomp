#include "sound/VoiceLoadQueue.h"

extern "C" {
s32 objectGetFlagBit1(u32 handle);

// Report whether any of the four registered slots satisfies its handle query.
u32 querySlotHasHandle()
{
    VoiceLoadRequest *found = NULL;
    for (s32 index = 0; index < 4; ++index) {
        VoiceLoadRequest *slot = g_soundObjectTable.at(index);
        if (objectGetFlagBit1(slot->handle) != 0) {
            found = slot;
            break;
        }
    }
    return found != NULL;
}
}
