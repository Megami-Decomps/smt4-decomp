#include "AsdSDK/Source/Gfx/Effect/effPolygonWind.h"
#include "util/ValueLimits.h"
#include "AsdSDK/AsdDebug.h"

extern "C" {

extern const char DAT_00544cd8[]; /* effPolygonWind.cpp: __FILE__ */

void *memAlloc(int, int, int, int size, int align, int);
PolyGeom *FUN_00390164(u32 segments, u32 sides, u8 *table, int w, int tableSize);
void asdTextureHolderLoad(PolyGeom *geom, void *texture);
void refSlotAssign(PolyGeom *geom, u32 texture);
u32 sysGetTableWord(int id);
void FUN_003cb24c(PolyWindBlock *block, PolyWindParams *params);

extern u8 g_effPolyGeomIndexTable;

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

/* Builds the geometry block of a wind polygon effect, textured with the
 * given texture or a default one, and initializes its segments. */
PolyWindBlock *effPolyWindGeomCreate2(PolyWindParams *params, void *texture)
{
    PolyWindBlock *block = allocWindBlock(params);

    block->geom = FUN_00390164(params->segments & 0xffff, params->sides & 0xffff, &g_effPolyGeomIndexTable, 4, 0x4c);
    if (texture == NULL) {
        refSlotAssign(block->geom, sysGetTableWord(20));
    } else {
        asdTextureHolderLoad(block->geom, texture);
    }
    FUN_003cb24c(block, params);
    return block;
}

} /* extern "C" */
