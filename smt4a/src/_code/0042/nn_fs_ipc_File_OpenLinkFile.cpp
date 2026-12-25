#include "nn/Result.h"
#include "nn/svc.h"
#include "nn/os/IpcCommandBuffer.h"

extern "C" {

/* Opens a second session of the file and stores its handle. */
u32 nn_fs_ipc_File_OpenLinkFile(u32 *session, u32 *file)
{
    nn::os::IpcCommandBuffer *command = nn::os::GetIpcCommandBuffer();
    command->header = 0x080c0000;
    s32 result = nn::svc::SendSyncRequest(*session);
    if ((s32)(result & 0x80000000) >= 0) {
        *file = command->words[2];
        result = command->words[0];
    }
    return result;
}

} /* extern "C" */
