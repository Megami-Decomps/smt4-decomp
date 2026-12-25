#include "gfx/GxRenderArea.h"


extern "C" {

/* Writes the GPU scissor commands (mode, then the clamped first and last corners) to `command` and
 * returns the end of the written words. */
u32 *gxEncodeScissorCommands(const ScissorState *scissor, u32 *command)
{
    s32 right = scissor->x + scissor->width - 1;
    s32 bottom = scissor->y + scissor->height - 1;

    command[0] = scissor->enabled ? 3 : 0;
    command[1] = 0x802F0065; /* scissor registers 0x65-0x67 */
    command += 2;

    /* The first corner, clamped into the render target. */
    s32 x = scissor->x;
    x = x < 0 ? 0 : (x >= scissor->targetWidth ? scissor->targetWidth - 1 : x);
    s32 y = scissor->y;
    *command++ = x | (y < 0 ? 0 : (y >= scissor->targetHeight ? scissor->targetHeight - 1 : y) << 16);

    /* The last corner, clamped at zero. */
    *command++ = right < 0 ? 0 : right | ((bottom < 0 ? 0 : bottom) << 16);
    return command;
}

} /* extern "C" */
