/* NON_MATCHING: retail pushes three registers only ({r4, r5, lr}) around the call, so FUN_001b350c was
 * compiled in the same translation unit; on its own this unit keeps the stack 8-byte aligned. */
#include "gfx/MaterialLightState.h"

extern "C" {

u32 *FUN_001a76fc(MaterialPipelineState *state, u32 *commands)
{
    for (u32 i = 0; i < 8; i++) {
        if (state->lightEnabled[i]) {
            commands = FUN_001b350c(&state->lights[i], commands);
        }
    }
    return commands;
}

} /* extern "C" */
