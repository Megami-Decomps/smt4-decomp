/* NON_MATCHING: the same stores; retail stores the id's third word on its own, this build in one stm with the words after it. */
#include "nn/Result.h"
#include "nn/svc.h"
#include "nn/os/IpcCommandBuffer.h"
#include "nn/os/IpcStaticBuffer.h"
#include "nn/fs/ExtSaveDataId.h"

extern "C" {

/* Creates extra save data with its icon. */
u32 nn_fs_ipc_FileSystem_CreateExtSaveData(u32 *session, const ExtSaveDataId *id, u32 directories, u32 files, u64 sizeLimit, const void *icon, u32 iconSize)
{
    nn::os::IpcCommandBuffer *command = nn::os::GetIpcCommandBuffer();
    command->header = 0x08510242;
    *reinterpret_cast<ExtSaveDataId *>(&command->words[0]) = *id;
    command->words[3] = directories;
    command->words[4] = files;
    *reinterpret_cast<u64 *>(&command->words[5]) = sizeLimit;
    command->words[7] = iconSize;
    command->words[8] = ipcMappedBufferDescriptor(iconSize, 0xa);
    command->words[9] = reinterpret_cast<u32>(icon);
    s32 result = nn::svc::SendSyncRequest(*session);
    if ((s32)(result & 0x80000000) >= 0) {
        result = command->words[0];
    }
    return result;
}

} /* extern "C" */
