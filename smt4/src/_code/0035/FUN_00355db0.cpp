#include "nn/fs/FileDevice.h"

extern "C" {

/* Sets an open file's size. */
u32 FUN_00355db0(FileDevice *file, u64 size)
{
    if (file == NULL) {
        return FS_RESULT_INVALID_ARGUMENT;
    }
    return file->trySetSize(size);
}

} /* extern "C" */
