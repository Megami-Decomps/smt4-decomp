/* NON_MATCHING: the same stores; retail sets the static-buffer id (0) in a register before the first store, this build where the descriptor is made. */
#include "nn/Result.h"
#include "nn/svc.h"
#include "nn/os/IpcCommandBuffer.h"
#include "nn/os/IpcStaticBuffer.h"

extern "C" {

/* Opens an archive and stores its handle. */
u32 nn_fs_ipc_FileSystem_OpenArchive(u32 *session, u64 *archive, u32 archiveId, u32 pathType, const void *path, u32 pathSize)
{
    nn::os::IpcCommandBuffer *command = nn::os::GetIpcCommandBuffer();
    command->header = 0x080c00c2;
    command->words[0] = archiveId;
    command->words[1] = pathType;
    command->words[2] = pathSize;
    command->words[3] = ipcStaticBufferDescriptor(pathSize, 0);
    command->words[4] = reinterpret_cast<u32>(path);
    s32 result = nn::svc::SendSyncRequest(*session);
    if ((s32)(result & 0x80000000) >= 0) {
        *archive = *reinterpret_cast<u64 *>(&command->words[1]);
        result = command->words[0];
    }
    return result;
}

} /* extern "C" */
