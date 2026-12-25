#include "shard/Shard0034.h"

/* Advances the scalar channel by its step, passing the new position through its interpolation callback. */
extern "C" void scalarAnimationAdvance(ScalarAnimationChannel *channel)
{
    if (channel->step != 0.0f) {
        f32 time = channel->current + channel->step;
        f32 position = scalarAnimationEvaluate(channel, time);
        scalarAnimationSetCurrent(channel, position);
        channel->dirty = 1;
    }
}
