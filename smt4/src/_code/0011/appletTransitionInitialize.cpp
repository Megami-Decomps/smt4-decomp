#include "sys/AppletSleepModule.h"

extern "C" {

extern AppletSleepModuleState g_appletSleepModuleState;
void FUN_00129de4(void);
void FUN_0012a730(u32 first, u32 second);

/* Registers the transition callback and clears the handlers. */
void appletTransitionInitialize(void)
{
    FUN_0012a730(reinterpret_cast<u32>(FUN_00129de4), 0);
    g_appletSleepModuleState.handlers[0] = 0;
    g_appletSleepModuleState.handlerArguments[0] = 0;
    g_appletSleepModuleState.handlers[1] = 0;
    g_appletSleepModuleState.handlerArguments[1] = 0;
    g_appletSleepModuleState.handlers[2] = 0;
    g_appletSleepModuleState.handlerArguments[2] = 0;
    g_appletSleepModuleState.handlers[3] = 0;
    g_appletSleepModuleState.handlerArguments[3] = 0;
    g_appletSleepModuleState.handlers[4] = 0;
    g_appletSleepModuleState.handlerArguments[4] = 0;
    g_appletSleepModuleState.handlers[5] = 0;
    g_appletSleepModuleState.handlerArguments[5] = 0;
    g_appletSleepModuleState.handlers[6] = 0;
    g_appletSleepModuleState.handlerArguments[6] = 0;
    g_appletSleepModuleState.handlers[7] = 0;
    g_appletSleepModuleState.handlerArguments[7] = 0;
    g_appletSleepModuleState.handlers[8] = 0;
    g_appletSleepModuleState.handlerArguments[8] = 0;
    g_appletSleepModuleState.handlers[9] = 0;
    g_appletSleepModuleState.handlerArguments[9] = 0;
    g_appletSleepModuleState.handlers[10] = 0;
    g_appletSleepModuleState.handlerArguments[10] = 0;
    g_appletSleepModuleState.handlers[11] = 0;
    g_appletSleepModuleState.handlerArguments[11] = 0;
    g_appletSleepModuleState.handlers[12] = 0;
    g_appletSleepModuleState.handlerArguments[12] = 0;
    g_appletSleepModuleState.handlers[15] = 0;
    g_appletSleepModuleState.handlerArguments[15] = 0;
}

} /* extern "C" */
