/* NON_MATCHING: retail passes the icon and its size from r4 and r5 (swapped here), and its last range check ends in a branch to
 * the next instruction. */
#include "nn/fs/ExtSaveDataSpecifier.h"
#include "nn/fs/FileSystemRequests.h"

struct TitleContentFileSystem {
    /* 0x00 */ u8 unk00[0x10];
    /* 0x10 */ u32 handle;
};

extern "C" {

extern TitleContentFileSystem g_titleContentFileSystem;
void nn_fs_ExtSaveDataSpecifier_Make(ExtSaveDataId *specifier, u8 mediaType, u64 saveDataId);

/* Creates the SD card extra save data `saveDataId` with its icon and no size limit. */
u32 FUN_00354e48(u64 saveDataId, const void *icon, u32 iconSize, u32 directories, u32 files)
{
    ExtSaveDataId specifier;
    nn_fs_ExtSaveDataSpecifier_Make(&specifier, 1, saveDataId);
    u32 session = g_titleContentFileSystem.handle;
    return extSaveDataResult(nn_fs_ipc_FileSystem_CreateExtSaveData(
        &session, &specifier, directories, files, 0xFFFFFFFFFFFFFFFFull, icon, iconSize));
}

} /* extern "C" */
