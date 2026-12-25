#include "camp/RenderCtxTitle.h"

extern "C" u32 FUN_002ae1e8(u32 kind);
extern "C" s32 asdGxPresetsGetEnable(u32 viewport);
extern "C" s32 stateValuesGetBySelector(u32 viewport);

/* Mirrors the requested scissor rectangle into viewport coordinates and pushes it with scissoring on. */
extern "C" s32 renderCtxSetMirroredScissorRect(s32 x, s32 y, s32 width, s32 height)
{
    u32 viewport = renderCtxGetStereoMode(g_titleScene);
    s32 maximumX = FUN_002ae210(viewport) - 1;
    s32 maximumY = FUN_002ae1e8(viewport) - 1;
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
    renderCtxPush(g_titleScene, RENDER_STACK_SCISSOR_MINIMUM, (u32)minimumY | ((u32)minimumX << 16));
    renderCtxPush(g_titleScene, RENDER_STACK_SCISSOR_MAXIMUM, (u32)endY | ((u32)endX << 16));
    renderCtxPush(g_titleScene, RENDER_STACK_SCISSOR, RENDER_STATE_SCISSOR);
    return 1;
}
