#include "AsdSDK/Source/Gfx/Effect/effPolygonWind.h"
#include "AsdSDK/AsdDebug.h"
#include "util/ValueLimits.h"

extern "C" {

extern const char DAT_00544cd8[]; /* __FILE__ of effPolygonWind.cpp */

void *memAlloc(int, int, int, int size, int align, int);
PolyGeom *FUN_002ff43c(PolyGeom *src);
void FUN_003cb24c(PolyWindBlock *block, PolyWindParams *params);

/* Allocates a wind block with room for the effect's segments after its 12-byte header, recording the allocation site first,
 * and gives the effect at least 3 sides. The kind's create and clone share it: both trace this one line. */
static PolyWindBlock *allocWindBlock(PolyWindParams *params)
{
    u32 count = params->segments;
    u32 size = count * 0x30 + 0xc;
    asdDebugTrace(DAT_00544cd8, 559);
    PolyWindBlock *block = (PolyWindBlock *)memAlloc(0x10000, 0x100, 0, size, 0x10, 1);
    block->data = block->payload;
    block->self = block;
    params->sides = atLeastU32(params->sides, 3);
    return block;
}

/* Clones the geometry block of a wind polygon object and initializes its segments. */
PolyWindBlock *effPolyWindGeomClone2(PolyObject *obj)
{
    PolyWindBlock *srcBlock = (PolyWindBlock *)obj->state;
    PolyWindParams *params = (PolyWindParams *)obj->work;
    PolyWindBlock *block = allocWindBlock(params);
    block->geom = FUN_002ff43c(srcBlock->geom);
    FUN_003cb24c(block, params);
    return block;
}

} /* extern "C" */
