#ifndef SHARD_W6_W6MATCH7_WAVEBUFFER_H
#define SHARD_W6_W6MATCH7_WAVEBUFFER_H
#include "common.h"

struct WaveArchiveEntry {
    /* 0x00 */ u8 format;
    /* 0x01 */ u8 looping;
    /* 0x02 */ u8 unk02[2];
    /* 0x04 */ s32 sampleRate;
    /* 0x08 */ u32 loopStart;
    /* 0x0c */ u32 sampleCount;
};

struct WaveBuffer {
    /* 0x00 */ u8 *data;
    /* 0x04 */ u32 sampleCount;
    /* 0x08 */ void *adpcmContext;
    /* 0x0c */ u32 unk0c;
    /* 0x10 */ u8 looping;
    struct {
        /* 0x11 */ u8 status;
    } playback;
    /* 0x12 */ u16 bufferId;    /* given by the voice that queues the buffer; never 0 */
    /* 0x14 */ WaveBuffer *next;
};

struct WavePlayer {
    /* 0x00 */ u8 unk00[0x68];
    /* 0x68 */ void *voice;
};

extern "C" u32 soundQueueArchiveWaveBuffers(WavePlayer *player, u32 archive, WaveBuffer *initial,
    WaveBuffer *loop, s32 index);
#endif
