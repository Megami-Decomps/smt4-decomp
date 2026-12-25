/* nn::applet's API file (SMT IV): the sleep flag, the hooks and the application's handlers. Its variables are one
 * .data section in retail; FUN_00129de4, FUN_00147fd0, FUN_0014fde4, FUN_002c0d50 and FUN_0011d58c use them too and
 * are not rewritten yet. */
#include "nn/applet/SleepModule.h"
#include "nn/applet/SleepQuery.h"
#include "nn/os/CriticalSection.h"
#include "nn/os/WaitTimeSpans.h"
#include "shard/W6_W6Match1_CriticalSection.h"
#include "sys/AppletSleepModule.h"

extern "C" {
void FUN_00129de4(void);
void FUN_0012a730(u32 first, u32 second);
void nn_applet_CTR_detail_SleepIfShellClosed(void);
s32 FUN_0011d2b0(void);
void FUN_0011d2c0(s32 value);
s32 FUN_002c12bc(void);
s32 FUN_002c12d0(void);
void FUN_002c1148(s32 first, s32 second);
void FUN_00110180(u32 first, u32 second, u32 reason);
void FUN_001104b0(u32 applet, u32 first, u32 second, u32 reason);
s32 FUN_0011072c(u32 applet);
s32 nn_applet_CTR_detail_GetAppletManInfo(s32 position, u32 *first, u32 *second, u32 *third, u32 *fourth);
u32 nn_applet_CTR_detail_PrepareToJumpToHomeMenu(void);
s32 FUN_002c0d50(u32 first, u32 second, u32 third, u32 fourth, u32 fifth, nn::fnd::TimeSpan timeout);
u32 FUN_0014ff04(u32 applet, u32 second, u32 third, s8 *fourth, s8 *fifth, u32 sixth);
void threadSleepDuration(nn::fnd::TimeSpan duration);
extern u32 g_appletCloseReason;
}

typedef void (*AppletHandler)(u32 argument);

static s8 g_appletSleepAllowed = 0;
static AppletSleepHook *g_appletFirstHook = NULL;
static AppletSleepHook *g_appletLastHook = NULL;
/* One handler and its argument per event of the applet manager. */
static u32 g_appletHandler0 = 0;
static u32 g_appletHandler1 = 0;
static u32 g_appletHandler2 = 0;
static u32 g_appletHandler3 = 0;
static u32 g_appletHandler4 = 0;
static u32 g_appletHandler5 = 0;
static u32 g_appletHandler6 = 0;
static u32 g_appletHandler7 = 0;
static u32 g_appletHandler8 = 0;
static u32 g_appletHandler9 = 0;
static u32 g_appletHandler10 = 0;
static u32 g_appletHandler11 = 0;
static u32 g_appletHandler12 = 0;
static u32 g_appletHandler13 = 0;
static u32 g_appletHandler14 = 0;
static u32 g_appletHandler15 = 0;
static u32 g_appletArgument0 = 0;
static u32 g_appletArgument1 = 0;
static u32 g_appletArgument2 = 0;
static u32 g_appletArgument3 = 0;
static u32 g_appletArgument4 = 0;
static u32 g_appletArgument5 = 0;
static u32 g_appletArgument6 = 0;
static u32 g_appletArgument7 = 0;
static u32 g_appletArgument8 = 0;
static u32 g_appletArgument9 = 0;
static u32 g_appletArgument10 = 0;
static u32 g_appletArgument11 = 0;
static u32 g_appletArgument12 = 0;
static u32 g_appletArgument13 = 0;
static u32 g_appletArgument14 = 0;
static u32 g_appletArgument15 = 0;
nn::os::CriticalSection g_appletSleepCriticalSection;

