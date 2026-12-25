#include "nn/fs/ArchiveFile.h"
#include "nn/fs/FileSystemRequests.h"

extern "C" {

/* Sets the file's priority through its session. */
void nn_fs_OpenLinkFile(FsArchiveFile *file, u32 priority)
{
    u32 session = fileGetHandleChecked(file);
    nn_fs_ipc_File_SetPriority(&session, priority);
}

} /* extern "C" */
