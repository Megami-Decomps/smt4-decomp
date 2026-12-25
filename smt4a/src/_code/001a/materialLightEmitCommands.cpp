/* NON_MATCHING: retail spills its three arguments and keeps state + 0x100 in r2 throughout; here the
 * arguments stay in registers, the light count and permutation swap registers and the last command
 * words are scheduled differently. */
#include "gfx/MaterialLightState.h"

extern "C" {

/* Writes the lighting registers for the enabled lights: the enable flag, the global ambient, the light
 * count, CONFIG0, CONFIG1 and the light permutation. */
u32 *materialLightEmitCommands(MaterialPipelineState *state, u32 *commands, s32 reset)
{
    u32 lightCount = 0;
    u32 permutation = 0;
    u32 config1 = 0xff04ffff | (!state->useDistribution0 << 16) | (!state->useDistribution1 << 17) |
                  (!state->valueA5 << 19) | ((state->useReflection ? 0 : 7) << 20);

    for (u32 i = 0; i < 8; i++) {
        if (state->lightEnabled[i]) {
            if (state->lightShadowed[i]) {
                config1 &= ~(1 << i);
            }
            if (state->lightSpot[i]) {
                config1 &= ~(1 << (i + 8));
            }
            if (state->lightDistanceAttenuated[i]) {
                config1 &= ~(1 << (i + 24));
            }
            permutation |= i << (lightCount++ * 4);
        }
    }

    if (reset) {
        *commands++ = 0;
        *commands++ = 0x00200080;
        *commands++ = 0;
        *commands++ = 0;
    }
    *commands++ = lightCount != 0;
    *commands++ = 0x000f008f;
    *commands++ = (state->ambient[1] << 10) | (state->ambient[0] << 20) | state->ambient[2];
    *commands++ = 0x000f01c0;
    *commands++ = lightCount > 0 ? lightCount - 1 : 0;
    *commands++ = 0x000f01c2;
    *commands++ = 0x80000400 | ((state->shadowPrimary | state->shadowSecondary | state->shadowAlpha) != 0) |
                  (state->valueA5 << 2) | (state->mode << 4) | ((state->shadowPrimary != 0) << 16) |
                  ((state->shadowSecondary != 0) << 17) | ((state->shadowInverted != 0) << 18) |
                  ((state->shadowAlpha != 0) << 19) | (state->valueA7 << 22) | (state->unk186 << 24) |
                  ((state->clampHighlights != 0) << 27) | (state->valueA6 << 28) |
                  (!(!state->valueA6 | state->bumpNotRenormalized) << 30);
    *commands++ = 0x000f01c3;
    *commands++ = config1;
    *commands++ = 0x000f01c4;
    *commands++ = lightCount == 0;
    *commands++ = 0x000f01c6;
    *commands++ = permutation;
    *commands++ = 0x000f01d9;
    return commands;
}

} /* extern "C" */
