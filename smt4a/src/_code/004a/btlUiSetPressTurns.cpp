#include "battle/BtlUiGlobal.h"
#include "battle/BtlStatusPanelA.h"

extern "C" {

/* Adds press-turn icons, and blinking ones, at once. */
void btlUiSetPressTurns(void *unused, s8 iconChange, s8 blinkingChange)
{
    statusPanelAnimateRowChange((StatusPanel *)&g_btlUi.ui->objA, iconChange, blinkingChange);
}

} /* extern "C" */
