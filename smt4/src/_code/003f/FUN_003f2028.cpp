#include "nn/os/CriticalSection.h"
#include "sys/AppletSleepModule.h"

struct AppletSleepModuleCounters {
    AppletSleepModuleCounters(u32 first, u32 second) : first(first), second(second) {}
    u32 first;
    u32 second;
};
typedef char AppletSleepModuleCountersSizeCheck[sizeof(AppletSleepModuleCounters) == 8 ? 1 : -1];

AppletSleepModuleState g_appletSleepModuleState(-1);
AppletSleepModuleCounters g_appletSleepModuleCounters(0, 0);
nn::os::CriticalSection g_appletSleepCriticalSection;
