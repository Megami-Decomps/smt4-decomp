#include "nn/fs/FileServerArchive.h"

extern "C" {

u32 FUN_0042bec0(u32 *session, u32 transaction, u64 archive, u32 pathType, const void *path, u32 pathSize, u32 attributes);

static __inline u32 request(FsServerArchive *object, FsPath path, FsRequestDefault transaction, u64 archive, FsRequestDefault attributes)
{
    u32 session = fsServerArchiveSession(object);
    return FUN_0042bec0(&session, transaction.value, archive, path.type, path.data, path.size, attributes.value);
}

/* Creates a directory on the archive. */
u32 FUN_0042b654(FsServerArchive *object, const FsPath *path)
{
    if (path->size > FS_PATH_MAX_SIZE) {
        return FS_RESULT_PATH_TOO_LONG;
    }
    return request(object, *path, FsRequestDefault(), object->archive, FsRequestDefault());
}

} /* extern "C" */
