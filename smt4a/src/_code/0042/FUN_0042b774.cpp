#include "nn/fs/ArchiveFile.h"
#include "nn/fs/FileServerObject.h"
#include "nn/fs/FileSystemRequests.h"

extern "C" {

extern FsServerObjectHeap DAT_0062d388;
/* Closes the file's session, destroys the object and returns it to the file heap. */
void FUN_0042b774(FsServerObject *file)
{
    if (file->handle != 0) {
        u32 session = fileGetHandleChecked(reinterpret_cast<FsArchiveFile *>(file));
        nn_fs_ipc_File_Close(&session);
    }
    file->vtable[13](file);
    fsServerObjectFree(&DAT_0062d388, file);
}

} /* extern "C" */
