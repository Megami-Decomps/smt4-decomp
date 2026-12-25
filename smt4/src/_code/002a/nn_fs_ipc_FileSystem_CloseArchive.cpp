#include "nn/Result.h"
#include "nn/svc.h"
#include "nn/os/IpcCommandBuffer.h"

extern "C" {

/* Closes the archive. */
u32 nn_fs_ipc_FileSystem_CloseArchive(u32 *session, u64 archive)
{
    nn::os::IpcCommandBuffer *command = nn::os::GetIpcCommandBuffer();
    command->header = 0x080e0080;
    *reinterpret_cast<u64 *>(&command->words[0]) = archive;
    s32 result = nn::svc::SendSyncRequest(*session);
    if ((s32)(result & 0x80000000) >= 0) {
        result = command->words[0];
    }
    return result;
}

} /* extern "C" */
