#include "nn/fs/ArchiveCreateFile.h"
#include "nn/Result.h"

extern "C" {

ArchiveCreationDevice *FUN_00197c78(const u16 *path);

/* Opens an archive-qualified directory path on its archive's device and stores the directory handle on success. */
u32 FUN_0042b1e4(u32 *directory, const u16 *path)
{
    ArchiveCreationDevice *device = FUN_00197c78(path);
    if (device == NULL) {
        return 0xC8804465;
    }
    u32 handle;
    u32 result = device->openDirectory(&handle, ArchivePathDescriptor(path));
    if (nnResultIsSuccess(result)) {
        *directory = handle;
    }
    return result;
}

} /* extern "C" */
