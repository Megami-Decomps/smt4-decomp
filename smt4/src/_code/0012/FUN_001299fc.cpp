/* NON_MATCHING: 49 lines, as its twin smt4a FUN_00170054: retail keeps the module name in r6 across libc_strlen (one
 * more instruction) and stores the 0 and -1 of words 4 and 8 from r2/r1 (no stm); the build reloads the name and pairs them. */
#include "ui/UiSpriteApi.h"
#include "common.h"
#include "shard/W9_W9Match8_WorkRecords.h"
#include "code/Code002c_Result.h"
#include "gfx/NngxCommandDefaults.h"

extern "C" {
extern NngxInitializationPrefixIV g_nngxState;
extern u32 g_nngxGpu;
extern u32 g_nngxCriticalSection;
extern u32 g_nngxCommandState1;
extern NngxCommandPrefixIV DAT_00431c40;

void nn_os_CriticalSection_Enter(u32 *criticalSection);
void nn_os_CriticalSection_Leave(u32 *criticalSection);
void FUN_0013b218(NngxCommandPrefixIV *commandState);
u32 libc_strlen(const char *text);
void srvGetServiceHandle(u32 *destination, const char *source,
                            u32 length, s32 flags);
u32 nn_gxlow_CTR_Gpu_AcquireRight(u32 *gpu, u32 processHandle, s32 mode);

void FUN_001299fc(void)
{
    nn_os_CriticalSection_Enter(&g_nngxCriticalSection);
    if (g_nngxState.initialized != 0) {
        nn_os_CriticalSection_Leave(&g_nngxCriticalSection);
        return;
    }

    g_nngxState.initialized = 1;
    if (g_nngxState.configurationInitialized == 0) {
        srvInitialize();
        g_nngxState.configurationInitialized = 1;
    }
    srvGetServiceHandle(&g_nngxCommandState1, g_nngxState.configuration,
                           libc_strlen(g_nngxState.configuration), 0);
    g_nngxState.acquiredGpu = g_nngxState.configuredGpu;
    nn_gxlow_CTR_Gpu_AcquireRight(&g_nngxGpu, g_nngxDefaultCommandState.process,
                                 g_nngxState.acquireMode);

    DAT_00431c40.word00 = 0;
    DAT_00431c40.word08 = 0xffffffffU;
    DAT_00431c40.word04 = 0;
    DAT_00431c40.word2c = 0;
    DAT_00431c40.word30 = 0;
    DAT_00431c40.word34 = 0;
    DAT_00431c40.word38 = 0;
    DAT_00431c40.word3c = 0;
    DAT_00431c40.word40 = 0;
    DAT_00431c40.word44 = 0;
    DAT_00431c40.byte48 = 0;
    DAT_00431c40.word4c = 0;
    DAT_00431c40.byte50 = 0;
    DAT_00431c40.word58 = 0;
    DAT_00431c40.word5c = 0;
    DAT_00431c40.word64 = 0;
    DAT_00431c40.word68 = 0;
    DAT_00431c40.word6c = 0;
    DAT_00431c40.byte70 = 1;
    g_nngxState.commandState = &DAT_00431c40;
    FUN_0013b218(&DAT_00431c40);
    nn_os_CriticalSection_Leave(&g_nngxCriticalSection);
}
}
