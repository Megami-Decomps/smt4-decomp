#include "common.h"

extern "C" {

s32 scrGetArg(u32 index);
void scrSetResult(s32 result);
s32 randomBetween(u32 first, s32 second);

/* Script command: returns randomBetween(0, argument). */
u32 FUN_00205c54(void)
{
    scrSetResult(randomBetween(0, scrGetArg(0)));
    return 1;
}

} /* extern "C" */
