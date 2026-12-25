#include "nn/fs/FileServerObject.h"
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

/* Wraps an open file session in a file object; closes the session when the file heap is exhausted. */
u32 FUN_00356540(void *fileSystem, FsServerFile **file, u32 session)
{
    FsServerFile *object = new (&g_titleContentAdapterHeap) FsServerFile(session);
    if (object == NULL) {
        nn::svc::CloseHandle(session);
        return 0xD8604659;
    }
    *file = object;
    return 0;
}

} /* extern "C" */