extern "C" {

/* Registers the transition callback and clears the handlers. */
void appletTransitionInitialize(void)
{
    FUN_0012a730(reinterpret_cast<u32>(FUN_00129de4), 0);
    g_appletHandler0 = 0;
    g_appletArgument0 = 0;
    g_appletHandler1 = 0;
    g_appletArgument1 = 0;
    g_appletHandler2 = 0;
    g_appletArgument2 = 0;
    g_appletHandler3 = 0;
    g_appletArgument3 = 0;
    g_appletHandler4 = 0;
    g_appletArgument4 = 0;
    g_appletHandler5 = 0;
    g_appletArgument5 = 0;
    g_appletHandler6 = 0;
    g_appletArgument6 = 0;
    g_appletHandler7 = 0;
    g_appletArgument7 = 0;
    g_appletHandler8 = 0;
    g_appletArgument8 = 0;
    g_appletHandler9 = 0;
    g_appletArgument9 = 0;
    g_appletHandler10 = 0;
    g_appletArgument10 = 0;
    g_appletHandler11 = 0;
    g_appletArgument11 = 0;
    g_appletHandler12 = 0;
    g_appletArgument12 = 0;
    g_appletHandler15 = 0;
    g_appletArgument15 = 0;
}

/* Unlinks `hook` from the module's hook list, if it is on it. */
void appletSleepHookRemove(AppletSleepHook *hook)
{
    ScopedCriticalLock lock(reinterpret_cast<CriticalSection *>(&g_appletSleepCriticalSection));
    for (AppletSleepHook *node = g_appletFirstHook; node != NULL; node = node->next) {
        if (node == hook) {
            AppletSleepHook *prev = node->prev;
            AppletSleepHook *next = node->next;
            if (prev == NULL)
                g_appletFirstHook = next;
            else
                prev->next = next;
            if (next == NULL)
                g_appletLastHook = prev;
            else
                next->prev = prev;
            node->prev = NULL;
            node->next = NULL;
            return;
        }
    }
}

/* Whether sleep is allowed. */
s32 FUN_002bb0d0(void)
{
    return g_appletSleepAllowed;
}

/* Allows sleep; when asked to, sleeps now if the shell is closed. */
void sleepAllow(int sleep)
{
    g_appletSleepAllowed = 1;
    if (sleep != 0) {
        nn_applet_CTR_detail_SleepIfShellClosed();
        return;
    }
}

/* Clears the sleep-pending flag; when asked to, rejects the pending sleep query. */
void sleepQueryAnswer(s32 answer)
{
    g_appletSleepAllowed = 0;
    if (answer != 0) {
        appletReplySleepQuery(SLEEP_QUERY_REPLY_REJECT);
    }
}

/* Sets handler 8 and its argument. */
void FUN_00110110(u32 handler, u32 argument)
{
    g_appletHandler8 = handler;
    g_appletArgument8 = argument;
}

/* Sets handler 5 and its argument. */
void FUN_00110124(u32 handler, u32 argument)
{
    g_appletHandler5 = handler;
    g_appletArgument5 = argument;
}

/* Sets handler 2 and its argument. */
void FUN_003618b8(u32 handler, u32 argument)
{
    g_appletHandler2 = handler;
    g_appletArgument2 = argument;
}

/* Calls the two handlers of an applet's closing. */
void nn_applet_CTR_CloseAppletHook(void)
{
    if (g_appletHandler13 != 0) {
        reinterpret_cast<AppletHandler>(g_appletHandler13)(g_appletArgument13);
    }
    if (g_appletHandler14 != 0) {
        reinterpret_cast<AppletHandler>(g_appletHandler14)(g_appletArgument14);
    }
}

} /* extern "C" */
/* The library's requests without a handle: they pass the module's own (every caller of the full form does). */
static inline void appletJumpToHomeMenu(u32 buffer, u32 size)
{
    FUN_00110180(buffer, size, g_appletCloseReason);
}

static inline void appletJumpToApplet(u32 applet, u32 buffer, u32 size)
{
    FUN_001104b0(applet, buffer, size, g_appletCloseReason);
}

