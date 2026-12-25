#include "common.h"

extern "C" {

s32 flagValueRead(s32 value);
s32 scrGetArg(s32 index);
void scrSetResult(s32 result);

/* Script command: reports flagValueRead of the first argument. */
u32 scrComm_Item_GetCount(void)
{
    scrSetResult(flagValueRead(scrGetArg(0)));
    return 1;
}

} /* extern "C" */
