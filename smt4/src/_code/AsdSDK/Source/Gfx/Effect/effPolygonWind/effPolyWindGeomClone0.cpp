#include "AsdSDK/Source/Gfx/Effect/effPolygonWind.h"
#include "AsdSDK/AsdDebug.h"
#include "util/ValueLimits.h"

extern "C" {

extern const char DAT_00410604[]; /* __FILE__ of effPolygonWind.cpp */

void *memAlloc(int, int, int, int size, int align, int);
PolyGeom *FUN_00219fc4(PolyGeom *src);
void FUN_003269d4(PolyWindBlock *block, PolyWindParams *params);

/* Allocates a wind block with room for the effect's segments after its 12-byte header, recording the allocation site first,
 * and gives the effect at least 3 sides. The kind's create and clone share it: both trace this one line. */
static PolyWindBlock *allocWindBlock(PolyWindParams *params)
{
    u32 count = params->segments;
    u32 size = count * 0x2c + 0xc;
    asdDebugTrace(DAT_00410604, 1041);
    PolyWindBlock *block = (PolyWindBlock *)memAlloc(0x10000, 0x100, 0, size, 0x10, 1);
    block->data = block->payload;
    block->self = block;
    params->sides = atLeastU32(params->sides, 3);
    return block;
}

/* Clones the geometry block of a wind polygon object and initializes its segments. */
PolyWindBlock *effPolyWindGeomClone0(PolyObject *obj)
{
    PolyWindBlock *srcBlock = (PolyWindBlock *)obj->state;
    PolyWindParams *params = (PolyWindParams *)obj->work;
    PolyWindBlock *block = allocWindBlock(params);
    block->geom = FUN_00219fc4(srcBlock->geom);
    FUN_003269d4(block, params);
    return block;
}

} /* extern "C" */
