#include "nn/fs/FileServerArchive.h"
#include "nn/fs/FileSystemRequests.h"

extern "C" {

static __inline u32 request(FsServerArchive *object, FsPath path, FsRequestDefault transaction, u64 archive, u32 attributes, u64 size)
{
    u32 session = fsServerArchiveSession(object);
    return nn_fs_ipc_FileSystem_CreateFile(&session, transaction.value, archive, path.type, path.data, path.size, attributes, size);
}

/* Creates a file of `size` bytes on the archive. */
u32 FUN_00355fa0(FsServerArchive *object, const FsPath *path, u64 size)
{
    if (path->size > FS_PATH_MAX_SIZE) {
        return FS_RESULT_PATH_TOO_LONG;
    }
    return request(object, *path, FsRequestDefault(), object->archive, 0, size);
}

} /* extern "C" */
