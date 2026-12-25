/* NON_MATCHING: retail keeps the zero shared by the session, the transaction and the attributes in r5 and passes the path's words
 * in other registers; the open directory twin, written the same way, is identical. */
#include "nn/fs/FileServerArchive.h"
#include "nn/fs/FileSystemRequests.h"
#include "nn/Result.h"
#include "nn/svc.h"

extern "C" {

extern FsServerObjectHeap g_titleContentAdapterHeap;
extern const FsServerObjectMethod _ZTV9Obj420d48[];
void *nn_fnd_UnitHeapTemplate_nn_os_LockPolicy_Object_nn_os_CriticalSection_Allocate(FsServerObjectHeap *heap);

struct FsServerFile {
    __inline FsServerFile(u32 session) : session(session)
    {
        vtable = _ZTV9Obj420d48 + 2;
    }
    static __inline void *operator new(size_t, FsServerObjectHeap *heap) throw()
    {
        return nn_fnd_UnitHeapTemplate_nn_os_LockPolicy_Object_nn_os_CriticalSection_Allocate(heap);
    }

    /* 0x00 */ const FsServerObjectMethod *vtable;
    /* 0x04 */ u32 session;
};

/* Opens a file on the archive and wraps its session in a file object. */
u32 FUN_0035633c(FsServerArchive *object, FsServerFile **file, const FsPath *path, u32 flags)
{
    if (path->size > FS_PATH_MAX_SIZE) {
        return FS_RESULT_PATH_TOO_LONG;
    }
    u32 fileSession = 0;
    u32 session = fsServerArchiveSession(object);
    const u64 &archive = object->archive;
    u32 result = nn_fs_ipc_FileSystem_OpenFile(&session, &fileSession, 0, archive,
        path->type, path->data, path->size, flags, 0);
    if (nnResultIsFailure(result)) {
        return result;
    }
    *file = new (&g_titleContentAdapterHeap) FsServerFile(fileSession);
    if (*file != NULL) {
        return 0;
    }
    nn::svc::CloseHandle(fileSession);
    return 0xD8604659;
}

} /* extern "C" */
