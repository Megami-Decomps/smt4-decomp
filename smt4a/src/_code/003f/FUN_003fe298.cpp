/* NON_MATCHING: 49 lines: armcc recognizes the byte swap as REV where retail expands it (lsl/lsr per byte; extracting
 * the bytes into u8 locals gives retail's expansion but reschedules the switch, 65 lines), and retail stores each colour
 * before reading the flags (str; ldrh; orr; strh) where the build loads the flags first. */
#include "shard/Shard0036.h"

struct ShaderColorState {
    u16 flags;
    u8 unk02[0x22];
    u32 material[6];
    u32 lights[3];
};

/* A packed colour word seen as four 8-bit fields, low byte first. */
union ColorBytes {
    u32 word;
    struct {
        u32 r : 8;
        u32 g : 8;
        u32 b : 8;
        u32 a : 8;
    } c;
};

// Store a byte-reversed color and mark the corresponding material or lighting block dirty.
extern "C" void FUN_003fe298(ShaderColorState *state, u32 index, u32 colorWord)
{
    ColorBytes color;
    color.word = colorWord;
    u32 value = (color.c.r << 24) | (color.c.g << 16) | (color.c.b << 8) | color.c.a;
    switch (index) {
    case 0: state->material[0] = value; state->flags |= 0x400; break;
    case 1: state->material[1] = value; state->flags |= 0x400; break;
    case 2: state->material[2] = value; state->flags |= 0x400; break;
    case 3: state->material[3] = value; state->flags |= 0x400; break;
    case 4: state->material[4] = value; state->flags |= 0x400; break;
    case 5: state->material[5] = value; state->flags |= 0x400; break;
    case 6: state->lights[0] = value; state->flags |= 0x200; break;
    case 7: state->lights[1] = value; state->flags |= 0x200; break;
    case 8: state->lights[2] = value; state->flags |= 0x200; break;
    }
}
