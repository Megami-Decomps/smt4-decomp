#ifndef SYS_KERNEL_HANDLE_H
#define SYS_KERNEL_HANDLE_H

#include "common.h"

/* A kernel handle, zero until it is assigned (the value of the CTR-SDK's nn::Handle). */
struct KernelHandle {
    KernelHandle() : value(0) {}
    u32 value;
};

#endif
