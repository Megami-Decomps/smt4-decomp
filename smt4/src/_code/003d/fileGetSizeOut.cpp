#include "nn/fs/ArchiveFile.h"
#include "nn/fs/FileSystemRequests.h"

extern "C" {

/* Reads the file's size through its session. */
void fileGetSizeOut(FsArchiveFile *file, u64 *size)
{
    u32 session = fileGetHandleChecked(file);
    nn_fs_ipc_File_GetSize(&session, size);
}

} /* extern "C" */
