/* NON_MATCHING: 2 lines. A second copy of the helper for the current channel matches, but only with `clip` declared
 * first in both copies, so it is not kept. */
#include "gfx/AnimationCompletion.h"

/* The test of animationIsClipComplete, for the given channel: a disabled, absent, stopped or looping clip is
 * finished; otherwise its playback time decides. */
static bool animationChannelFinished(const AnimationCompletionWork *work, s32 index)
{
    AnimationClip *clip;

    if (work->flags & 2)
        return true;
    const AnimationSelection *selection = &work->channels[index].selection;
    clip = selection->clip;
    if (clip == NULL)
        return true;
    if (selection->flags != 2) {
        if (selection->flags == 1)
            return true;
    } else if (clip->flags & 1) {
        return true;
    }
    return selection->time >= clip->duration;
}

/* All three animation channels must finish; looping or disabled tracks are already complete. */
extern "C" u32 animationChannelsAllFinished(const AnimationCompletionWork *work)
{
    if (!animationChannelFinished(work, work->current))
        return 0;
    if (!animationChannelFinished(work, 2))
        return 0;
    if (!animationChannelFinished(work, 3))
        return 0;
    return 1;
}
