/* A CTR sound voice as nn::snd's queueing and format functions see it. */
#ifndef SOUND_SOUNDCHANNELVOICE_H
#define SOUND_SOUNDCHANNELVOICE_H

#include "shard/W6_W6Match7_WaveBuffer.h"
#include "nn/os/CriticalSection.h"

struct SoundChannelVoice {
    /* 0x00 */ u32 channel;
    /* 0x04 */ u8 unk04[2];
    /* 0x06 */ u16 nextBufferId;
    /* 0x08 */ u8 unk08[0x16];
    /* 0x1E */ u16 status : 2;
    u16 format : 2;
    u16 reserved : 12;
    /* 0x20 */ s32 sampleRate;
    /* 0x24 */ u8 unk24[0x0C];
    /* 0x30 */ WaveBuffer *head;    /* the queued wave buffers */
    /* 0x34 */ u8 unk34[0x38];
    /* 0x6C */ u16 dirtyFlags;
    /* 0x6E */ u8 unk6E[2];
    /* 0x70 */ nn::os::CriticalSection lock;
};
typedef char SoundChannelVoiceLayoutCheck[
    offsetof(SoundChannelVoice, nextBufferId) == 0x06 && offsetof(SoundChannelVoice, sampleRate) == 0x20 &&
    offsetof(SoundChannelVoice, head) == 0x30 && offsetof(SoundChannelVoice, dirtyFlags) == 0x6C &&
    offsetof(SoundChannelVoice, lock) == 0x70 ? 1 : -1];

#endif
