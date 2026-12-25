#include "ui/UiSpriteApi.h"
#include "camp/RenderCtx.h"
#include "common.h"
#include <stddef.h>
#include <string.h>
#include "shard/TextureDrawCall.h"
#include "text/TextDraw.h"
#include "AsdSDK/Source/Gfx/AsdTexManager/AsdTMTexTable.h"
#include "camp/RenderCtxA.h"

/* The menu work block (only the fields the spinner uses). */
struct SpinnerWork {
    /* 0x0000 */ u8 unk0000[0x12D1];
    /* 0x12D1 */ s8 requested;      /* s8: retail reads it through a literal offset register */
    /* 0x12D2 */ u8 shown;
    /* 0x12D3 */ u8 unk12D3;
    /* 0x12D4 */ s32 tick;
    /* 0x12D8 */ s32 phase;
    /* 0x12DC */ UiSpriteState anchor;
};
typedef char SpinnerWorkAnchorOffsetCheck[offsetof(SpinnerWork, anchor) == 0x12DC ? 1 : -1];


/* The shared text settings (font at 0x08, the spinner tick length at 0x04). */
struct UiTextFontSettings {
    /* 0x00 */ u32 unk00;
    /* 0x04 */ s32 tickLength;
    /* 0x08 */ u32 font;
};

struct FloatPoint {
    f32 x;
    f32 y;
};

extern "C" {
extern UiTextFontSettings g_uiTextFontSettings;

void renderStackPushIndexed(RenderCtxA *context, s32 index, u32 value);
void renderCtxPopState(RenderCtxA *context, s32 index);
void efctSetSpeed(f32 speed);
void gxResetColorQuadToWhite(void);
void texDrawCompositeSprite(s32 a, s32 b, s32 sprite, s32 x, s32 y, s32 order);

/* Draws the spinner: eight dots around a ring, two opposite ones lit with their followers, and the
 * "Activating..." label; steps the animation by one tick. */
void loadingRingDraw(SpinnerWork *work)
{
    FloatPoint points[9];
    renderStackPushIndexed(g_renderCtx, 3, renderCtxPackPassFlags(1, 0));
    efctSetSpeed(1.0f);
    gxResetColorQuadToWhite();
    texDrawCompositeSprite(2, 19, 29, vec2GetXInt(&work->anchor), 0, 211);
    work->tick++;
    work->tick %= g_uiTextFontSettings.tickLength;
    if (work->tick <= 0)
        work->phase++;
    work->phase &= 7;
    s32 next = (work->phase + 1) & 7;
    for (s32 i = 0; i < 9; i++) {
        TextureTableEntryIV *point = asdTMTexTableEntryAt(19, 0x1124 + i);
        points[i].x = (f32)point->x;
        points[i].y = (f32)point->y;
        texDrawTableEntryAtStoredOrigin(1, 19, 0x1121, vec2GetXInt(&work->anchor) + point->x, point->y, 6);
    }
    texDrawTableEntryAtStoredOrigin(1, 19, 0x1123, (s32)((f32)vec2GetXInt(&work->anchor) + points[work->phase].x), (s32)points[work->phase].y, 6);
    texDrawTableEntryAtStoredOrigin(1, 19, 0x1122, (s32)((f32)vec2GetXInt(&work->anchor) + points[next].x), (s32)points[next].y, 6);
    s32 opposite = (work->phase + 4) & 7;
    s32 oppositeNext = (opposite + 1) & 7;
    texDrawTableEntryAtStoredOrigin(1, 19, 0x1123, (s32)((f32)vec2GetXInt(&work->anchor) + points[opposite].x), (s32)points[opposite].y, 6);
    texDrawTableEntryAtStoredOrigin(1, 19, 0x1122, (s32)((f32)vec2GetXInt(&work->anchor) + points[oppositeNext].x), (s32)points[oppositeNext].y, 6);
    TextureTableEntryIV *label = asdTMTexTableEntryAt(19, 0x1120);
    char text[32];
    /* Shift-JIS full-width "Activating..." */
    strcpy(text, "\x82\x60\x82\x83\x82\x94\x82\x89\x82\x96\x82\x81\x82\x94\x82\x89\x82\x8E\x82\x87\x81\x44\x81\x44\x81\x44");
    textDrawString((f32)(vec2GetXInt(&work->anchor) - 20 + label->x), (f32)label->y, 0.0f, 4, 0.0f, g_uiTextFontSettings.font,
                 1.0f, text);
    renderCtxPopState(g_renderCtx, 3);
    efctSetSpeed(1.0f);
    uiSpriteAdvanceAnimation(&work->anchor, 1.0f);
    if (work->requested == 0) {
        return;
    }
    if (uiSpriteGetCompletionState(&work->anchor) != 0) {
        work->shown = 1;
    }
}

} /* extern "C" */
