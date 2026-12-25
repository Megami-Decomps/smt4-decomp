#include "nn/Result.h"
#include "nn/svc.h"
#include "nn/os/IpcCommandBuffer.h"
#include "nn/os/IpcStaticBuffer.h"

extern "C" {

/* Opens the session for this process, naming the SDK version (0x20: the kernel adds the process id). */
u32 nn_fs_ipc_FileSystem_InitializeWithSdkVersion(u32 *session, u32 sdkVersion)
{
    nn::os::IpcCommandBuffer *command = nn::os::GetIpcCommandBuffer();
    command->header = 0x08610042;
    command->words[0] = sdkVersion;
    command->words[1] = ipcProcessIdDescriptor();
    s32 result = nn::svc::SendSyncRequest(*session);
    if ((s32)(result & 0x80000000) >= 0) {
        result = command->words[0];
    }
    return result;
}

} /* extern "C" */
