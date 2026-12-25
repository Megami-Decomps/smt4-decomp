#include "battle/BtlUiGlobal.h"

extern "C" {

void spriteRowListClose(BtlUiObjA *obj);


void btlUiEndTurn(BtlUi *) /* every caller passes g_btlUiBlock; the body reads the global */
{
    BtlUi *ui = g_btlUi.ui;

    ui->panelState.state = 4;
    spriteRowListClose(&ui->objA);
}

} /* extern "C" */
