#include "nn/fs/ExtSaveDataSpecifier.h"
#include "nn/fs/FileSystemRequests.h"

extern "C" {

u32 fsGetUserMountHandle(void);

/* Deletes the SD card extra save data `saveDataId`. */
u32 nn_fs_DeleteExtSaveData(u64 saveDataId)
{
    ExtSaveDataSpecifier specifier(1, saveDataId);
    u32 session = fsGetUserMountHandle();
    nn::Result result = extSaveDataResult(nn_fs_ipc_FileSystem_DeleteExtSaveData(&session, specifier.id()));
    if (nnResultIsFailure(result)) {
        return result;
    }
    return 0;
}

} /* extern "C" */
