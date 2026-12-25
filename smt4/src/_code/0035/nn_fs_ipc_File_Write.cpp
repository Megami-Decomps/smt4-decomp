/* NON_MATCHING: the same stores; retail stores the offset with strd and the size and option singly, this build all four words in one stm. */
#include "nn/Result.h"
#include "nn/svc.h"
#include "nn/os/IpcCommandBuffer.h"
#include "nn/os/IpcStaticBuffer.h"

extern "C" {

/* Writes to the file and stores the number of bytes written. */
u32 nn_fs_ipc_File_Write(u32 *session, u32 *bytesWritten, u64 offset, const void *buffer, u32 size, u32 option)
{
    nn::os::IpcCommandBuffer *command = nn::os::GetIpcCommandBuffer();
    command->header = 0x08030102;
    *reinterpret_cast<u64 *>(&command->words[0]) = offset;
    command->words[2] = size;
    command->words[3] = option;
    command->words[4] = ipcMappedBufferDescriptor(size, 0xa);
    command->words[5] = reinterpret_cast<u32>(buffer);
    s32 result = nn::svc::SendSyncRequest(*session);
    if ((s32)(result & 0x80000000) >= 0) {
        *bytesWritten = command->words[1];
        result = command->words[0];
    }
    return result;
}

} /* extern "C" */
