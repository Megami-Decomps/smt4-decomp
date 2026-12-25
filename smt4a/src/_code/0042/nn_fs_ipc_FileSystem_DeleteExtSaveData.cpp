#include "nn/Result.h"
#include "nn/svc.h"
#include "nn/os/IpcCommandBuffer.h"
#include "nn/fs/ExtSaveDataId.h"

extern "C" {

/* Deletes extra save data. */
u32 nn_fs_ipc_FileSystem_DeleteExtSaveData(u32 *session, const ExtSaveDataId *id)
{
    nn::os::IpcCommandBuffer *command = nn::os::GetIpcCommandBuffer();
    command->header = 0x08520100;
    *reinterpret_cast<ExtSaveDataId *>(&command->words[0]) = *id;
    s32 result = nn::svc::SendSyncRequest(*session);
    if ((s32)(result & 0x80000000) >= 0) {
        result = command->words[0];
    }
    return result;
}

} /* extern "C" */
