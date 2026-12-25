#include "battle/BtlMainAccess.h"
#include "common.h"


extern "C" {
void scrSetResult(s32 result);
}

extern "C" s32 scrComm_Battle_GetSolidPressTurns(void)
{
    scrSetResult(btlGetMainState()->pressTurns.solid);
    return 1;
}
