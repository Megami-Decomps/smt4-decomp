#include "camp/RenderCtx.h"
#include "ui/MarkerRing.h"
#include "camp/RenderCtxA.h"
#include "shard/TextureDrawCall.h"
#include "code/Code0016.h"
#include "shard/W6_W6Match2_EntrySequence.h"
#include "AsdSDK/Source/Gfx/AsdTexManager/AsdTMTexTable.h"


extern "C" {
void gxResetColorQuadToWhite(void);

/* Draws the marker ring's nine slot sprites and the two rotating highlight pairs. */
void uiDrawMarkerRing(MarkerRing *ring)
{
    f32 positions[9][2];
    renderCtxPush(g_renderCtx, RENDER_STACK_A, renderCtxPackPassFlags(1, 0));
    efctSetSpeed(1.0f);
    gxResetColorQuadToWhite();
    asdTMTexTableEntryAt(43, ring->image);
    texDrawCompositeSprite(2, 43, ring->image, 0, 0, 211);
    for (s32 i = 0; i < 9; i++) {
        TextureTableEntryIV *slot = asdTMTexTableEntryAt(43, i + 98);
        positions[i][0] = slot->x;
        positions[i][1] = slot->y;
        texDrawTableEntryAtStoredOrigin(2, 43, 95, slot->x, slot->y, 211);
    }
    ring->phase = (ring->phase + 1) % 4;
    if (ring->phase <= 0) {
        ring->slot++;
    }
    ring->slot = ring->slot % 8;
    s32 first = ring->slot;
    s32 second = (first + 1) & 7;
    s32 third = (first + 4) & 7;
    s32 fourth = (third + 1) & 7;
    texDrawTableEntryAtStoredOrigin(2, 43, 97, (s32)positions[first][0], (s32)positions[first][1], 211);
    texDrawTableEntryAtStoredOrigin(2, 43, 96, (s32)positions[second][0], (s32)positions[second][1], 211);
    texDrawTableEntryAtStoredOrigin(2, 43, 97, (s32)positions[third][0], (s32)positions[third][1], 211);
    texDrawTableEntryAtStoredOrigin(2, 43, 96, (s32)positions[fourth][0], (s32)positions[fourth][1], 211);
    renderCtxPopCounted(g_renderCtx, RENDER_STACK_A);
    efctSetSpeed(1.0f);
}
} /* extern "C" */
