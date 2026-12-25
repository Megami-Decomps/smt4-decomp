#include "common.h"

extern "C" {

extern s8 g_appletSleepModuleState;

/* Returns the signed byte at 0x5891F4. */
s32 FUN_0018b63c(void)
{
    return g_appletSleepModuleState;
}

} /* extern "C" */
