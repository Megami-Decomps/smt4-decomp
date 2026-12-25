/* NON_MATCHING: retail sets the descriptor's type bits (12) in a register before the first store, this build after the size is computed. */
#include "nn/Result.h"
#include "nn/svc.h"
#include "nn/os/IpcCommandBuffer.h"
#include "nn/os/IpcStaticBuffer.h"

extern "C" {

/* Reads up to `count` entries (0x228 bytes each) and stores the number read. */
u32 nn_fs_ipc_Directory_Read(u32 *session, u32 *entriesRead, void *entries, u32 count)
{
    nn::os::IpcCommandBuffer *command = nn::os::GetIpcCommandBuffer();
    command->header = 0x08010042;
    command->words[0] = count;
    command->words[1] = ipcMappedBufferDescriptor(count * 0x228, 0xc);
    command->words[2] = reinterpret_cast<u32>(entries);
    s32 result = nn::svc::SendSyncRequest(*session);
    if ((s32)(result & 0x80000000) >= 0) {
        *entriesRead = command->words[1];
        result = command->words[0];
    }
    return result;
}

} /* extern "C" */
