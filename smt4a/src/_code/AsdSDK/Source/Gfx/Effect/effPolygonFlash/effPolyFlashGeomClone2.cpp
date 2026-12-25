/* NON_MATCHING: allocation head (allocGeomBlock, here static __inline: as plain static the new block moves to r5 before the
 * unk70 clamp), the clone-source writeback load and the cached segment count match; only retail's copy of the geometry
 * result into r1 (`mov r1, r0` before the segment test) differs.
 * Moving the clamp into the allocator, as effPolygonWind does, makes this IDENTICAL but takes effPolyFlashGeomTexCreate2,
 * which traces the same line, much further from retail. */
#include "AsdSDK/Source/Gfx/Effect/effPolygonFlash.h"
#include "AsdSDK/AsdDebug.h"

extern "C" {

extern const char g_effPolygonFlashSourceFileName[]; /* effPolygonFlash.cpp: __FILE__ */
void *memAlloc(int, int, int, int size, int align, int);
PolyGeom *effGeomCloneHandle(PolyGeom *src);

/* Allocates a geometry block (16-byte header plus `payloadBytes`), recording the allocation site first. */
static __inline PolyGeomBlock *allocGeomBlock(u32 payloadBytes, s32 line)
{
    asdDebugTrace(g_effPolygonFlashSourceFileName, line);
    PolyGeomBlock *block = (PolyGeomBlock *)memAlloc(0x10000, 0x100, 0, payloadBytes + 0x10, 0x10, 1);
    block->data = block->payload;
    block->self = block;
    return block;
}

/* Clones the geometry block of a polygon object, clamping its unk70 to at least 1, and gives each segment alternating texture coordinates. */
PolyGeomBlock *effPolyFlashGeomClone2(PolyObject *obj)
{
    PolyCloneSrc *src = (PolyCloneSrc *)&obj->state;
    PolyGeomBlock *srcBlock = src->block;
    PolyParams *params = src->params;
    PolyGeomBlock *block = allocGeomBlock(params->segments * 0x18, 1199);
    PolyGeom *geom;

    params->unk70 = (params->unk70 <= 1) ? 1 : params->unk70;
    geom = effGeomCloneHandle(srcBlock->geom);
    block->geom = geom;
    if (params->segments != 0) {
        u32 segments = params->segments;
        PolyQuadUV *uv = geom->buf->uv;
        u32 i;

        for (i = 0; i < segments; i++) {
            if (i & 1) {
                uv->u0 = 0.5f; uv->v0 = 0;
                uv->u1 = 0;    uv->v1 = 0;
                uv->u2 = 0.5f; uv->v2 = 1.0f;
                uv->u3 = 0;    uv->v3 = 1.0f;
            } else {
                uv->u0 = 1.0f; uv->v0 = 0;
                uv->u1 = 0.5f; uv->v1 = 0;
                uv->u2 = 1.0f; uv->v2 = 1.0f;
                uv->u3 = 0.5f; uv->v3 = 1.0f;
            }
            uv++;
        }
    }
    return block;
}

} /* extern "C" */
