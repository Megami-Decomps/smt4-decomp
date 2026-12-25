#include "nn/Result.h"
#include "nn/svc.h"
#include "nn/os/IpcCommandBuffer.h"

extern "C" {

/* Stores the session's priority. */
u32 nn_fs_ipc_FileSystem_GetPriority(u32 *session, u32 *priority)
{
    nn::os::IpcCommandBuffer *command = nn::os::GetIpcCommandBuffer();
    command->header = 0x08630000;
    s32 result = nn::svc::SendSyncRequest(*session);
    if ((s32)(result & 0x80000000) >= 0) {
        *priority = command->words[1];
        result = command->words[0];
    }
    return result;
}

} /* extern "C" */
