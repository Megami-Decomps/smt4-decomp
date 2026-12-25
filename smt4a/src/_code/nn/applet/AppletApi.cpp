/* nn::applet's API file (Apocalypse): the sleep flag, the hooks and the application's handlers. FUN_00170494,
 * FUN_00170f68, FUN_001a2a6c and FUN_001a2e74 use its variables too and are not rewritten yet. */
#include "nn/applet/DisplayCapture.h"
#include "nn/applet/AppletRequests.h"
#include "nn/applet/SleepQuery.h"
#include "nn/os/CriticalSection.h"
#include "nn/fnd/TimeSpan.h"
#include "shard/W6_W6Match1_CriticalSection.h"
#include "sys/AppletSleepModule.h"

extern "C" {
void FUN_00170494(void);
void FUN_001713c8(u32 first, u32 second);
s32 FUN_0015a430(void);
void FUN_0015a440(s32 value);
s32 FUN_0015a318(void);
s32 FUN_0015a3c0(void);
void FUN_0017145c(s32 first, s32 second);
void FUN_00147384(u32 first, u32 second, u32 reason);
void FUN_001476ec(u32 applet, u32 first, u32 second, u32 reason);
s32 FUN_00147990(u32 applet);
s32 FUN_00170f68(u32 first, u32 second, u32 third, u32 fourth, u32 fifth, nn::fnd::TimeSpan timeout);
void FUN_0018b64c(void);
extern u32 g_appletCloseReason;
extern const nn::fnd::TimeSpan DAT_005891c8; /* the infinite waiting time */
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
/* The capture request embeds the two screen records at +8; the next global is the applet lock. */
nn::applet::DisplayCaptureRequest g_appletDisplayCaptureRequest;
nn::os::CriticalSection g_appletSleepCallbackCriticalSection;

extern "C" {

/* Registers the transition callback and clears the handlers. */
void appletTransitionInitialize(void)
{
    FUN_001713c8(reinterpret_cast<u32>(FUN_00170494), 0);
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
    ScopedCriticalLock lock(reinterpret_cast<CriticalSection *>(&g_appletSleepCallbackCriticalSection));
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
s32 FUN_0018b63c(void)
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
void FUN_00147314(u32 handler, u32 argument)
{
    g_appletHandler8 = handler;
    g_appletArgument8 = argument;
}

/* Sets handler 5 and its argument. */
void FUN_00147328(u32 handler, u32 argument)
{
    g_appletHandler5 = handler;
    g_appletArgument5 = argument;
}

/* Sets handler 2 and its argument. */
void FUN_0043ca90(u32 handler, u32 argument)
{
    g_appletHandler2 = handler;
    g_appletArgument2 = argument;
}

/* Calls the two handlers of an applet's closing. */
void FUN_00170414(u32 finalize)
{
    if (finalize != 0) {
        FUN_0018b64c();
    }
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
    FUN_00147384(buffer, size, g_appletCloseReason);
}

static inline void appletJumpToApplet(u32 applet, u32 buffer, u32 size)
{
    FUN_001476ec(applet, buffer, size, g_appletCloseReason);
}


/* Leaves for the HOME menu, or for the applet that is waiting. */
static inline void appletLeave()
{
    u32 home;
    u32 waiting;
    FUN_0017145c(0, 0);
    if (g_appletHandler11 != 0) {
        reinterpret_cast<AppletHandler>(g_appletHandler11)(g_appletArgument11);
    }
    nn_applet_CTR_detail_GetAppletManInfo(2, 0, &waiting, &home, 0);
    if (waiting == 0 || waiting == home) {
        nn_applet_CTR_detail_PrepareToJumpToHomeMenu();
        appletJumpToHomeMenu(0, 0);
    } else {
        FUN_00147990(waiting);
        appletJumpToApplet(waiting, 0, 0);
    }
}
extern "C" {
/* NON_MATCHING: 11 lines: when the list is empty retail stores the NULL into hook->prev, which the build knows it
 * already holds. */
/* Adds `hook` to the hook list, behind those of the same priority, unless it is on it already. */
void FUN_0017094c(AppletSleepHook *hook)
{
    ScopedCriticalLock lock(static_cast<void *>(&g_appletSleepCallbackCriticalSection));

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
void FUN_0013b7e0(void)
{
    s8 allowed = g_appletSleepAllowed;
    if (allowed) {
        sleepQueryAnswer(1);
    }
    if (FUN_0015a430() || FUN_0015a3c0()) {
        FUN_0015a440(0);
        if (FUN_0015a318() == 0 || FUN_0015a318() == 2) {
            FUN_0017145c(0, 0);
            if (g_appletHandler11 != 0) {
                reinterpret_cast<AppletHandler>(g_appletHandler11)(g_appletArgument11);
            }
        }
        nn_applet_CTR_detail_PrepareToJumpToHomeMenu();
        appletJumpToHomeMenu(0, 0);
    }
    FUN_00170f68(0, 0, 0, 0, 0, DAT_005891c8);
    if (allowed) {
        sleepAllow(1);
    }
}

/* Leaves the application, with sleep off meanwhile, and waits for its turn. */
void FUN_0013b8f8(void)
{
    s8 allowed = g_appletSleepAllowed;
    if (allowed) {
        sleepQueryAnswer(1);
    }
    appletLeave();
    FUN_00170f68(0, 0, 0, 0, 0, DAT_005891c8);
    if (allowed) {
        sleepAllow(1);
    }
}

} /* extern "C" */
