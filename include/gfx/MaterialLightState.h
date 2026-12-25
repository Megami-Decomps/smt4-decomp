/* The fragment-lighting state Apocalypse's material pipeline builds per material and turns into
 * PICA lighting commands. */
#ifndef GFX_MATERIALLIGHTSTATE_H
#define GFX_MATERIALLIGHTSTATE_H

#include "common.h"

/* One light's registers (FUN_001b350c emits them). */
struct MaterialLight {
    u8 unk00[0x2C];
};

struct MaterialPipelineState {
    /* 0x000 */ u8 ambient[3];          /* r, g, b */
    /* 0x003 */ u8 unk003;
    /* 0x004 */ MaterialLight lights[8];
    /* 0x164 */ u8 lightEnabled[8];
    /* 0x16C */ u8 lightSpot[8];
    /* 0x174 */ u8 lightDistanceAttenuated[8];
    /* 0x17C */ u8 lightShadowed[8];
    /* 0x184 */ u8 mode;                /* the LUT configuration */
    /* 0x185 */ u8 valueA5;             /* the Fresnel selector */
    /* 0x186 */ u8 unk186;              /* the bump texture */
    /* 0x187 */ u8 valueA6;             /* the bump mode */
    /* 0x188 */ u8 valueA7;             /* the shadow texture */
    /* 0x189 */ s8 shadowPrimary;
    /* 0x18A */ s8 shadowSecondary;
    /* 0x18B */ s8 shadowAlpha;
    /* 0x18C */ u8 shadowInverted;
    /* The material's five flag bits (MaterialPipelineResource::flags). */
    /* 0x18D */ s8 bumpNotRenormalized;
    /* 0x18E */ u8 clampHighlights;
    /* 0x18F */ u8 useDistribution0;
    /* 0x190 */ u8 useDistribution1;
    /* 0x191 */ u8 useReflection;
};
typedef char MaterialPipelineStateSizeCheck[sizeof(MaterialPipelineState) == 0x192 ? 1 : -1];

extern "C" {
/* Appends the lighting setup commands; returns the next free command word. */
u32 *materialLightEmitCommands(MaterialPipelineState *state, u32 *commands, s32 reset);
/* Appends the commands of every enabled light; returns the next free command word. */
u32 *FUN_001a76fc(MaterialPipelineState *state, u32 *commands);
u32 *FUN_001b350c(MaterialLight *light, u32 *commands);
}

#endif
