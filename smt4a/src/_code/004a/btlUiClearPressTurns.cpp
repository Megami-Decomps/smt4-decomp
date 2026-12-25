#include "battle/BtlUiGlobal.h"

extern "C" {

void selectionSlotsClear(BtlUiObjAA *obj);


void btlUiClearPressTurns(void)
{
    selectionSlotsClear(&g_btlUi.ui->objA);
}

} /* extern "C" */
