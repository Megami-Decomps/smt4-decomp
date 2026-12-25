/* NON_MATCHING: only the out-of-range entry: retail selects NULL with a predicated movcs after the index scaling, the build clears the result first (same as the smt4a twin FUN_002a1738). */
#include "common.h"
#include "script/ScriptArgs.h"
#include "sound/VoiceLoadQueue.h"

extern "C" {
extern u32 g_scriptVoiceSlot;

s32 voiceRequestPlayFile(u32 selection, u32 value, u32 option, u32 flags,
                 f32 scaleX, f32 scaleY);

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

// Starts a command on its first frame and subsequently tests its completion state.
u32 scriptApplyParsedArgumentImpl(u32 selection, u32 value)
{
    if (scrGetCommandFrame() != 0) {
        VoiceLoadRequest *request = requestAt(g_scriptVoiceSlot);
        if (request->state == 2) {
            return 1;
        }
    } else {
        u8 flags = g_soundObjectTable.voiceFlags;
        if (selection == 1) {
            flags |= 4;
        } else if (selection == 2) {
            flags = 5;
        }
        s32 result = voiceRequestPlayFile(selection, value, g_soundObjectTable.voiceBank,
                                 flags, 0.707f, 0.707f);
        g_scriptVoiceSlot = result;
        if (result == -1) {
            return 1;
        }
    }
    return 0;
}
}
