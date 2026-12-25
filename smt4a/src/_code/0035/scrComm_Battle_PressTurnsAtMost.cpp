#include "battle/BtlMainAccess.h"
#include "shard/Shard0035.h"

extern "C" {

extern s32 scrGetArg(s32 index);
extern void scrSetResult(s32 value);

/* Script command: whether at most argument 0 press turns are left. */
u32 scrComm_Battle_PressTurnsAtMost(void)
{
    s32 limit = scrGetArg(0);
    s16 first = reinterpret_cast<BtlStateB *>(btlGetMainState())->unk4C70;
    s32 larger = first;
    BtlStateB *state = reinterpret_cast<BtlStateB *>(btlGetMainState());

    if (larger < state->unk4C72) {
        larger = state->unk4C72;
    }
    scrSetResult(larger <= limit);
    return 1;
}

} /* extern "C" */
