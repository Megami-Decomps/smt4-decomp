/* NON_MATCHING: 14 lines: retail alternates r2 and r0 between the three service handles' values and addresses; the
 * rest of the initialiser matches. */
#include "gfx/NngxCommandDefaults.h"
#include "nn/os/CriticalSection.h"

/* The library's state words, and the -1 the SDK's waiting-time header stores after them in every file. */
struct NngxModuleState {
    explicit NngxModuleState(s64 waitForever) : waitForever(waitForever) {}
    /* 0x00 */ u32 unk00[8];
    /* 0x20 */ s64 waitForever;
};
struct NngxModuleCounters {
    NngxModuleCounters(u32 first, u32 second) : first(first), second(second) {}
    /* 0x00 */ u32 first;
    /* 0x04 */ u32 second;
};

/* A service handle that starts as the library's invalid one. */
struct NngxHandle {
    NngxHandle(u32 value) : value(value) {}
    u32 value;
};
struct NngxServiceHandle {
    NngxServiceHandle() : handle(g_nngxDefaultCommandState.gpu) {}
    NngxHandle handle;
};

extern "C" {

/* The library's static initialiser constructs these. */
NngxModuleState g_nngxState(-1); // declcheck: local (the definition with its constructor; the shared views only read it)
NngxModuleCounters DAT_00471a98(0, 0);
nn::os::CriticalSection g_nngxCriticalSection;
nn::os::CriticalSection g_nngxInterruptCriticalSection;
NngxServiceHandle g_nngxCommandState1;
NngxServiceHandle g_nngxGpu;
NngxServiceHandle g_nngxCommandState3;

} /* extern "C" */
