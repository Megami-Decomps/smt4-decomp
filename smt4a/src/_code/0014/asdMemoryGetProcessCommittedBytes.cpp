#include "nn/svc.h"
#include "sys/ProcessMemoryUsage.h"

/* nn::Handle: a kernel handle, zero until it is assigned. */
struct KernelHandle {
    KernelHandle() : value(0) {}
    u32 value;
};

extern "C" {
extern const ProcessMemoryUsageQuery DAT_0053f60c;
s32 svcGetResourceLimit(u32 *handle, u32 process);

/* Reads the current process's committed memory from its resource limit. */
u32 asdMemoryGetProcessCommittedBytes(void)
{
    KernelHandle limit;
    s32 resource = DAT_0053f60c.committedMemory;
    svcGetResourceLimit(&limit.value, DAT_0053f60c.process);

    s64 committed;
    nn::svc::GetResourceLimitCurrentValues(&committed, limit.value, &resource, 1);
    nn::svc::CloseHandle(limit.value);
    return (u32)committed;
}
} /* extern "C" */
