/* NON_MATCHING: 32 lines: the object set-up now matches retail (writeback store included); retail copies the
 * default color with one vstmia s0-s3 where the build splits w into a vstr, keeps the create argument in fp and
 * the kind table in sl (the build swaps them) and stores the create result without a copy (`str r0,[r4,#60]`). */
#include "AsdSDK/Source/Gfx/Effect/effPolygonFlash.h"
#include "AsdSDK/AsdDebug.h"
#include <string.h>

static __inline void quaternionSetIdentity(PolyVec4 *quaternion)
{
    PolyVec4 zero = {0, 0, 0, 0};
    *quaternion = zero;
    quaternion->w = 1.0f;
}

extern "C" {

void *memAlloc(int, int, int, int size, int align, int);
void __aeabi_memcpy(void *dst, const void *src, int size);

extern PolyFlashKind g_polyFlashKinds[];
extern PolyVec4 g_polyDefaultColor;
extern const char g_effPolygonFlashSourceFileName[];

/* Creates a flash polygon object of the given kind: allocates the object and its work area,
 * copies the parameter block into the work area, builds the kind's state and starts it. */
PolyObject *effPolyFlashCreate(u32 kind, void *params, s32 arg)
{
    s32 workSize = g_polyFlashKinds[kind].workSize;
    asdDebugTrace(g_effPolygonFlashSourceFileName, 3402);
    PolyObject *obj = (PolyObject *)memAlloc(0x10000, 0x100, 0, workSize + 0x50, 0x10, 1);

    obj->unk30 = -1;
    obj->work = obj->workData;
    obj->frame = 0;
    obj->kind = kind;
    obj->color = g_polyDefaultColor;
    quaternionSetIdentity(&obj->rotation0);
    quaternionSetIdentity(&obj->rotation1);
    __aeabi_memcpy(obj->work, params, workSize);
    obj->state = g_polyFlashKinds[kind].create(params, arg);
    g_polyFlashKinds[kind].start(obj);
    return obj;
}

} /* extern "C" */
