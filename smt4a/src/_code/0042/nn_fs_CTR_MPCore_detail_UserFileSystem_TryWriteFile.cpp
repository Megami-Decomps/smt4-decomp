#include "nn/fs/FileDevice.h"

extern "C" {

void fsCountdownSleep(s32 value);

/* Writes to an open file; fails when an argument is missing. */
u32 nn_fs_CTR_MPCore_detail_UserFileSystem_TryWriteFile(u32 *bytesWritten, FileDevice *file, u64 offset, const void *buffer, u32 size, u32 option)
{
    if (bytesWritten == NULL || file == NULL || buffer == NULL) {
        return FS_RESULT_INVALID_ARGUMENT;
    }
    fsCountdownSleep(0);
    return file->tryWrite(bytesWritten, offset, buffer, size, option);
}

} /* extern "C" */
