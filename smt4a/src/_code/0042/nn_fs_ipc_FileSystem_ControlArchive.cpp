#include "nn/Result.h"
#include "nn/svc.h"
#include "nn/os/IpcCommandBuffer.h"
#include "nn/os/IpcStaticBuffer.h"

extern "C" {

/* Runs a control action (such as committing save data) on the archive. */
u32 nn_fs_ipc_FileSystem_ControlArchive(u32 *session, u64 archive, u32 action, const void *input, u32 inputSize, void *output, u32 outputSize)
{
    nn::os::IpcCommandBuffer *command = nn::os::GetIpcCommandBuffer();
    command->header = 0x080d0144;
    *reinterpret_cast<u64 *>(&command->words[0]) = archive;
    command->words[2] = action;
    command->words[3] = inputSize;
    command->words[4] = outputSize;
    command->words[5] = ipcMappedBufferDescriptor(inputSize, 0xa);
    command->words[6] = reinterpret_cast<u32>(input);
    command->words[7] = ipcMappedBufferDescriptor(outputSize, 0xc);
    command->words[8] = reinterpret_cast<u32>(output);
    s32 result = nn::svc::SendSyncRequest(*session);
    if ((s32)(result & 0x80000000) >= 0) {
        result = command->words[0];
    }
    return result;
}

} /* extern "C" */
