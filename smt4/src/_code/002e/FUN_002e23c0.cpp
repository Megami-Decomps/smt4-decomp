/* NON_MATCHING: registers and store pairing (as smt4a FUN_0035c708): retail stores the channel words as three stm
 * pairs, where armcc stores two of them singly and pairs two packed colors with strd. */
#include "code/Code0024.h"
#include "shard/FrameColorState.h"

extern "C" {
void frameTexStartTransition(u32 first, u32 second, u32 third);

// Retain the color components and initialize the frame's three packed colors.
void FUN_002e23c0(FrameColorState *state, u32 first, u32 second, u32 third)
{
    state->highByte = first >> 24;
    state->upperMiddleByte = (first >> 16) & 0xff;
    state->lowerMiddleByte = (first >> 8) & 0xff;
    state->lowByte = first & 0xff;
    state->secondLowByte = second & 0xff;
    state->thirdLowByte = third & 0xff;
    state->thirdColor = (state->highByte << 24) | (state->upperMiddleByte << 16) |
                        (state->lowerMiddleByte << 8) | state->thirdLowByte;
    state->secondColor = (second & 0xffffff00) | state->secondLowByte;
    state->firstColor = (state->highByte << 24) | (state->upperMiddleByte << 16) |
                        (state->lowerMiddleByte << 8) | state->lowByte;
    frameTexSetHdrEnabled(1);
    frameTexStartTransition(state->firstColor, state->secondColor, state->thirdColor);
}
}
