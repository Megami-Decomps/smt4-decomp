/* The SDK's "ac:u" (automatic connection) client module: the reference-counted service session and the applet
 * helpers that restore it. The names are ours. */
#include "nn/Result.h"
#include "nn/os/CriticalSection.h"
#include "nn/os/WaitTimeSpans.h"
#include "shard/W6_W6Match1_CriticalSection.h"
#include "shard/W6_W6Match7_SoundInit.h"
#include "code/Code0010_Smt4.h"

/* The file's own two words: the applet helpers opened the session; the number of open references to it. */
static s8 g_acInitialized = 0;
static u32 g_acReferences = 0;
nn::os::CriticalSection g_acCriticalSection;

extern "C" {

extern const char DAT_00407e1a[]; /* "ac:u" */
extern u8 DAT_004655f8[];         /* the session's handle */

u32 srvInitialize(); // declcheck: local (the shared declaration does not compile here or changes this unit)
u32 libc_strlen(const char *text);
u32 srvGetServiceHandle(void *archive, const char *name, u32 length, u32 flags); // declcheck: local (the shared declaration does not compile here or changes this unit)
void FUN_00351db0(u32 index, s8 *status);
s32 FUN_00351ef0(u32 request, u8 *reply);
s32 FUN_00351e54(u32 handle, u32 buffer, u32 value);
s32 FUN_00351dfc(u32 buffer, u32 size);
s32 FUN_00352008(u32 inputAddress, u32 outputAddress, u8 firstFlag, u8 secondFlag);
s32 ipcServiceSessionAcquire();
void ipcServiceSessionRelease();
s32 FUN_0035adf0(u32 mode);
int FUN_0035ae34(void);
int FUN_00351eb4(void);
int cecServiceSendRequest7(void);

/* Takes a reference to the service session, connecting to "ac:u" for the first one. */
nn::Result FUN_00106c28()
{
    ScopedCriticalLock lock(static_cast<void *>(&g_acCriticalSection));
    if (FUN_0010f50c()) {
        return 0xd8a09ff9;
    }
    bool mounted;
    {
        ScopedCriticalLock referenceLock(static_cast<void *>(&g_acCriticalSection));
        mounted = g_acReferences != 0;
    }
    if (mounted) {
        ++g_acReferences;
        return 0x00209ff9;
    }
    u32 result = srvInitialize();
    if (nnResultIsFailure(result)) {
        return result;
    }
    result = srvGetServiceHandle(DAT_004655f8, DAT_00407e1a, libc_strlen(DAT_00407e1a), 0);
    if (nnResultIsFailure(result)) {
        return result;
    }
    ++g_acReferences;
    FUN_0010f548(0x040201c8);
    return 0;
}

/* Queries byte status after checking synchronized activity or the fallback service state. */
s32 FUN_0023793c()
{
    bool active;
    {
        ScopedCriticalLock lock(static_cast<void *>(&g_acCriticalSection));
        active = g_acReferences != 0;
    }
    if (!active && FUN_0010f50c() == 0) {
        return 0;
    }
    s8 status = 0;
    FUN_00351db0(0, &status);
    return status;
}

void FUN_00351c58(void)
{
    if (g_acInitialized != 0) {
        FUN_0035ae34();
        g_acInitialized = 0;
        ipcServiceSessionRelease();
    }
    FUN_00351eb4();
}

void resetFlag5891A4And65f8(void)
{
    if (g_acInitialized != 0) {
        FUN_0035ae34();
        g_acInitialized = 0;
        ipcServiceSessionRelease();
    }
    cecServiceSendRequest7();
}

} /* extern "C" */

static __inline s32 sessionEnsureInitialized()
{
    s32 result;
    if (g_acInitialized == 0) {
        result = ipcServiceSessionAcquire();
        if (nnResultIsFailure(result))
            return result;
        result = FUN_0035adf0(1);
        if (nnResultIsFailure(result))
            ipcServiceSessionRelease();
        else
            g_acInitialized = 1;
    } else {
        result = 0;
    }
    return result;
}

/* NON_MATCHING: same source as its smt4a twin FUN_00426344 (the initialisation block out of line like retail); remaining: retail keeps the id in r5 and the value pointer in r6 (the build swaps them), predicates the FUN_00351e54 argument moves and sets the helper's zero result before the flag test. */
/* Prepare a session and apply the caller's value after initialization succeeds. */
extern "C" s32 FUN_00351ce8(u32 id, const u32 *value)
{
    u8 ready;
    s32 result = FUN_00351ef0(id, &ready);
    if (nnResultIsFailure(result))
        return result;
    if (!ready) {
        result = sessionEnsureInitialized();
        if (nnResultIsFailure(result))
            return result;
        FUN_00352008(id, id, 0, 0);
    } else {
        FUN_00351e54(id, id, 0x40);
    }
    result = FUN_00351dfc(id, *value);
    return result;
}
