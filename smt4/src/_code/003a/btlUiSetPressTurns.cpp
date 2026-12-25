#include "battle/BtlUiGlobal.h"
#include "code/Code003a_Smt4.h"

extern "C" {

/* Adds press-turn icons, and blinking ones, at once. */
void btlUiSetPressTurns(BtlUi *, s8 iconChange, s8 blinkingChange)
{
    spriteRowListRefreshMarks(&g_btlUi.ui->objA, iconChange, blinkingChange);
}

} /* extern "C" */
