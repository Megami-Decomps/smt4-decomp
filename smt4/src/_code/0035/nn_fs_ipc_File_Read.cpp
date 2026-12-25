#include "nn/Result.h"
#include "nn/svc.h"
#include "nn/os/IpcCommandBuffer.h"
#include "nn/os/IpcStaticBuffer.h"

extern "C" {

/* Reads from the file and stores the number of bytes read. */
u32 nn_fs_ipc_File_Read(u32 *session, u32 *bytesRead, u64 offset, void *buffer, u32 size)
{
    nn::os::IpcCommandBuffer *command = nn::os::GetIpcCommandBuffer();
    command->header = 0x080200c2;
    *reinterpret_cast<u64 *>(&command->words[0]) = offset;
    command->words[2] = size;
    command->words[3] = ipcMappedBufferDescriptor(size, 0xc);
    command->words[4] = reinterpret_cast<u32>(buffer);
    s32 result = nn::svc::SendSyncRequest(*session);
    if ((s32)(result & 0x80000000) >= 0) {
        *bytesRead = command->words[1];
        result = command->words[0];
    }
    return result;
}

} /* extern "C" */
