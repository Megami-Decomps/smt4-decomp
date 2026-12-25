#include "nn/fs/FileDevice.h"

extern "C" {

/* Sets an open file's priority. */
u32 nn_fs_CTR_MPCore_detail_UserFileSystem_TrySetPriorityForFile(FileDevice *file, u32 priority)
{
    if (file == NULL) {
        return FS_RESULT_INVALID_ARGUMENT;
    }
    return file->trySetPriority(priority);
}

} /* extern "C" */
