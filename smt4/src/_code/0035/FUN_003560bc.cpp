#include "nn/fs/FileServerArchive.h"
#include "nn/fs/FileSystemRequests.h"
#include "nn/Result.h"
#include "nn/svc.h"

extern "C" {

extern FsServerObjectHeap DAT_004d4394;
extern const FsServerObjectMethod _ZTV9Obj420d88[];
void *nn_fnd_UnitHeapTemplate_nn_os_LockPolicy_Object_nn_os_CriticalSection_Allocate(FsServerObjectHeap *heap);

struct FsServerDirectory {
    __inline FsServerDirectory(u32 session) : session(session)
    {
        vtable = _ZTV9Obj420d88 + 2;
    }
    static __inline void *operator new(size_t, FsServerObjectHeap *heap) throw()
    {
        return nn_fnd_UnitHeapTemplate_nn_os_LockPolicy_Object_nn_os_CriticalSection_Allocate(heap);
    }

    /* 0x00 */ const FsServerObjectMethod *vtable;
    /* 0x04 */ u32 session;
};

/* Opens a directory on the archive and wraps its session in a directory object. */
u32 FUN_003560bc(FsServerArchive *object, FsServerDirectory **directory, const FsPath *path)
{
    if (path->size > FS_PATH_MAX_SIZE) {
        return FS_RESULT_PATH_TOO_LONG;
    }
    u32 directorySession = 0;
    u32 session = fsServerArchiveSession(object);
    const u64 &archive = object->archive;
    u32 result = nn_fs_ipc_FileSystem_OpenDirectory(&session, &directorySession, archive, path->type, path->data, path->size);
    if (nnResultIsFailure(result)) {
        return result;
    }
    *directory = new (&DAT_004d4394) FsServerDirectory(directorySession);
    if (*directory != NULL) {
        return 0;
    }
    nn::svc::CloseHandle(directorySession);
    return 0xD8604659;
}

} /* extern "C" */
