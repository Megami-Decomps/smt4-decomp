#include "shard/W6_W6Match2_AnimationVisualState.h"

extern "C" void animationResetTracks(AnimationVisualState*, s32, s32);

// Select the middle visual part and restart its pair of tracks.
extern "C" void animationSelectSecondPart(AnimationVisualState* state)
{
    state->state = 4;
    animationShowSelectedPart(state);
    animationResetTracks(state, 1, 1);
}
