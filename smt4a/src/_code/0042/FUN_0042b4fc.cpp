#include "nn/fs/FileServerArchive.h"
#include "nn/fs/FileSystemRequests.h"

extern "C" {

static __inline u32 request(FsServerArchive *object, FsPath path, FsRequestDefault transaction, u64 archive)
{
    u32 session = fsServerArchiveSession(object);
    return nn_fs_ipc_FileSystem_DeleteFile(&session, transaction.value, archive, path.type, path.data, path.size);
}

/* Deletes a file on the archive. */
u32 FUN_0042b4fc(FsServerArchive *object, const FsPath *path)
{
    if (path->size > FS_PATH_MAX_SIZE) {
        return FS_RESULT_PATH_TOO_LONG;
    }
    return request(object, *path, FsRequestDefault(), object->archive);
}

} /* extern "C" */
