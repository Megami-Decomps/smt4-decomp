#include "common.h"

extern "C" {

extern u8 g_appletSleepModuleState;
void nn_applet_CTR_detail_SleepIfShellClosed(void);

/* Sets the flag at 0x5891F4 and, when `sleepIfClosed` is set, sleeps if the shell is closed. */
void sleepAllow(s32 sleepIfClosed)
{
    g_appletSleepModuleState = 1;
    if (sleepIfClosed != 0) {
        nn_applet_CTR_detail_SleepIfShellClosed();
        return;
    }
}

} /* extern "C" */
