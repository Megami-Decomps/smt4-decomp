/* NON_MATCHING: 28 lines: retail loads the queue's address after the frame-counter call (the build loads it before,
 * into a saved register), holds the priority 1 in r7 from the entry and reads the entry's volume before the second
 * channel test. */
#include "sound/VoiceLoadQueue.h"
#include "script/ScriptArgs.h"

extern "C" {
extern u32 g_scriptVoiceSlot;
u32 scriptParseIntArgumentPreservingErrno(const char *text);
u32 voiceRequestPlayFile(u32 group, u32 id, s32 volume, u8 flags, u8 priority, f32 leftGain, f32 rightGain);

/* Script command, the twin of IV's FUN_002f4f24: requests the voice of pan-table entry `selector` on its first
 * frame, then waits until it is loaded. */
u32 scrCommVoicePlayPanEntry(u32 selector)
{
    VoiceLoadQueue *queue = &g_soundObjectTable;
    if (scrGetCommandFrame() != 0) {
        if (queue->at(g_scriptVoiceSlot)->state == 2) {
            return 1;
        }
        return 0;
    } else {
        VoicePanEntry *entry = NULL;
        if (selector < 16 && g_soundObjectTable.panTable != NULL) {
            entry = &g_soundObjectTable.panTable[selector];
        }
        if (entry != NULL) {
            u8 flags = queue->voiceFlags | 4;
            u32 id = scriptParseIntArgumentPreservingErrno(entry->id);
            f32 leftGain;
            f32 rightGain;
            if (entry->channel == 0) {
                leftGain = 0.707f;
                rightGain = 0.1f;
            } else if (entry->channel == 1) {
                leftGain = 0.1f;
                rightGain = 0.707f;
            } else {
                leftGain = 0.707f;
                rightGain = 0.707f;
            }
            u32 request = voiceRequestPlayFile(1, id, (u8)entry->volume, flags, 1, leftGain, rightGain);
            g_scriptVoiceSlot = request;
            if (request != 0xffffffff) {
                return 0;
            }
        }
    }
    return 1;
}
}
