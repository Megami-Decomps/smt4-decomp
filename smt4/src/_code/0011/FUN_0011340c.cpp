/* NON_MATCHING: register allocation only: retail keeps the colour in fp and reads the captured-right flag through a
 * work+0xF00 base, and it orders the float constant loads and the right edge's addition differently. */
#include "common.h"
#include "frame_tex/FrameTex.h"
#include "camp/RenderCtx.h"
#include "camp/RenderCtxTitle.h"
#include "AsdSDK/Source/Gfx/Tex/AsdTexture.h"
#include "AsdSDK/Source/Sys/Mem/AsdMemory.h"
#include "gfx/StereoParallax.h"
#include "gfx/SpritePartDraw.h"
#include "shard/TextureDrawCall.h"
#include "ui/UiSpriteApi.h"
#include "util/BitsAndBytes.h"

extern "C" {
f32 FUN_002b99b8(f32 base, f32 exponent); /* powf */
void FUN_002ba1e0(u32 color0, u32 color1, u32 color2, u32 color3,
    f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1,
    f32 x2, f32 y2, f32 z2, f32 x3, f32 y3, f32 z3,
    f32 u0, f32 v0, f32 u1, f32 v1, f32 u2, f32 v2, f32 u3, f32 v3);
void effectRenderTransformedInstance(UiSpriteState *sprite, f32 horizontalOffset);

/* Draws the camp background: the captured screen as a quad shifted by the stereo parallax, then the frame
 * texture, the camp items and the close widget. */
void FUN_0011340c(s32 alternate)
{
    FrameTexWork *work = g_frameTex;
    if (work == NULL || work->value == 0)
        return;

    renderCtxPushA(g_titleScene, renderCtxPackPassFlags(1, false));
    renderCtxPushB(g_titleScene, packNibblesAndByte(6, 7, 0));
    renderCtxSelectStereoLayout(g_titleScene);
    s32 shift = (s32)renderCtxCalculateStereoParallax(g_titleScene, work->campWidthScale);

    const f32 left = (f32)shift;
    const f32 top = 0.0f;
    const f32 right = left + 400.0f;
    const f32 bottom = 240.0f;
    const f32 depth = 0.0f;
    u32 color = 0xffffffff;
    FrameTexWork *capture = g_frameTex;
    f32 textureExtent = bottom;
    if (capture->campCaptureResult == 0)
        textureExtent = 480.0f;
    f32 scale = FUN_002b99b8(2.0f, 1.0f);
    f32 screenWidth = 400.0f / scale;
    f32 captureExtent = textureExtent / scale;
    AsdTexture *surface;
    if (alternate == 0 && capture->campCapturedRight) {
        surface = capture->surfaceRight;
    } else {
        surface = capture->surfaceLeft;
    }
    /* The capture is stored sideways: the texture's height is the screen's width. */
    f32 v = screenWidth / static_cast<f32>(surface->dimensions.height);
    f32 u = captureExtent / static_cast<f32>(surface->dimensions.width);
    surface->filterX = 1;
    surface->filterY = 1;
    renderCtxSelectTexture(g_titleScene, surface);
    FUN_002ba1e0(color, color, color, color,
        left, top, depth, right, top, depth,
        left, bottom, depth, right, bottom, depth,
        u, 0.0f, u, v, 0.0f, 0.0f, 0.0f, v);

    efctSetSpeed(vec2GetSpeed(&work->campFrameWidget));
    texDrawTableEntryAtStoredOrigin(2, 29, 2000, shift, 0, 11);
    efctSetSpeed(1.0f);

    s32 itemShift = (s32)renderCtxCalculateStereoParallax(g_titleScene, work->campHeightScale);
    renderCtxPushB(g_titleScene, packNibblesAndByte(6, 1, 0));
    for (s32 i = 0; i < 24; i++)
        effectRenderTransformedInstance(&work->campItems[i], (f32)itemShift);
    if (!work->campClosing) {
        s32 x = vec2GetXInt(&work->campCloseWidget);
        s32 y = vec2GetYInt(&work->campCloseWidget);
        texDrawCompositeSprite(2, 29, 10, x + itemShift, y, 21);
    }
    renderCtxPopCounted(g_titleScene, RENDER_STACK_B);
    renderCtxPopCounted(g_titleScene, RENDER_STACK_B);
    renderCtxPopCounted(g_titleScene, RENDER_STACK_A);
}

} /* extern "C" */
