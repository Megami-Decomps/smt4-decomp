/* event/2dEvent/SmokeFade.cpp: the smoke fade, two images whose opacities follow a row of event/smoke_fade.tbl. */
#include "event/2dEvent/SmokeFade.h"
#include <string.h>
#include "nn/os/WaitTimeSpans.h"
#include "AsdSDK/AsdDebug.h"
#include "AsdSDK/AsdMemAlloc.h"
#include "AsdSDK/Source/Gfx/AsdTexManager/AsdTMTexResource.h"
#include "AsdSDK/Source/Gfx/AsdTexManager/AsdTMTexTable.h"
#include "AsdSDK/Source/Sys/Kernel/AsdProcess.h"
#include "camp/RenderCtx.h"
#include "camp/RenderCtxTitle.h"
#include "gfx/StereoParallax.h"
#include "shard/TextureDrawCall.h"
#include "util/BitsAndBytes_VariantA.h"

/* One fade timing row of event/smoke_fade.tbl. */
struct SmokeFadeRow {
    s32 fadeOutFrames;      // 0x00
    s32 fadeOutSplit;       // 0x04
    s32 fadeInFrames;       // 0x08
    s32 fadeInSplit;        // 0x0C
};

extern "C" {
SmokeFadeState *DAT_0043df28;
SmokeFadeImage DAT_0043df40[2] = {{0x2d, 4}, {0x2d, 5}};

void gxResetColorQuadToWhite();
void efctSetSpeed(f32 speed);
s32 eventIsSkipping(void);
void titleSetSlotValueState2(s32 slot, s32 value);
void slotSetRequest(s32 slot, s32 value, u32 mask);
f32 mathInterpolateTimed(s32 total, s32 elapsed, f32 from, f32 to);
u32 taskCreateDraw(const char *, s32, s32, s32, void (*)(u32), void *, void *, u32);
void *textureGetIndexedResource(u32);
void asdTMTexTableLoadTmx(u32, s32);
void asdTMTexTableLoadEntryAsync(u32, u32);
void asdLoadFileAsyncSimple(const char *, void **, s32);
void jobStop(u32 job, s32 arg);
}

/* The row of the fade table selected by the state, or NULL while the table is not loaded. */
static __inline SmokeFadeRow *smokeFadeGetRow(s32 index)
{
    SmokeFadeRow *row = NULL;
    SmokeFadeRow *rows = static_cast<SmokeFadeRow *>(DAT_0043df28->file);
    if (rows != NULL)
        row = rows + index;
    return row;
}

static __inline bool smokeFadeImagesLoaded()
{
    s32 loaded = 0;
    for (s32 i = 0; i < 2; ++i) {
        if (asdTMTexTableNodeIsLoaded(DAT_0043df40[i].table, DAT_0043df40[i].node))
            loaded++;
    }
    return loaded == 2;
}

