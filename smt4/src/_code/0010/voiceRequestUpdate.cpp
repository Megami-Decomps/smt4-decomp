/* NON_MATCHING: 159 lines; retail walks the voices with an inlined unsigned bounds-checked accessor (movcs) from the table base (add r9, base, #0), and its first busy search is querySlotHasHandle's body (found-pointer test) and its stop loop workCommandRefreshActiveSlots's; written that way the reserved search unrolls and the block layout moves (243 lines), so the plain loops stay. It keeps its own view of the queue: on sound/VoiceLoadQueue.h, whose stop flag is unsigned, it builds 192 lines. */
#include "common.h"
#include "AsdSDK/Source/Gfx/Model/AsdModel.h"

#define VOICE_PENDING 0x1
#define VOICE_PLAYING 0x2
#define VOICE_STOP_REQUESTED 0x4
#define VOICE_STOPPING 0x8

/* One sound voice (0x78 bytes). */
struct SoundVoice {
    /* 0x00 */ u8 state;           /* 0 free, 1 reserved, 2 in use */
    /* 0x01 */ u8 unk01[0x43];
    /* 0x44 */ void *data;
    /* 0x48 */ u32 handle;
    /* 0x4C */ u32 sourceId;
    /* 0x50 */ s32 mode;           /* 3: half volume, 4: never interrupted */
    /* 0x54 */ u8 unk54[4];
    /* 0x58 */ f32 mixB;
    /* 0x5C */ f32 mixA;
    /* 0x60 */ u8 unk60[4];
    /* 0x64 */ s32 waitFrames;
    /* 0x68 */ u32 flags;
    /* 0x6C */ u8 unk6C[4];
    /* 0x70 */ s32 fade;
    /* 0x74 */ u8 options;         /* 2: interrupts the others, 4: drops the repeat */
    /* 0x75 */ u8 volume;
    /* 0x76 */ s8 repeat;
    /* 0x77 */ u8 unk77;
};

/* The voice table and the sound flags after it. */
struct SoundVoiceTable {
    /* 0x000 */ SoundVoice voices[4];
    /* 0x1E0 */ u8 unk1E0[6];
    /* 0x1E6 */ s8 stopAll;  /* 1: voices are stopped until the button is released */
};

extern "C" {
extern SoundVoiceTable g_soundObjectTable; // declcheck: local (needs the stop flag signed: 192 lines on the shared VoiceLoadQueue, 159 here)

s32 jyoucyuGetTableEntry(s32 index);
s32 objectGetFlagBit1(u32 handle);
s32 eventIsSkipping(void);
s32 inputQueryButtonState(s32 a, s32 b);
u32 asdSoundWaveVoiceCreate(void *data, u32 sourceId, s32 flag);
void voiceSetMixParam(f32 a, f32 b);
void FUN_0010b864(u32 handle, s32 volume, s32 flag);
void asdWaveVoiceFadeOut(u32 handle);
void FUN_0010c270(u32 handle);
void asdMemFree(void *block);
void rt_aeabi_memclr(void *block, s32 size);

/* The voice at an index, or null past the last one. */
static SoundVoice *voiceAt(s32 index)
{
    return index >= 4 ? NULL : &g_soundObjectTable.voices[index];
}

/* Frees a voice's data block and clears its slot. */
static void releaseVoice(SoundVoice *voice)
{
    if (voice->data != NULL)
        asdMemFree(voice->data);
    voice->data = NULL;
    rt_aeabi_memclr(voice, 0x78);
    voice->flags = 0;
    voice->state = 0;
}

/* Starts a pending voice: creates its wave voice, applies the mix and volume and frees the data. */
static void startVoice(SoundVoice *voice)
{
    u32 handle = asdSoundWaveVoiceCreate(voice->data, voice->sourceId, 1);
    voice->handle = handle;
    voiceSetMixParam(voice->mixA, voice->mixB);
    s32 volume = voice->volume;
    if (voice->mode == 3)
        FUN_0010b864(voice->handle, volume >> 1, 0);
    else
        FUN_0010b864(voice->handle, volume, 0);
    if (voice->data != NULL)
        asdMemFree(voice->data);
    voice->data = NULL;
    voice->flags = (voice->flags & ~VOICE_PENDING) | VOICE_PLAYING;
}

/* Steps the four sound voices: starts pending ones (stopping the others when it interrupts),
 * stops or ends playing ones and clears finished voices. */
void voiceRequestUpdate(void)
{
    if (jyoucyuGetTableEntry(1) != 0)
        return;
    for (s32 i = 0; i < 4; i++) {
        SoundVoice *voice = voiceAt(i);
        if (voice->state != 2)
            continue;
        if (voice->flags & VOICE_PENDING) {
            if (voice->options & 2) {
                bool busy = false;
                for (s32 j = 0; j < 4; j++) {
                    SoundVoice *other = voiceAt(j);
                    if (objectGetFlagBit1(other->handle) != 0) {
                        busy = true;
                        break;
                    }
                }
                if (busy) {
                    for (s32 k = 0; k < 4; k++) {
                        SoundVoice *other = voiceAt(k);
                        if (objectGetFlagBit1(other->handle) != 0 && other->mode != 4) {
                            other->flags |= VOICE_STOP_REQUESTED;
                            other->fade = 0;
                        }
                    }
                } else {
                    bool reserved = false;
                    for (s32 m = 0; m < 4; m++) {
                        if (voiceAt(m)->state == 1) {
                            reserved = true;
                            break;
                        }
                    }
                    if (reserved) {
                        releaseVoice(voice);
                        continue;
                    }
                }
            }
            startVoice(voice);
        } else if (voice->flags & VOICE_PLAYING) {
            if ((g_soundObjectTable.stopAll != 0 || eventIsSkipping() != 0) && voice->mode != 4) {
                voice->flags |= VOICE_STOP_REQUESTED;
                voice->fade = 0;
            }
            if (voice->flags & VOICE_STOP_REQUESTED) {
                voice->fade = 3;
                asdWaveVoiceFadeOut(voice->handle);
                voice->flags = (voice->flags & ~(VOICE_PLAYING | VOICE_STOP_REQUESTED)) | VOICE_STOPPING;
            } else if (objectGetFlagBit1(voice->handle) == 0 && voice->waitFrames > 0) {
                voice->repeat = 1;
                voice->flags = (voice->flags & ~(VOICE_PLAYING | VOICE_STOP_REQUESTED)) | VOICE_STOPPING;
            } else {
                voice->waitFrames++;
            }
        }
        if ((voice->flags & VOICE_STOPPING) && objectGetFlagBit1(voice->handle) == 0) {
            s8 repeat = voice->repeat;
            if (voice->options & 4)
                repeat = 0;
            FUN_0010c270(voice->handle);
            rt_aeabi_memclr(voice, 0x78);
            if (repeat != 0)
                voice->repeat = 1;
            voice->flags = 0;
            voice->state = 0;
        }
    }
    if (g_soundObjectTable.stopAll == 1 && inputQueryButtonState(9, 2) == 0 && slotIsActive(6) == 0)
        g_soundObjectTable.stopAll = 0;
}

} /* extern "C" */
