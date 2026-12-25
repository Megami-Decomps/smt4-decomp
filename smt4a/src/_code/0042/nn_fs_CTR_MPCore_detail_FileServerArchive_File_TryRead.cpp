#include "nn/fs/ArchiveFile.h"
#include "nn/fs/FileSystemRequests.h"

extern "C" {

/* Reads from the file through its session. */
u32 nn_fs_CTR_MPCore_detail_FileServerArchive_File_TryRead(
    FsArchiveFile *file, u32 *bytesRead, u64 offset, void *buffer, u32 size)
{
    u32 session = fileGetHandleChecked(file);
    return nn_fs_ipc_File_Read(&session, bytesRead, offset, buffer, size);
}

} /* extern "C" */
