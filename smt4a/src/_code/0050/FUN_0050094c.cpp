#include "nn/fs/ArchiveFile.h"
#include "nn/fs/FileSystemRequests.h"

extern "C" {

/* Returns the size of the file the holder's resource names. */
u32 FUN_0050094c(FsArchiveFile *holder, u64 *size)
{
    u32 session = fileGetHandleChecked(holder);
    return nn_fs_ipc_File_GetSize(&session, size);
}

} /* extern "C" */
