#include "nn/Result.h"
#include "nn/svc.h"
#include "nn/os/IpcCommandBuffer.h"

extern "C" {

/* Stores whether an SD card is inserted. */
u32 nn_fs_ipc_FileSystem_IsSdmcDetected(u32 *session, s8 *detected)
{
    nn::os::IpcCommandBuffer *command = nn::os::GetIpcCommandBuffer();
    command->header = 0x08170000;
    s32 result = nn::svc::SendSyncRequest(*session);
    if ((s32)(result & 0x80000000) >= 0) {
        *detected = *reinterpret_cast<u8 *>(&command->words[1]);
        result = command->words[0];
    }
    return result;
}

} /* extern "C" */
