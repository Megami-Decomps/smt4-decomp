#ifndef SOUND_VOICELOADQUEUE_H
#define SOUND_VOICELOADQUEUE_H
#include "common.h"
#include <stddef.h>

/* VoiceLoadRequest::status bits. */
enum {
    VOICE_PENDING = 0x1,        /* loaded, to be started */
    VOICE_PLAYING = 0x2,
    VOICE_STOP_REQUESTED = 0x4,
    VOICE_STOPPING = 0x8
};

/* One voice request slot: its file is loaded, then played. */
struct VoiceLoadRequest {
    /* 0x00 */ u8 state;        /* 0 free, 1 loading, 2 loaded */
    /* 0x01 */ char path[0x43];
    /* 0x44 */ void *data;      /* the loaded wave file */
    /* 0x48 */ u32 handle;      /* its wave voice */
    /* 0x4C */ u32 size;        /* of data */
    /* 0x50 */ u32 group;       /* 3: half volume, 4: never interrupted */
    /* 0x54 */ u32 id;
    /* 0x58 */ f32 gains[2];    /* left, right */
    /* 0x60 */ u8 unk60[4];
    /* 0x64 */ s32 playFrames;
    /* 0x68 */ u32 status;      /* VOICE_... bits */
    /* 0x6C */ u8 unk6C[4];
    /* 0x70 */ s32 fadeFrames;
    /* 0x74 */ u8 flags;        /* 2: interrupts the others, 4: no completion mark */
    /* 0x75 */ u8 volume;
    /* 0x76 */ s8 completed;    /* set when the voice ended by itself; kept when the slot is cleared */
    /* 0x77 */ u8 priority;
};

/* One snd/voice_pan.tbl entry. */
struct VoicePanEntry {
    /* 0x00 */ char id[8];      /* the voice id in decimal */
    /* 0x08 */ u16 channel;     /* 0 = left, 1 = right, else centred */
    /* 0x0A */ u16 volume;
};

struct VoiceLoadQueue {
    /* The request in slot `index`, NULL past the four slots. */
    VoiceLoadRequest *at(u32 index) { return index >= 4 ? NULL : &entries[index]; }

    VoiceLoadRequest entries[4];
    /* 0x1E0 */ VoicePanEntry *panTable;  /* snd/voice_pan.tbl, loaded once by voiceRequestInitialize */
    /* 0x1E4 */ u8 voiceFlags;   /* messageVoiceFlagsGet */
    /* 0x1E5 */ u8 voiceBank;    /* messageVoiceBankGet */
    /* 0x1E6 */ u8 disabled;     /* no new requests; voices are stopped until the button is released */
};
/* The voice load queue: smt4a 0x61978C, smt4 0x4C5634. */
extern VoiceLoadQueue g_soundObjectTable;
extern VoiceLoadQueue g_soundObjectTable;

/* The voice ducking parameters the voice initialisation passes to asdSoundDuckSetup. The voice file defines them
 * right after its queue (smt4a 0x619974, smt4 0x4C581C), which is why its initialisation (smt4a voiceRequestInitialize,
 * smt4 voiceRequestInitialize) defines both objects. */
struct VoiceDuckSettings {
    /* 0x00 */ f32 level;
    /* 0x04 */ u32 holdFrames;
    /* 0x08 */ u32 mode;
    /* 0x0C */ u32 fadeInFrames;
    /* 0x10 */ u32 fadeOutFrames;
};
extern VoiceDuckSettings g_voiceDuckSettings;

/* The voice file's load callback: keeps the loaded file in its request and marks it to be started. */
extern "C" void workCommandArm(void *data, VoiceLoadRequest *request, u32 size);

typedef char VoiceLoadQueueOffsets[
    sizeof(VoiceLoadRequest) == 0x78 && offsetof(VoiceLoadRequest, path) == 1 &&
    offsetof(VoiceLoadRequest, data) == 0x44 && offsetof(VoiceLoadRequest, handle) == 0x48 &&
    offsetof(VoiceLoadRequest, group) == 0x50 && offsetof(VoiceLoadRequest, id) == 0x54 &&
    offsetof(VoiceLoadRequest, gains) == 0x58 && offsetof(VoiceLoadRequest, status) == 0x68 &&
    offsetof(VoiceLoadRequest, flags) == 0x74 && offsetof(VoiceLoadRequest, volume) == 0x75 &&
    offsetof(VoiceLoadRequest, priority) == 0x77 && sizeof(VoicePanEntry) == 0xC && offsetof(VoiceLoadQueue, panTable) == 0x1E0 &&
    offsetof(VoiceLoadQueue, voiceFlags) == 0x1E4 && offsetof(VoiceLoadQueue, voiceBank) == 0x1E5 &&
    offsetof(VoiceLoadQueue, disabled) == 0x1E6 ? 1 : -1];

/* The first free request slot, -1 when all four are busy. */
static __inline s32 findFreeVoiceLoadRequest(VoiceLoadQueue *queue)
{
    for (s32 index = 0; index < 4; ++index) {
        if (queue->at(index)->state == 0)
            return index;
    }
    return -1;
}

#endif
