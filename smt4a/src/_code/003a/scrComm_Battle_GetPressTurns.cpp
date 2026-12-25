#include "battle/BtlMainAccess.h"
#include "shard/Shard003A.h"

extern "C" {

extern void scrSetResult(s32 value);

/* Script command: the press turns left, blinking or not. */
u32 scrComm_Battle_GetPressTurns(void)
{
    scrSetResult(reinterpret_cast<BtlStateB *>(btlGetMainState())->unk4C72);
    return 1;
}

} /* extern "C" */
