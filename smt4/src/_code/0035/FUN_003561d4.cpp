#include "nn/fs/ArchiveFile.h"
#include "nn/fs/FileServerObject.h"
#include "nn/fs/FileSystemRequests.h"

extern "C" {

extern FsServerObjectHeap g_titleContentAdapterHeap;
/* Closes the file's session, destroys the object and returns it to the file heap. */
void FUN_003561d4(FsServerObject *file)
{
    if (file->handle != 0) {
        u32 session = fileGetHandleChecked(reinterpret_cast<FsArchiveFile *>(file));
        nn_fs_ipc_File_Close(&session);
    }
    file->vtable[12](file);
    fsServerObjectFree(&g_titleContentAdapterHeap, file);
}

} /* extern "C" */
