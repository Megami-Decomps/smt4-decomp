#include "common.h"
#include "battle/BtlEffectGlobal.h"

extern "C" {

void state339CFinish(void);


void stateFinishIfPresent(void)
{
    if (g_btlAux != NULL) {
        state339CFinish();
    }
}

} /* extern "C" */
