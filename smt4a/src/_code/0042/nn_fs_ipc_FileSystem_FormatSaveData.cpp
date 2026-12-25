/* NON_MATCHING: the same stores; retail sets the static-buffer id (0) in a register before the first store, this build where the descriptor is made. */
#include "nn/Result.h"
#include "nn/svc.h"
#include "nn/os/IpcCommandBuffer.h"
#include "nn/os/IpcStaticBuffer.h"

extern "C" {

/* Formats the save data the path names. */
u32 nn_fs_ipc_FileSystem_FormatSaveData(u32 *session, u32 archiveId, u32 pathType, const void *path, u32 pathSize, u32 blocks, u32 directories, u32 files, u32 directoryBuckets, u32 fileBuckets, u8 duplicate)
{
    nn::os::IpcCommandBuffer *command = nn::os::GetIpcCommandBuffer();
    command->header = 0x084c0242;
    command->words[0] = archiveId;
    command->words[1] = pathType;
    command->words[2] = pathSize;
    command->words[3] = blocks;
    command->words[4] = directories;
    command->words[5] = files;
    command->words[6] = directoryBuckets;
    command->words[7] = fileBuckets;
    *reinterpret_cast<u8 *>(&command->words[8]) = duplicate;
    command->words[9] = ipcStaticBufferDescriptor(pathSize, 0);
    command->words[10] = reinterpret_cast<u32>(path);
    s32 result = nn::svc::SendSyncRequest(*session);
    if ((s32)(result & 0x80000000) >= 0) {
        result = command->words[0];
    }
    return result;
}

} /* extern "C" */
