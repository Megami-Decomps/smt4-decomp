/* NON_MATCHING: the same stores; retail sets the static-buffer id (0) in a register before the first store, this build where the descriptor is made. */
#include "nn/Result.h"
#include "nn/svc.h"
#include "nn/os/IpcCommandBuffer.h"
#include "nn/os/IpcStaticBuffer.h"

extern "C" {

/* Deletes an empty directory on the archive. */
u32 FUN_0042bf14(u32 *session, u32 transaction, u64 archive, u32 pathType, const void *path, u32 pathSize)
{
    nn::os::IpcCommandBuffer *command = nn::os::GetIpcCommandBuffer();
    command->header = 0x08060142;
    command->words[0] = transaction;
    *reinterpret_cast<u64 *>(&command->words[1]) = archive;
    command->words[3] = pathType;
    command->words[4] = pathSize;
    command->words[5] = ipcStaticBufferDescriptor(pathSize, 0);
    command->words[6] = reinterpret_cast<u32>(path);
    s32 result = nn::svc::SendSyncRequest(*session);
    if ((s32)(result & 0x80000000) >= 0) {
        result = command->words[0];
    }
    return result;
}

} /* extern "C" */
