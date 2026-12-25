#include "sound/VoiceLoadQueue.h"

extern "C" {

/* The voice file's load callback: keeps the file in its request and marks it to be started. */
void workCommandArm(void *data, VoiceLoadRequest *request, u32 size)
{
    request->status |= VOICE_PENDING;
    request->data = data;
    request->state = 2;
    request->completed = 0;
    request->size = size;
}

} /* extern "C" */
