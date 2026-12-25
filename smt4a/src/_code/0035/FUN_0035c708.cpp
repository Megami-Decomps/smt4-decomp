/* NON_MATCHING: registers and store pairing: retail stores red/green, blue/firstAlpha and the other two alphas as
 * three stm pairs, where armcc stores blue and firstAlpha separately and pairs the two packed colors with strd. */
#include "code/Code0024.h"
#include "gfx/FrameTransition.h"

extern "C" {
void frameTexStartTransition(u32 first, u32 second, u32 third);

/* Caches transition colors and channels, then starts the frame-texture transition. */
void FUN_0035c708(FrameTransitionColors *state, u32 first, u32 second, u32 thirdAlpha)
{
    state->red = first >> 24;
    state->green = (first >> 16) & 0xff;
    state->blue = (first >> 8) & 0xff;
    state->firstAlpha = first & 0xff;
    state->secondAlpha = second & 0xff;
    state->thirdAlpha = thirdAlpha & 0xff;
    state->thirdColor = (state->red << 24) | (state->green << 16) | (state->blue << 8) | state->thirdAlpha;
    state->secondColor = (second & 0xffffff00) | state->secondAlpha;
    state->firstColor = (state->red << 24) | (state->green << 16) | (state->blue << 8) | state->firstAlpha;
    frameTexSetHdrEnabled(1);
    frameTexStartTransition(state->firstColor, state->secondColor, state->thirdColor);
}
}