/* Nonzero once the applet is registered and ready. */
static inline u32 appletIsReady(u32 applet)
{
    s8 registered;
    s8 ready;
    return FUN_0014ff04(applet, 0, 0, &registered, &ready, 0) & registered & ready;
}

/* Leaves for the HOME menu, or for the applet that is waiting. */
static inline void appletLeave()
{
    u32 home;
    u32 waiting;
    FUN_002c1148(0, 0);
    if (g_appletHandler11 != 0) {
        reinterpret_cast<AppletHandler>(g_appletHandler11)(g_appletArgument11);
    }
    nn_applet_CTR_detail_GetAppletManInfo(2, 0, &waiting, &home, 0);
    if (waiting == 0 || waiting == home) {
        nn_applet_CTR_detail_PrepareToJumpToHomeMenu();
        appletJumpToHomeMenu(0, 0);
    } else {
        FUN_0011072c(waiting);
        appletJumpToApplet(waiting, 0, 0);
    }
}
extern "C" {
/* Waits until the applet is registered and ready, with sleep off meanwhile. */
void FUN_002a7d9c(u32 applet)
{
    s8 allowed = g_appletSleepAllowed;
    if (allowed) {
        sleepQueryAnswer(1);
    }
    while (!(appletIsReady(applet))) {
        threadSleepDuration(nn::fnd::TimeSpan::FromMilliSeconds(10));
    }
    if (allowed) {
        sleepAllow(1);
    }
}

/* NON_MATCHING: 11 lines: when the list is empty retail stores the NULL into hook->prev, which the build knows it
 * already holds. */
/* Adds `hook` to the hook list, behind those of the same priority, unless it is on it already. */
void FUN_0012a294(AppletSleepHook *hook)
{
    ScopedCriticalLock lock(static_cast<void *>(&g_appletSleepCriticalSection));

    if (hook->prev != NULL || hook->next != NULL || g_appletFirstHook == hook) {
        return;
    }
    if (g_appletFirstHook == NULL) {
        g_appletFirstHook = hook;
        g_appletLastHook = hook;
        hook->prev = NULL;
        return;
    }
    for (AppletSleepHook *node = g_appletFirstHook; node != NULL; node = node->next) {
        if (node->priority > hook->priority) {
            hook->prev = node->prev;
            hook->next = node;
            if (node->prev == NULL) {
                g_appletFirstHook = hook;
            } else {
                node->prev->next = hook;
            }
            node->prev = hook;
            return;
        }
    }
    g_appletLastHook->next = hook;
    hook->next = NULL;
    hook->prev = g_appletLastHook;
    g_appletLastHook = hook;
}

/* Goes to the HOME menu if the application was asked to, then waits for its turn. */
void FUN_00106e60(void)
{
    s8 allowed = g_appletSleepAllowed;
    if (allowed) {
        sleepQueryAnswer(1);
    }
    if (FUN_0011d2b0() || FUN_002c12d0()) {
        FUN_0011d2c0(0);
        if (FUN_002c12bc() == 0 || FUN_002c12bc() == 2) {
            FUN_002c1148(0, 0);
            if (g_appletHandler11 != 0) {
                reinterpret_cast<AppletHandler>(g_appletHandler11)(g_appletArgument11);
            }
        }
        nn_applet_CTR_detail_PrepareToJumpToHomeMenu();
        appletJumpToHomeMenu(0, 0);
    }
    FUN_002c0d50(0, 0, 0, 0, 0, WAIT_TIME_INFINITE);
    if (allowed) {
        sleepAllow(1);
    }
}

/* Leaves the application, with sleep off meanwhile, and waits for its turn. */
void FUN_00106f70(void)
{
    s8 allowed = g_appletSleepAllowed;
    if (allowed) {
        sleepQueryAnswer(1);
    }
    appletLeave();
    FUN_002c0d50(0, 0, 0, 0, 0, WAIT_TIME_INFINITE);
    if (allowed) {
        sleepAllow(1);
    }
}

} /* extern "C" */
