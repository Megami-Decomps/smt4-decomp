/* NON_MATCHING: 156 lines (205 rows, as retail): retail loads the voice table's address into r4 before the first call
 * and derives the slot array (add r9, r4, #0) and the stop-flag anchor (add sl, r4, #256) from it; the build loads it
 * after the call, addresses the flag as [sl, #486] and places the stop loop and the start tail elsewhere. */
#include "code/Code0014.h"
#include "sound/VoiceLoadQueue.h"
#include "util/MemoryHelpers_VariantA.h"

extern "C" {

s32 jyoucyuGetTableEntry(u32 index);
s32 objectGetFlagBit1(u32 handle);
u32 asdSoundObjectCreate(void *data, u32 option, u32 kind, f32 gain0, f32 gain1);
s32 asdSoundObjectRegister(u32 handle, s32 id, s32 flag);
s32 asdSoundObjectFadeOut(u32 handle);
s32 FUN_00152bf8(u32 handle);
void rt_aeabi_memclr(void *memory, s32 size);
s32 eventIsSkipping(void);
s32 padQueryLogicalKey(s32 a, s32 b);
s32 slotIsActive(s32 a);

/* Releases a finished sound object (data, handle) and clears its slot. */
static void soundObjectRelease(VoiceLoadRequest *object, s32 completed)
{
    if (object->data != 0) {
        asdMemFree(object->data);
    }
    object->data = 0;
    FUN_00152bf8(object->handle);
    rt_aeabi_memclr(object, sizeof(VoiceLoadRequest));
    if (completed != 0) {
        object->completed = 1;
    }
    object->status = 0;
    object->state = 0;
}

/* Per-frame update of the four sound objects: starts pending ones (fading out the others when a
 * replacement is requested), steps fade-out/loop state and releases finished objects. */
void voiceRequestUpdate(void)
{
    if (jyoucyuGetTableEntry(1) != 0) {
        return;
    }
    for (s32 i = 0; i < 4; i++) {
        VoiceLoadRequest *object = g_soundObjectTable.at(i);

        if (object->state != 2) {
            continue;
        }
        if ((object->status & VOICE_PENDING) != 0) {
            s32 start = 1;
            if ((object->flags & 2) != 0) {
                s32 anyPlaying = 0;
                for (s32 j = 0; j < 4; j++) {
                    VoiceLoadRequest *other = g_soundObjectTable.at(j);
                    if (objectGetFlagBit1(other->handle) != 0) {
                        anyPlaying = other != 0;
                        break;
                    }
                }
                if (anyPlaying) {
                    for (s32 k = 0; k < 4; k++) {
                        VoiceLoadRequest *other = g_soundObjectTable.at(k);
                        if (objectGetFlagBit1(other->handle) != 0 && other->group != 4) {
                            other->status = other->status | VOICE_STOP_REQUESTED;
                            other->fadeFrames = 0;
                        }
                    }
                } else {
                    for (s32 j = 0; j < 4; j++) {
                        if (g_soundObjectTable.at(j)->state == 1) {
                            if (object->data != 0) {
                                asdMemFree(object->data);
                            }
                            object->data = 0;
                            rt_aeabi_memclr(object, sizeof(VoiceLoadRequest));
                            object->status = 0;
                            object->state = 0;
                            start = 0;
                            break;
                        }
                    }
                }
            }
            if (start == 0) {
                continue;
            }
            object->handle = asdSoundObjectCreate(object->data, object->size, object->priority == 1 ? 3 : 1, 0.0f, 0.0f);
            FUN_0014375c((void *)object->handle, object->gains[1], object->gains[0]);
            if (object->group == 3) {
                asdSoundObjectRegister(object->handle, object->volume >> 1, 0);
            } else {
                asdSoundObjectRegister(object->handle, object->volume, 0);
            }
            object->status = (object->status & ~VOICE_PENDING) | VOICE_PLAYING;
        } else if ((object->status & VOICE_PLAYING) != 0) {
            if ((g_soundObjectTable.disabled != 0 || eventIsSkipping() != 0) && object->group != 4) {
                object->status = object->status | VOICE_STOP_REQUESTED;
                object->fadeFrames = 0;
            }
            if ((object->status & VOICE_STOP_REQUESTED) != 0) {
                object->fadeFrames = 3;
                asdSoundObjectFadeOut(object->handle);
                object->status = (object->status & ~(VOICE_PLAYING | VOICE_STOP_REQUESTED)) | VOICE_STOPPING;
            } else if (objectGetFlagBit1(object->handle) == 0 && object->playFrames > 0) {
                object->completed = 1;
                object->status = (object->status & ~(VOICE_PLAYING | VOICE_STOP_REQUESTED)) | VOICE_STOPPING;
            } else {
                object->playFrames = object->playFrames + 1;
            }
        }
        if ((object->status & VOICE_STOPPING) != 0 && objectGetFlagBit1(object->handle) == 0) {
            s32 completed = object->completed;
            if ((object->flags & 4) != 0) {
                completed = 0;
            }
            soundObjectRelease(object, completed);
        }
    }
    if (g_soundObjectTable.disabled == 1 && padQueryLogicalKey(9, 2) == 0 && slotIsActive(6) == 0) {
        g_soundObjectTable.disabled = 0;
    }
}

} /* extern "C" */
