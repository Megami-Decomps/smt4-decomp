/* NON_MATCHING: the same stores; retail sets the static-buffer id (0) in a register before the first store, this build where the descriptor is made. */
#include "nn/Result.h"
#include "nn/svc.h"
#include "nn/os/IpcCommandBuffer.h"
#include "nn/os/IpcStaticBuffer.h"

extern "C" {

/* Opens a file on the archive and stores its session handle. */
u32 nn_fs_ipc_FileSystem_OpenFile(u32 *session, u32 *file, u32 transaction, u64 archive, u32 pathType, const void *path, u32 pathSize, u32 flags, u32 attributes)
{
    nn::os::IpcCommandBuffer *command = nn::os::GetIpcCommandBuffer();
    command->header = 0x080201c2;
    command->words[0] = transaction;
    *reinterpret_cast<u64 *>(&command->words[1]) = archive;
    command->words[3] = pathType;
    command->words[4] = pathSize;
    command->words[5] = flags;
    command->words[6] = attributes;
    command->words[7] = ipcStaticBufferDescriptor(pathSize, 0);
    command->words[8] = reinterpret_cast<u32>(path);
    s32 result = nn::svc::SendSyncRequest(*session);
    if ((s32)(result & 0x80000000) >= 0) {
        *file = command->words[2];
        result = command->words[0];
    }
    return result;
}

} /* extern "C" */
