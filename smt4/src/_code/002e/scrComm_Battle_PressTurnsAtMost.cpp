#include "battle/BtlMainAccess.h"
#include "common.h"

extern "C" {

int scrSetResult(int result);
extern int scrGetArg(u32 index);

/* Script command: whether at most argument 0 press turns are left. */
u32 scrComm_Battle_PressTurnsAtMost(void)
{
    int arg = scrGetArg(0);
    BtlMainState *btl = btlGetMainState();
    s16 first = btl->pressTurns.solid;
    int larger;

    btl = btlGetMainState();
    larger = first;
    if (first < btl->pressTurns.total) {
        larger = btl->pressTurns.total;
    }
    scrSetResult(larger <= arg);
    return 1;
}

} /* extern "C" */
