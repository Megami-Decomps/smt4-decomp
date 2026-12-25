#include "nn/fs/FileServerObject.h"
#include "nn/fs/FileSystemRequests.h"

extern "C" {

extern FsServerObjectHeap DAT_004d4394;
/* Closes the directory's session, destroys the object and returns it to the directory heap. */
void FUN_0035640c(FsServerObject *directory)
{
    if (directory->handle != 0) {
        u32 session = directory->handle;
        nn_fs_ipc_Directory_Close(&session);
    }
    directory->vtable[4](directory);
    fsServerObjectFree(&DAT_004d4394, directory);
}

} /* extern "C" */
