/* event/2dEvent/EventEffect.cpp: the blink-fade event effect, one centred image and a sliding left/right pair. */
#include "event/2dEvent/BlinkFade.h"
#include <string.h>
#include "nn/os/WaitTimeSpans.h"
#include "AsdSDK/AsdDebug.h"
#include "AsdSDK/AsdMemAlloc.h"
#include "AsdSDK/Source/Gfx/AsdTexManager/AsdTMTexResource.h"
#include "AsdSDK/Source/Gfx/AsdTexManager/AsdTMTexTable.h"
#include "AsdSDK/Source/Sys/Kernel/AsdProcess.h"
#include "AsdSDK/Source/Sys/Mem/AsdMemory.h"
#include "camp/RenderCtx.h"
#include "camp/RenderCtxTitle.h"
#include "shard/TextureDrawCall_Payload.h"

extern "C" {
BlinkFadeWork *g_eventEffect;
BlinkFadeTexture DAT_0043df00[2] = {{0x2d, 4}, {0x2d, 6}};

void gxResetColorQuadToWhite();
void efctSetSpeed(f32 speed);
u32 packNibblesAndByte(u32 first, u32 second, u32 third);
void renderCtxCalculateStereoParallax(RenderCtx *context, f32 depth);
u32 taskCreateDraw(const s8 *name, s32 group, u16 startDelay, u16 endDelay,
                   AsdProcUpdateFunc update, AsdProcFunc destroy, u32 work, u32 parent);
void *textureGetIndexedResource(u32 table);
void asdTMTexTableLoadTmx(u32 table, s32 mode);
void asdTMTexTableLoadEntryAsync(u32 table, u32 node);
s32 lerpIntSplitClamped(s32 start, s32 end, s32 duration, s32 frame);
f32 mathInterpolateTimed(s32 duration, s32 frame, f32 from, f32 to);
s32 eventIsSkipping(void);
void jobStop(u32 job, s32 flags);

/* Draw callback of the blink fade: one centred image, then the left/right pair offset by the position. */
u8 eventEffectBlinkFadeDraw(u32)
{
    BlinkFadeWork *work = g_eventEffect;
    if (work->visible == 0) {
        return 0;
    }
    gxResetColorQuadToWhite();
    renderCtxSelectStereoLayout(g_titleScene);
    renderCtxPushA(g_titleScene, renderCtxPackPassFlags(1, false));
    renderCtxPushB(g_titleScene, packNibblesAndByte(6, 1, 0));
    renderCtxCalculateStereoParallax(g_titleScene, 0.25f);
    s32 firstEntry = DAT_0043df00[0].node * 1000;
    efctSetSpeed(work->alpha);
    TextureDrawPayloadIV payload;
    payload.words[0] = 0;
    payload.words[1] = 250;
    texDrawTableEntryAtStoredOrigin(2, DAT_0043df00[0].table, firstEntry, 0, payload);
    renderStackPop(g_titleScene->stacks + RENDER_STACK_B);
    s32 secondEntry = DAT_0043df00[1].node * 1000;
    efctSetSpeed(1.0f);
    payload.words[0] = -work->position;
    payload.words[1] = 251;
    texDrawTableEntryAtStoredOrigin(2, DAT_0043df00[1].table, secondEntry, 0, payload);
    payload.words[0] = work->position;
    texDrawTableEntryAtStoredOrigin(2, DAT_0043df00[1].table, secondEntry + 1, 0, payload);
    gxResetColorQuadToWhite();
    efctSetSpeed(1.0f);
    renderStackPop(g_titleScene->stacks + RENDER_STACK_A);
    return 0;
}

/* NON_MATCHING: 4 lines, scheduling only: at two mathInterpolateTimed calls retail sets the duration (mov r0) before
 * loading the 0.6f/0.0f constant, the build after. */
/* Update the blink-fade event effect: waits for its textures, then slides and fades for 300 frames. */
s32 eventEffectBlinkFadeUpdate(u32)
{
    BlinkFadeWork *work = g_eventEffect;
    switch (work->state) {
    case 0: {
        s32 loaded = 0;
        for (s32 i = 0; i < 2; i++) {
            if (asdTMTexTableNodeIsLoaded(DAT_0043df00[i].table, DAT_0043df00[i].node) != 0) {
                loaded++;
            }
        }
        if (loaded == 2) {
            screenFadeSlotReset(0);
            work->state = 1;
            work->visible = 1;
        }
        break;
    }
    case 1:
        if ((u32)(work->frame - 15) <= 120) {
            work->position = lerpIntSplitClamped(40, -180, 120, work->frame - 15);
        }
        if ((u32)(work->frame - 136) <= 6) {
            work->position = lerpIntSplitClamped(-180, 40, 6, work->frame - 136);
        }
        if ((u32)(work->frame - 143) <= 7) {
            work->position = lerpIntSplitClamped(40, -180, 7, work->frame - 143);
        }
        if ((u32)(work->frame - 195) <= 4) {
            work->position = lerpIntSplitClamped(-180, 40, 4, work->frame - 195);
        }
        if ((u32)(work->frame - 200) <= 6) {
            work->position = lerpIntSplitClamped(40, -180, 6, work->frame - 200);
        }
        if ((u32)(work->frame - 207) <= 4) {
            work->position = lerpIntSplitClamped(-180, 40, 4, work->frame - 207);
        }
        if (work->frame >= 212) {
            work->position = lerpIntSplitClamped(40, -180, 45, work->frame - 212);
        }
        if ((u32)(work->frame - 15) <= 187) {
            work->alpha = mathInterpolateTimed(202, work->frame - 15, 1.0f, 0.6f);
        }
        if ((u32)(work->frame - 203) <= 7) {
            work->alpha = mathInterpolateTimed(8, work->frame - 203, 0.6f, 0.7f);
        }
        if (work->frame >= 240) {
            work->alpha = mathInterpolateTimed(60, work->frame - 240, 0.7f, 0.0f);
        }
        work->frame++;
        if (work->frame > 300) {
            work->visible = 0;
            work->state = 2;
        }
        break;
    }
    if (eventIsSkipping() != 0) {
        s32 loaded = 0;
        for (s32 i = 0; i < 2; i++) {
            if (asdTMTexTableNodeIsLoaded(DAT_0043df00[i].table, DAT_0043df00[i].node) != 0) {
                loaded++;
            }
        }
        if (loaded == 2) {
            work->state = 2;
        }
    }
    return 0;
}

void eventEffectBlinkFadeInit()
{
    if (g_eventEffect == NULL) {
        asdDebugTrace("c:\\SMT4\\XRD686\\sdds4\\Patch\\event\\2dEvent\\EventEffect.cpp", 0x54);
        g_eventEffect = (BlinkFadeWork *)asdMemAlloc(
            ASD_HEAP_MAIN, ASD_ALIGN_DEFAULT, 0, sizeof(BlinkFadeWork), 1);
    }
    BlinkFadeWork *work = g_eventEffect;
    memset(work, 0, sizeof(*work));
    work->job = asdProcessCreateSimple((const s8 *)"BlinkFade Calc", 1, 0, 0, eventEffectBlinkFadeUpdate, NULL, 0);
    taskCreateDraw((const s8 *)"BlinkFade DrawUpLeft", 0x81, 0, 0, reinterpret_cast<AsdProcUpdateFunc>(eventEffectBlinkFadeDraw), NULL, 0, work->job);
    taskCreateDraw((const s8 *)"BlinkFade DrawUpRight", 0xdf, 0, 0, reinterpret_cast<AsdProcUpdateFunc>(eventEffectBlinkFadeDraw), NULL, 0, work->job);
    work->frame = 0;
    work->state = 0;
    work->visible = 0;
    work->alpha = 1.0f;
    work->position = 40;
    for (s32 i = 0; i < 2; ++i) {
        if (textureGetIndexedResource(DAT_0043df00[i].table) == NULL) {
            asdTMTexTableLoadTmx(DAT_0043df00[i].table, 0);
            DAT_0043df00[i].ownsTable = 1;
        }
        if (!asdTMTexTableNodeIsLoaded(DAT_0043df00[i].table, DAT_0043df00[i].node)) {
            asdTMTexTableLoadEntryAsync(DAT_0043df00[i].table, DAT_0043df00[i].node);
            DAT_0043df00[i].ownsNode = 1;
        }
    }
}

/* Whether the event effect exists and is in state 2. */
u32 eventEffectIsState2(void)
{
    BlinkFadeWork *effect = g_eventEffect;
    u32 result = 0;

    if (effect == NULL) {
        return 0;
    }
    if (effect->state == 2) {
        result = 1;
    }
    return result;
}

/* Releases the blink fade's texture nodes and table entries, stops its job and frees its work. */
void eventEffectFreeTextures(void)
{
    BlinkFadeWork *work = g_eventEffect;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (DAT_0043df00[i].ownsNode) {
            if (asdTMTexTableNodeIsLoaded(DAT_0043df00[i].table, DAT_0043df00[i].node)) {
                asdTMTexTableReleaseNode(DAT_0043df00[i].table, DAT_0043df00[i].node);
            }
            DAT_0043df00[i].ownsNode = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        if (DAT_0043df00[i].ownsTable) {
            if (textureGetIndexedResource(DAT_0043df00[i].table) != NULL) {
                asdTMTexTableFreeEntry(DAT_0043df00[i].table);
            }
            DAT_0043df00[i].ownsTable = 0;
        }
    }
    jobStop(work->job, 0);
    asdMemFree(work);
    g_eventEffect = NULL;
}

} /* extern "C" */
