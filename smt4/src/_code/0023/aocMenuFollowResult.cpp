/* NON_MATCHING: 20 lines. Written on AocMenu as an else-if chain of whole step changes (retail's layout, the
 * request pair passed with one ldm, the AocMenuRequest copied whole); retail materialises the zero in r7 before the
 * first result test, so g_aocMain's address takes r8 (one more saved register, a 24-byte frame). */
#include "addon/aocMain.h"
#include "addon/AocHandleJob.h"
#include "classes/AocMenu.h"
#include "nn/Result.h"
#include "code/Code002b.h"

static inline s32 aocResultLevel(u32 result)
{
    s32 level = result >> 27;
    if (result & 0x80000000)
        level -= 32;
    return level;
}

extern "C" {
u32 legacyResourceIdRemap(WindowStatusResult *result);
s32 FUN_0038b420(AocMain *main, WindowStatusResult result);
u32 resourceResultMatchesKnownRanges(const u32 *result);
u32 resourceResultMatchesRemappedCodes(const u32 *result);
s32 queryResultFailureOnly(const u32 *object);

// Select the next menu step or dispatch recoverable addon errors.
void aocMenuFollowResult(AocMenu *menu, u32 unused, u32 nextStep)
{
    AocMain *main = g_aocMain;
    kernelThreadJoinAndClose(&main->thread);
    if (legacyResourceIdRemap(&menu->request.result) == 0xC9413891)
        return;
    FUN_0038b420(g_aocMain, menu->request.result);
    if (resourceResultMatchesKnownRanges(&menu->request.result.code)) {
        aocMenuChangeStep(menu, 4);
    } else if (resourceResultMatchesRemappedCodes(&menu->request.result.code) ||
               nnResultIsFailure(queryResultFailureOnly(&main->queryResult))) {
        aocMenuChangeStep(menu, 3);
    } else if (aocResultLevel(legacyResourceIdRemap(&menu->request.result)) != -4 &&
               aocResultLevel(legacyResourceIdRemap(&menu->request.result)) != -5 &&
               legacyResourceIdRemap(&menu->request.result) != 0xC8813890) {
        aocMenuChangeStep(menu, nextStep);
    } else {
        AocMenuRequest parameters = menu->request;
        aocMenuShowRequest(menu, &parameters);
    }
}
}
