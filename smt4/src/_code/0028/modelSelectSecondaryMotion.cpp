/* NON_MATCHING: 20 lines: the track lookup now goes through GetMaterialAnimObject (slot 0 set up before the group
 * test, as retail); retail still swaps r0/r1 in the setMotion and interpolate calls and stores blendChanged after
 * the previous blend. */
#include "AsdSDK/Source/Gfx/Model/AsdMdlManager.h"
#include "AsdSDK/Source/Gfx/Model/AsdMdlMotionInline.h"

/* Selects a secondary motion and updates its interpolation without exceeding the track's limit (the body is
 * shared with the callers retail inlined it into). */
extern "C" void modelSelectSecondaryMotion(AsdMdlNode *model, s32 index, f32 blend)
{
    asdMdlSelectSecondaryMotion(model, index, blend);
}