extern "C" {

/* Draw callback: draws the two smoke-fade images over the title scene at their opacities. */
s32 smokeFadeDraw(u32)
{
    SmokeFadeState *fade = DAT_0043df28;
    if (fade->active == 0)
        return 0;
    gxResetColorQuadToWhite();
    renderCtxSelectStereoLayout(g_titleScene);
    renderCtxPushA(g_titleScene, renderCtxPackPassFlags(1, false));
    s32 firstEntry = DAT_0043df40[0].node * 1000;
    efctSetSpeed(fade->opacity);
    texDrawTableEntryAtStoredOrigin(2, DAT_0043df40[0].table, firstEntry, 0, 0, 250);
    renderCtxPushB(g_titleScene, packNibblesAndByte(6, 1, 0));
    renderCtxCalculateStereoParallax(g_titleScene, 0.25f);
    s32 secondEntry = DAT_0043df40[1].node * 1000;
    efctSetSpeed(fade->scale);
    texDrawTableEntryAtStoredOrigin(2, DAT_0043df40[1].table, secondEntry, 0, 0, 251);
    renderStackPop(g_titleScene->stacks + RENDER_STACK_B);
    gxResetColorQuadToWhite();
    efctSetSpeed(1.0f);
    renderStackPop(g_titleScene->stacks + RENDER_STACK_A);
    return 0;
}

/* NON_MATCHING: 30 lines, register numbers only: retail holds the state pointer in r1 and the row index in r0 in the
 * row lookup (built: swapped), and the frame/split pair of phase 1 in r1/r2 (built: r2/r1). */
u32 smokeFadeUpdate(u32 job)
{
    SmokeFadeState *fade = DAT_0043df28;
    if (smokeFadeImagesLoaded() && fade->file != NULL && eventIsSkipping() != 0) {
        fade->active = 0;
        fade->phase = 3;
    }
    switch (fade->phase) {
    case 0: {
        if (!smokeFadeImagesLoaded() || fade->file == NULL)
            return 0;
        SmokeFadeRow *row = smokeFadeGetRow(fade->first);
        if (fade->second == 0) {
            titleSetSlotValueState2(0, 0);
            titleSetSlotValueState2(1, row->fadeOutFrames + 1);
            fade->scale = 1.0f;
            fade->opacity = 1.0f;
            fade->phase = 1;
        } else {
            fade->scale = 0.0f;
            fade->opacity = 0.0f;
            fade->phase = 2;
            slotSetRequest(1, row->fadeInFrames + 1, 0xFFFFFFFF);
        }
        fade->active = 1;
        return 0;
    }
    case 1: {
        SmokeFadeRow *row = smokeFadeGetRow(fade->first);
        fade->opacity = mathInterpolateTimed(row->fadeOutFrames, fade->frame, 1.0f, 0.0f);
        if (fade->frame >= row->fadeOutSplit)
            fade->scale = mathInterpolateTimed(row->fadeOutFrames - row->fadeOutSplit,
                                               fade->frame - row->fadeOutSplit, 1.0f, 0.0f);
        fade->frame++;
        if (fade->scale != 0.0f)
            return 0;
        break;
    }
    case 2: {
        SmokeFadeRow *row = smokeFadeGetRow(fade->first);
        fade->opacity = mathInterpolateTimed(row->fadeInFrames, fade->frame, 0.0f, 1.0f);
        if (fade->frame >= row->fadeInSplit)
            fade->scale = mathInterpolateTimed(row->fadeInFrames - row->fadeInSplit, fade->frame - 50, 0.0f, 1.0f);
        fade->frame++;
        if (fade->scale >= 0.95f)
            slotSetRequest(0, 0, 0xFFFFFFFF);
        if (fade->scale != 1.0f)
            return 0;
        break;
    }
    case 3:
    case 4:
        return 0;
    default:
        return 0;
    }
    fade->phase = 3;
    fade->active = 0;
    fade->frame = 0;
    return 0;
}

/* True while the smoke fade exists and has finished (phase 3). */
s32 FUN_001ca720(void)
{
    s32 result = 0;

    if (DAT_0043df28 == NULL) {
        return 0;
    }
    if (DAT_0043df28->phase == 3) {
        result = 1;
    }
    return result;
}

/* Allocates the state, creates the update job and its two draw tasks, and requests the images and the fade table. */
void smokeFadeInitialize(u32 first, u32 second)
{
    if (DAT_0043df28 == NULL) {
        asdDebugTrace("c:\\SMT4\\XRD686\\sdds4\\Patch\\event\\2dEvent\\SmokeFade.cpp", 89);
        DAT_0043df28 = static_cast<SmokeFadeState *>(asdMemAlloc(0x100, 0x100, 0, 0x28, 1));
    }
    SmokeFadeState *state = DAT_0043df28;
    memset(state, 0, sizeof(*state));
    state->job = asdProcessCreateSimple(reinterpret_cast<const s8 *>("SmokeFade Calc"), 1, 0, 0, reinterpret_cast<AsdProcUpdateFunc>(smokeFadeUpdate), NULL, NULL);
    taskCreateDraw("SmokeFade DrawUpLeft", 0x81, 0, 0, reinterpret_cast<void (*)(u32)>(smokeFadeDraw), NULL, NULL, state->job);
    taskCreateDraw("SmokeFade DrawUpRight", 0xdf, 0, 0, reinterpret_cast<void (*)(u32)>(smokeFadeDraw), NULL, NULL, state->job);
    state->frame = 0;
    state->phase = 0;
    state->active = 0;
    state->scale = 1.0f;
    state->opacity = 1.0f;
    state->first = first;
    state->second = second;
    for (s32 i = 0; i < 2; ++i) {
        if (textureGetIndexedResource(DAT_0043df40[i].table) == NULL) {
            asdTMTexTableLoadTmx(DAT_0043df40[i].table, 0);
            DAT_0043df40[i].loadedTable = 1;
        }
        if (!asdTMTexTableNodeIsLoaded(DAT_0043df40[i].table, DAT_0043df40[i].node)) {
            asdTMTexTableLoadEntryAsync(DAT_0043df40[i].table, DAT_0043df40[i].node);
            DAT_0043df40[i].loadedNode = 1;
        }
    }
    asdLoadFileAsyncSimple("event/smoke_fade.tbl", &state->file, 0);
}

/* Frees the smoke fade's table file, releases its texture nodes and entries, stops its job and frees the state. */
void smokeFadeDestroy(void)
{
    SmokeFadeState *state = DAT_0043df28;
    s32 i;

    asdMemFree(state->file);
    for (i = 0; i < 2; i++) {
        if (DAT_0043df40[i].loadedNode) {
            if (asdTMTexTableNodeIsLoaded(DAT_0043df40[i].table, DAT_0043df40[i].node)) {
                asdTMTexTableReleaseNode(DAT_0043df40[i].table, DAT_0043df40[i].node);
            }
            DAT_0043df40[i].loadedNode = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        if (DAT_0043df40[i].loadedTable) {
            if (textureGetIndexedResource(DAT_0043df40[i].table)) {
                asdTMTexTableFreeEntry(DAT_0043df40[i].table);
            }
            DAT_0043df40[i].loadedTable = 0;
        }
    }
    jobStop(state->job, 0);
    asdMemFree(state);
    DAT_0043df28 = NULL;
}

} /* extern "C" */
