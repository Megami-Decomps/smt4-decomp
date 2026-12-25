/* NON_MATCHING: only the out-of-range slot: retail selects NULL with a predicated movcs after the index scaling, the build clears the result first. */
#include "common.h"
#include "sound/VoiceLoadQueue.h"

extern "C" {
extern u32 g_scriptVoiceSlot;
u32 scrGetCommandFrame(void);
u32 voiceRequestPlayFileByName(u32 slot, u32 mode, u32 flags, s32 enabled, f32 first, f32 second);

/* The request in slot `index`, NULL past the four slots. Cleared first here: VoiceLoadQueue::at gives a worse
 * diff in this script command. */
static __inline VoiceLoadRequest *requestAt(u32 index)
{
    VoiceLoadRequest *request = NULL;
    if (index < 4) {
        request = &g_soundObjectTable.entries[index];
    }
    return request;
}

/* Starts the selected asynchronous slot on the first script frame, then waits for completion. */
u32 FUN_002a1738(s32 mode, u32 slot)
{
    if (scrGetCommandFrame() != 0) {
        VoiceLoadRequest *request = requestAt(g_scriptVoiceSlot);
        if (request->state == 2) {
            return 1;
        }
    } else {
        u8 flags = g_soundObjectTable.voiceFlags;
        if (mode == 1) {
            flags |= 4;
        } else if (mode == 2) {
            flags = 5;
        }
        u32 index = voiceRequestPlayFileByName(slot, g_soundObjectTable.voiceBank, flags, 1, 0.707f, 0.707f);
        g_scriptVoiceSlot = index;
        if (index == 0xFFFFFFFF) {
            return 1;
        }
    }
    return 0;
}
}
