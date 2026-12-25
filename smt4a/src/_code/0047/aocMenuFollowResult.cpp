/* NON_MATCHING: 20 lines. Written on AocMenu as an else-if chain of whole step changes (retail's layout, the
 * request pair passed with one ldm, the AocMenuRequest copied whole); retail materialises the zero in r7 before the
 * first result test, so g_aocMain's address takes r8 (one more saved register, a 24-byte frame). */
#include "classes/AocMenu.h"
#include "shard/W4_Match3_AocMainA.h"
#include "nn/Result.h"

static __inline s32 resultLevel(u32 result)
{
    u32 level = result >> 27;
    if (result & 0x80000000)
        level -= 32;
    return static_cast<s32>(level);
}

extern "C" {
void nnOsThreadImplDestroy(void *operation);
u32 legacyResourceIdRemap(const u32 *result);
s32 resourceResultMatchesKnownRanges(const u32 *result);
s32 resourceResultMatchesRemappedCodes(const u32 *result);
s32 queryResultFailureOnly(const u32 *result);
void FUN_00473d74(AocMain *main, u32 result, u32 detail);

/* Completes a queued add-on operation, routing retriable and permanent errors to the error steps. */
void aocMenuFollowResult(AocMenu *menu, u32 unused, u32 nextStep)
{
    AocMain *main = g_aocMain;
    nnOsThreadImplDestroy(&main->thread);
    if (legacyResourceIdRemap(&menu->request.result.code) == 0xc9413891u)
        return;
    FUN_00473d74(g_aocMain, menu->request.result.code, menu->request.result.description);
    if (resourceResultMatchesKnownRanges(&menu->request.result.code)) {
        aocMenuChangeStep(menu, 3);
    } else if (resourceResultMatchesRemappedCodes(&menu->request.result.code) ||
               nnResultIsFailure(queryResultFailureOnly(&main->queryResult))) {
        aocMenuChangeStep(menu, 3);
    } else if (resultLevel(legacyResourceIdRemap(&menu->request.result.code)) != -4 &&
               resultLevel(legacyResourceIdRemap(&menu->request.result.code)) != -5 &&
               legacyResourceIdRemap(&menu->request.result.code) != 0xc8813890u) {
        aocMenuChangeStep(menu, nextStep);
    } else {
        AocMenuRequest parameters = menu->request;
        aocMenuShowRequest(menu, &parameters);
    }
}
}
