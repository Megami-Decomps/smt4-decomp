#include "camp/RenderCtx.h"
#include "camp/RenderCtxA.h"

extern "C" {
u32 FUN_00169d8c(u32 selector);
u32 FUN_00169db4(u32 selector);
u32 asdGxPresetsGetEnable(u32 selector);
s32 stateValuesGetBySelector(u32 selector);

/* Mirrors the requested scissor rectangle into viewport coordinates and pushes it with scissoring on. */
u32 FUN_00168e00(s32 x, s32 y, s32 width, s32 height)
{
    u32 viewport = renderCtxGetStereoMode(g_renderCtx);
    s32 maximumX = FUN_00169d8c(viewport) - 1;
    s32 maximumY = FUN_00169db4(viewport) - 1;
    switch (asdGxPresetsGetEnable(viewport)) {
    case 0x500:
        break;
    case 0x501: {
        const bool fullResolution = stateValuesGetBySelector(viewport) != 0;
        maximumY = fullResolution ? maximumY : maximumY / 2;
        if (fullResolution) {
            y *= 2;
            height *= 2;
        }
        break;
    }
    }
    s32 minimumX = maximumX - (x + width) + 1;
    s32 endX = maximumX - x;
    s32 minimumY = maximumY - (y + height) + 1;
    s32 endY = maximumY - y;
    if (minimumX < 0)
        minimumX = 0;
    if (endX < 0)
        endX = 0;
    if (minimumX > maximumX)
        minimumX = maximumX;
    if (endX > maximumX)
        endX = maximumX;
    if (minimumY < 0)
        minimumY = 0;
    if (endY < 0)
        endY = 0;
    if (minimumY > maximumY)
        minimumY = maximumY;
    if (endY > maximumY)
        endY = maximumY;
    renderCtxPush(g_renderCtx, RENDER_STACK_SCISSOR_MINIMUM, (u32)minimumY | ((u32)minimumX << 16));
    renderCtxPush(g_renderCtx, RENDER_STACK_SCISSOR_MAXIMUM, (u32)endY | ((u32)endX << 16));
    renderCtxPush(g_renderCtx, RENDER_STACK_SCISSOR, RENDER_STATE_SCISSOR);
    return 1;
}
}
