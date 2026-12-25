#include "common.h"
#include "code/Code0024.h"
#include "battle/btlEditor.h"
#include "battle/BtlGlobals.h"
#include "battle/BtlUiGlobal.h"

extern "C" {

typedef struct BtlTask {
    /* 0x00 */ u32 state;
    /* 0x04 */ u32 flags;
    /* 0x08 */ u8 unk08[0xC];
    /* 0x14 */ u32 job;
    /* 0x18 */ u8 unk18[0x10];
    /* 0x28 */ s32 frames;
} BtlTask;

#define BTL_FLAG_ACTIVE 0x100000
#define BTL_FLAG_UI     0x20000000

extern u32 g_btlAux; // declcheck: local (kept as drafted until this unit is rewritten)

extern s32 scrRunOpcodesStub(u32 job);
extern s32 FUN_00256940(BtlCamera *main, BtlMainState *state, s32 arg);
extern void btlReflectQueueKind34(s32 a, s32 b);
extern void battleSelectButtonHelpPreset(s32 a);

extern void battleResetCounterAndFlag(u32 arg);

/* Per-frame update of a battle task: announces itself once, and when its job reports state 2 shuts
 * the battle flags down. Counts its frames up to 0xFFFF. Always returns 0. */
s32 FUN_003c7760(BtlTask *task, BtlMainState *state)
{
    if ((state->battleMask & BTL_FLAG_ACTIVE) != 0 && (task->flags & 1) == 0) {
        if (g_btlMain->unk760 >= 0 && FUN_00256940(g_btlMain, state, 1) != 0) {
            btlReflectQueueKind34(0, 0);
        }
        FUN_00256898(1, 0);
        task->flags |= 1;
    }
    if (scrRunOpcodesStub(task->job) == 2) {
        if ((state->battleMask & BTL_FLAG_ACTIVE) != 0) {
            battleSelectButtonHelpPreset(0);
            if ((state->battleMask & BTL_FLAG_UI) != 0) {
                btlUiObjCSetActive(g_btlUiBlock, 0);
                state->battleMask &= ~BTL_FLAG_UI;
            }
        }
        task->state = 0;
        state->battleMask &= ~BTL_FLAG_ACTIVE;
        battleResetCounterAndFlag(g_btlAux);
    }
    if (task->frames < 0xFFFF) {
        task->frames++;
    }
    return 0;
}

} /* extern "C" */
