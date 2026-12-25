#include "nn/fs/FileDevice.h"

extern "C" {

/* Sets an open file's priority. */
u32 FUN_0042b398(FileDevice *file, u32 priority)
{
    if (file == NULL) {
        return FS_RESULT_INVALID_ARGUMENT;
    }
    return file->trySetPriority(priority);
}

} /* extern "C" */
