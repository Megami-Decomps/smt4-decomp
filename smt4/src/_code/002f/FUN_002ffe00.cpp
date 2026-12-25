#include "battle/BtlMainAccess.h"
#include "common.h"

extern "C" {

int scrSetResult(u32 result);
extern u32 scrGetArg(u32 index);

/* Result: (unit count + 1) modulo argument 0. */
u32 FUN_002ffe00(void)
{
    u32 divisor = scrGetArg(0);
    BtlMainState *btl = btlGetMainState();

    scrSetResult((btl->encounterControl.rounds + 1) % (int)divisor);
    return 1;
}

} /* extern "C" */
