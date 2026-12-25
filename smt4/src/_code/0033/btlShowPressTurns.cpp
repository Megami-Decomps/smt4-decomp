/* NON_MATCHING: global loads move later and signed halfword loads fold to unsigned before narrowing. */
#include "battle/BtlTurns.h"
#include "battle/BtlUiGlobal.h"
#include "code/Code003a_Smt4.h"

/* The row of press-turn icons as the UI shows it. */
struct PressTurnRowView {
    /* 0x0000 */ u8 unk0000[0x2194];
    /* 0x2194 */ s16 icons;
    /* 0x2196 */ s16 blinking;
};

extern "C" {

/* Makes the icons follow the press turns. */
void btlShowPressTurns(BtlMainState *battle, s32 mode)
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
