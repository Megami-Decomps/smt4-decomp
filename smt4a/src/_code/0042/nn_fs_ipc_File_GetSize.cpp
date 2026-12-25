#include "nn/Result.h"
#include "nn/svc.h"
#include "nn/os/IpcCommandBuffer.h"

extern "C" {

/* Stores the file's size. */
u32 nn_fs_ipc_File_GetSize(u32 *session, u64 *size)
{
    nn::os::IpcCommandBuffer *command = nn::os::GetIpcCommandBuffer();
    command->header = 0x08040000;
    s32 result = nn::svc::SendSyncRequest(*session);
    if ((s32)(result & 0x80000000) >= 0) {
        *size = *reinterpret_cast<u64 *>(&command->words[1]);
        result = command->words[0];
    }
    return result;
}

} /* extern "C" */
