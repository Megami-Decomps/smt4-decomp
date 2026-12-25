/* NON_MATCHING: retail is the loader's C++ constructor (this is recovered from the array constructor's and the
 * thread constructor FUN_0015f434's returns: `sub r0, r0, #12`, `sub r4, r0, #0x4510`). As an extern "C" function the
 * placement new keeps the loader in a register and tests the array address for NULL. Matching needs the two
 * constructors under their C++ names (a rename). */
#include <new>
#include "classes/Obj422224.h"
#include "addon/sys/aocThread.h"
#include "AsdSDK/Source/Sys/Kernel/AsdProcess.h"
#include "shard/W5_W5Match1_RecordKeys.h"
#include "sys/ResultReport.h"
#include "nn/Result.h"

/* The 0x4528-byte add-on file loader (g_aocDisplay): 96 queued requests and the thread that works them. */
struct AocFileLoader {
    /* 0x0000 */ u8 unk0000[0xC];
    /* 0x000C */ Obj422224 requests[0x60];
    /* 0x450C */ u8 unk450C;
    /* 0x450D */ u8 unk450D[3];
    /* 0x4510 */ AocThread thread;
    /* 0x4520 */ u32 semaphore;
    /* 0x4524 */ u32 process;
};
typedef char AocFileLoaderSizeCheck[sizeof(AocFileLoader) == 0x4528 ? 1 : -1];

extern "C" {
extern const s8 DAT_00526598[]; /* "Aoc fileload Calc" */
InitialWorkState *FUN_0015f434(InitialWorkState *work);
void aocThreadAllocateStorage(AocThread *thread, u32 heap);
s32 FUN_0015f0f4(u32 job);
s32 svcCreateSemaphore(u32 *handle, u32 initialCount, u32 maxCount);

/* nn::os's Semaphore::TryInitialize: creates the semaphore once. */
static __inline s32 semaphoreTryInitialize(u32 *semaphore, u32 initialCount, u32 maxCount)
{
    u32 handle = 0;
    if (*semaphore != 0) {
        return 0xE0A0183B; /* already created */
    }
    s32 result = svcCreateSemaphore(&handle, initialCount, maxCount);
    if (!nnResultIsFailure(result)) {
        *semaphore = handle;
        result = 0;
    }
    return result;
}

/* Constructs the file loader and starts its process. */
AocFileLoader *FUN_001481e4(AocFileLoader *loader)
{
    new (loader->requests) Obj422224[0x60];
    loader->unk450C = 0;
    AocThread *thread = (AocThread *)FUN_0015f434((InitialWorkState *)&loader->thread);
    loader->semaphore = 0;
    aocThreadAllocateStorage(thread, 0x4000);
    loader->process = asdProcessCreateSimple(DAT_00526598, 4, 0, 0, FUN_0015f0f4, NULL, (u32)loader);

    s32 result = semaphoreTryInitialize(&loader->semaphore, 1, 1);
    bool failed = nnResultIsFailure(result);
    if (failed) {
        resultHandleFailure(result, failed);
    }
    return loader;
}

} /* extern "C" */
