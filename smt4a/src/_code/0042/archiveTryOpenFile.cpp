#include "nn/fs/ArchivePath.h"
#include "nn/Result.h"

extern "C" {

/* Opens a file on the archive and stores its handle on success. */
u32 archiveTryOpenFile(u32 *file, ArchivePathDevice *archive, u32 unused, const ArchivePathDescriptor *path, u32 flags)
{
    if (archive == NULL) {
        return 0xC8804465;
    }
    u32 handle;
    nn::Result result = archive->open(&handle, *path, flags);
    if (nnResultIsFailure(result)) {
        return result;
    }
    *file = handle;
    return 0;
}

} /* extern "C" */
