#include "sound/VoiceLoadQueue.h"

extern "C" {
u32 objectGetFlagBit1(u32 handle); // declcheck: local (the shared header's Obj is not a wave-voice handle)

// Request refresh for active playback slots that are not in phase four.
void workCommandRefreshActiveSlots(void)
{
    for (s32 index = 0; index < 4; ++index) {
        VoiceLoadRequest *slot = g_soundObjectTable.at(index);
        if (objectGetFlagBit1(slot->handle) != 0 && slot->group != 4) {
            slot->status |= VOICE_STOP_REQUESTED;
            slot->fadeFrames = 0;
        }
    }
}
}
