/* NON_MATCHING: 10 lines: retail loads the queue's address after the frame-counter call; the build loads it before
 * the call, into a saved register. */
#include "common.h"
#include "script/ScriptArgs.h"
#include "sound/VoiceLoadQueue.h"

extern "C" {

s32 voiceRequestPlayFile(s32 mode, u32 sound, u8 volume, u8 flags, f32 left, f32 right);
u32 scriptParseIntArgumentPreservingErrno(const char *text);

extern u32 g_scriptVoiceSlot; /* request slot of the voice started last */

/* Script command: on its first frame requests the voice of pan-table entry `index`, panned as the entry says
 * (returns 1 for a bad entry or when no request can be made); on later frames returns 1 once that request's
 * voice is loaded. */
s32 scrCommVoicePlayPanEntry(u32 index)
{
    VoiceLoadQueue *queue = &g_soundObjectTable;
    if (scrGetCommandFrame() == 0) {
        VoicePanEntry *entry = NULL;
        if (index < 16 && g_soundObjectTable.panTable != NULL) {
            entry = &g_soundObjectTable.panTable[index];
        }
        if (entry != NULL) {
            u8 flags = queue->voiceFlags | 4;
            u32 id = scriptParseIntArgumentPreservingErrno(entry->id);
            u8 volume = entry->volume;
            f32 left;
            f32 right;
            if (entry->channel == 0) {
                left = 0.707f;
                right = 0.1f;
            } else if (entry->channel == 1) {
                left = 0.1f;
                right = 0.707f;
            } else {
                left = 0.707f;
                right = 0.707f;
            }
            g_scriptVoiceSlot = voiceRequestPlayFile(1, id, volume, flags, left, right);
            if (g_scriptVoiceSlot != (u32)-1) {
                return 0;
            }
        }
    } else {
        if (queue->at(g_scriptVoiceSlot)->state == 2) {
            return 1;
        }
        return 0;
    }
    return 1;
}

} /* extern "C" */
