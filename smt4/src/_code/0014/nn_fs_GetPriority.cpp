#include "common.h"
#include "nn/fs/FileSystemRequests.h"

extern "C" {

u32 fsGetUserMountHandle(void);

/* Reads the user file system session's priority. */
void nn_fs_GetPriority(u32 *priority)
{
    u32 session = fsGetUserMountHandle();
    nn_fs_ipc_FileSystem_GetPriority(&session, priority);
}

} /* extern "C" */
