/* NON_MATCHING: the same stores; retail sets the static-buffer id (0) in a register before the first store, this build where the descriptor is made. */
#include "nn/Result.h"
#include "nn/svc.h"
#include "nn/os/IpcCommandBuffer.h"
#include "nn/os/IpcStaticBuffer.h"

extern "C" {

/* Opens a directory on the archive and stores its session handle. */
u32 nn_fs_ipc_FileSystem_OpenDirectory(u32 *session, u32 *directory, u64 archive, u32 pathType, const void *path, u32 pathSize)
{
    nn::os::IpcCommandBuffer *command = nn::os::GetIpcCommandBuffer();
    command->header = 0x080b0102;
    *reinterpret_cast<u64 *>(&command->words[0]) = archive;
    command->words[2] = pathType;
    command->words[3] = pathSize;
    command->words[4] = ipcStaticBufferDescriptor(pathSize, 0);
    command->words[5] = reinterpret_cast<u32>(path);
    s32 result = nn::svc::SendSyncRequest(*session);
    if ((s32)(result & 0x80000000) >= 0) {
        *directory = command->words[2];
        result = command->words[0];
    }
    return result;
}

} /* extern "C" */
