#include "shard/W6_W6Match2_AnimationVisualState.h"

extern "C" void animationResetTracks(AnimationVisualState* state, s32 track, s32 mode);

// Enter visual state three, select the first model part and reset its animation tracks.
extern "C" void animationSelectFirstPart(AnimationVisualState* state)
{
    state->state = 3;
    animationShowSelectedPart(state);
    animationResetTracks(state, 0, 0);
}
