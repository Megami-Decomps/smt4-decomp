/* NON_MATCHING: the same stores; retail sets the static-buffer id (0) in a register before the first store, this build where the descriptor is made. */
#include "nn/Result.h"
#include "nn/svc.h"
#include "nn/os/IpcCommandBuffer.h"
#include "nn/os/IpcStaticBuffer.h"

extern "C" {

/* Opens a file on an archive it names, without opening the archive, and stores its session handle. */
u32 nn_fs_ipc_FileSystem_OpenFileDirectly(u32 *session, u32 *file, u32 transaction, u32 archiveId, u32 archivePathType, const void *archivePath, u32 archivePathSize, u32 pathType, const void *path, u32 pathSize, u32 flags, u32 attributes)
{
    nn::os::IpcCommandBuffer *command = nn::os::GetIpcCommandBuffer();
    command->header = 0x08030204;
    command->words[0] = transaction;
    command->words[1] = archiveId;
    command->words[2] = archivePathType;
    command->words[3] = archivePathSize;
    command->words[4] = pathType;
    command->words[5] = pathSize;
    command->words[6] = flags;
    command->words[7] = attributes;
    command->words[8] = ipcStaticBufferDescriptor(archivePathSize, 2);
    command->words[9] = reinterpret_cast<u32>(archivePath);
    command->words[10] = ipcStaticBufferDescriptor(pathSize, 0);
    command->words[11] = reinterpret_cast<u32>(path);
    s32 result = nn::svc::SendSyncRequest(*session);
    if ((s32)(result & 0x80000000) >= 0) {
        *file = command->words[2];
        result = command->words[0];
    }
    return result;
}

} /* extern "C" */
