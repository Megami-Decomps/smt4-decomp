#include "common.h"
#include "script/ScriptArgs.h"

extern "C" {

s32 flagValueRead(s32 value);

/* Script command: reports flagValueRead of the first argument. */
u32 scrComm_Item_GetCount(void)
{
    scrSetResult(flagValueRead(scrGetArg(0)));
    return 1;
}

} /* extern "C" */
