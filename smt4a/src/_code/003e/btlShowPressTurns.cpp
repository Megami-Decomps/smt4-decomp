/* NON_MATCHING: Retail ldr r3, [pc, #140] differs from recovered ldr r0, [pc, #132]. */
#include "battle/BtlTurns.h"
#include "battle/BtlUiGlobal.h"

/* The row of press-turn icons as the UI shows it. */
struct PressTurnRowView {
    /* 0x0000 */ u8 unk0000[0x2450];
    /* 0x2450 */ s16 icons;
    /* 0x2452 */ s16 blinking;
};

extern "C" {

/* Makes the icons follow the press turns. */
void btlShowPressTurns(BtlMainStateA *battle, s32 mode)
{
    s16 icons = battle->pressTurns.solid;
    s16 blinking = (s16)(battle->pressTurns.total - icons);
    if (blinking > 0)
        icons = (s16)(icons + blinking);
    const PressTurnRowView *row = (const PressTurnRowView *)g_btlUiBlock;
    s16 iconChange = (s16)(icons - row->icons);
    s16 blinkingChange = (s16)(blinking - row->blinking);
    switch (mode) {
    case 0:
        btlUiChangePressTurns(g_btlUiBlock, (s8)iconChange, (s8)blinkingChange);
        break;
    case 1:
        btlUiSetPressTurns(g_btlUiBlock, (s8)iconChange, (s8)blinkingChange);
        break;
    }
    battle->pressTurns.shownSolid = battle->pressTurns.solid;
    battle->pressTurns.shownTotal = battle->pressTurns.total;
}

} /* extern "C" */
