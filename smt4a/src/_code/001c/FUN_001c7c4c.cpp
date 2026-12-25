/* NON_MATCHING: 14 lines: armcc shares one constant 1 (r7) between the status and the first buffer id, saving two more
 * registers; retail loads it twice. */
#include "sound/SoundChannelVoice.h"
#include "shard/W6_W6Match1_CriticalSection.h"

enum { WAVE_BUFFER_QUEUED = 1, WAVE_BUFFER_REJECTED = 3 };

/* Appends `buffer` to the voice's queue under its lock and gives it the next id; a buffer without samples is
 * rejected. */
extern "C" void FUN_001c7c4c(SoundChannelVoice *voice, WaveBuffer *buffer)
{
    if (buffer->sampleCount == 0) {
        buffer->playback.status = WAVE_BUFFER_REJECTED;
        return;
    }
    buffer->next = NULL;
    buffer->playback.status = WAVE_BUFFER_QUEUED;
    ScopedCriticalLock lock(&voice->lock);
    WaveBuffer *tail = voice->head;
    if (tail == NULL) {
        voice->head = buffer;
    } else {
        WaveBuffer *next;
        while ((next = tail->next) != NULL) {
            tail = next;
        }
        tail->next = buffer;
    }
    u16 id = voice->nextBufferId;
    if (id == 0) {
        id = 1;
        voice->nextBufferId = 1;
    }
    buffer->bufferId = id;
    ++voice->nextBufferId;
}
