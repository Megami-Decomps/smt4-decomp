#include "nn/fs/ArchiveFile.h"
#include "nn/fs/FileSystemRequests.h"

extern "C" {

/* Opens a second session to the same file. */
void FUN_0042b734(FsArchiveFile *file, u32 *linkedFile)
{
    u32 session = fileGetHandleChecked(file);
    nn_fs_ipc_File_OpenLinkFile(&session, linkedFile);
}

} /* extern "C" */
