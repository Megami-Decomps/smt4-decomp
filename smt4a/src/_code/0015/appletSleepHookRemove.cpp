/* NON_MATCHING: retail walks the list with the node in r1 and the links in r0/r2; armcc keeps the node in r0. */
#include "sys/AppletSleepModule.h"
#include "shard/W6_W6Match1_CriticalSection.h"

extern "C" {

extern AppletSleepModuleState g_appletSleepModuleState;
extern CriticalSection g_appletSleepCallbackCriticalSection;

/* Unlinks `hook` from the module's hook list, if it is on it. */
void appletSleepHookRemove(AppletSleepHook *hook)
{
    ScopedCriticalLock lock(&g_appletSleepCallbackCriticalSection);
    for (AppletSleepHook *node = g_appletSleepModuleState.firstHook; node != NULL; node = node->next) {
        if (node == hook) {
            AppletSleepHook *prev = node->prev;
            AppletSleepHook *next = node->next;
            if (prev == NULL)
                g_appletSleepModuleState.firstHook = next;
            else
                prev->next = next;
            if (next == NULL)
                g_appletSleepModuleState.lastHook = prev;
            else
                next->prev = prev;
            node->prev = NULL;
            node->next = NULL;
            return;
        }
    }
}

} /* extern "C" */
