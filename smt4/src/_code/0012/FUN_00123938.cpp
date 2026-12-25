/* NON_MATCHING: registers only (as smt4a FUN_00161a14): retail keeps the context base in r4 and the start tick in
 * r5:r6 (armcc: r6, r4:r5). The same source is identical under -O3 -Otime --fpu=softvfp, which the unit's config does
 * not set. */
#include "common.h"
#include "AsdSDK/Source/Gfx/AsdGfxContext.h"

extern "C" {

s64 FUN_0012419c(void);
void FUN_00129b00(void);

/* Waits (yielding) while the context's waiting flag is set; when a timeout is set and runs out,
 * runs the timeout callback and returns. */
void FUN_00123938(void)
{
    s64 start = 0;

    if (g_asdGfxContext.timeout != 0) {
        start = FUN_0012419c();
    }
    for (;;) {
        if (g_asdGfxContext.submitPending == 0) {
            return;
        }
        if (g_asdGfxContext.timeout != 0) {
            if (g_asdGfxContext.timeout < FUN_0012419c() - start) {
                if (g_asdGfxContext.onTimeout != NULL) {
                    g_asdGfxContext.onTimeout();
                }
                return;
            }
        }
        FUN_00129b00();
    }
}

} /* extern "C" */
