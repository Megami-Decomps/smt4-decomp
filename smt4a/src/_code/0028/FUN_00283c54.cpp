/* NON_MATCHING: the byte flag parameter is now an s32 (callers declare FUN_00283c54(f32, f32, u32, u32, s32, s32)); the work pointer is read first (retail pools g_frameTex ahead of the float
 * constants); remaining: retail pools 400.0 and 240.0 ahead of the clamp's 1.0, so the clamps and sums take other VFP registers. */
#include "frame_tex/FrameTexA.h"

/* Padding below one pixel becomes one, compared as the engine does, on the float's signed bit pattern. */
static __inline f32 frameQuadClampPadding(f32 padding)
{
    union FloatRepresentation { f32 value; s32 bits; } representation;
    representation.value = padding;
    return representation.bits < 0x3F800000 ? 1.0f : padding;
}

extern "C" {

/* Starts the HDR layer as a quad padded around the 400x240 screen, with its colour, blending, filtering and downsample levels. */
void FUN_00283c54(u32 blendMode, u32 color, s32 filtered, u32 levels, f32 horizontal, f32 vertical)
{
    FrameTexWorkA *work = g_frameTex;
    horizontal = frameQuadClampPadding(horizontal);
    vertical = frameQuadClampPadding(vertical);
    work->hdr.x[0] = -horizontal;
    work->hdr.x[1] = horizontal + 400.0f;
    work->hdr.x[2] = -horizontal;
    work->hdr.x[3] = horizontal + 400.0f;
    work->hdr.y[0] = -vertical;
    work->hdr.y[1] = -vertical;
    work->hdr.y[2] = vertical + 240.0f;
    work->hdr.y[3] = vertical + 240.0f;
    work->hdr.color = color;
    work->hdr.depth = 0.0f;
    work->hdr.filtered = filtered;
    work->hdr.blendMode = blendMode;
    work->hdr.levels = levels;
    work->hdr.ready = 1;
}
}
