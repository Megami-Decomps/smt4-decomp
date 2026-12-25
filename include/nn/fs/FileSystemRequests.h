/* nn::fs::ipc: the requests to the file service. `session` points at the session handle. */
#ifndef NN_FS_FILE_SYSTEM_REQUESTS_H
#define NN_FS_FILE_SYSTEM_REQUESTS_H

#include "nn/fs/ExtSaveDataId.h"

extern "C" {

u32 nn_fs_ipc_FileSystem_CreateFile(u32 *session, u32 transaction, u64 archive, u32 pathType, const void *path, u32 pathSize, u32 attributes, u64 fileSize);
u32 nn_fs_ipc_FileSystem_DeleteFile(u32 *session, u32 transaction, u64 archive, u32 pathType, const void *path, u32 pathSize);
u32 nn_fs_ipc_FileSystem_OpenDirectory(u32 *session, u32 *directory, u64 archive, u32 pathType, const void *path, u32 pathSize);
u32 nn_fs_ipc_FileSystem_ControlArchive(u32 *session, u64 archive, u32 action, const void *input, u32 inputSize, void *output, u32 outputSize);
u32 nn_fs_ipc_FileSystem_FormatSaveData(u32 *session, u32 archiveId, u32 pathType, const void *path, u32 pathSize, u32 blocks, u32 directories, u32 files, u32 directoryBuckets, u32 fileBuckets, u8 duplicate);
u32 nn_fs_ipc_FileSystem_IsSdmcDetected(u32 *session, s8 *detected);
u32 nn_fs_ipc_FileSystem_CreateExtSaveData(u32 *session, const ExtSaveDataId *id, u32 directories, u32 files, u64 sizeLimit, const void *icon, u32 iconSize);
u32 nn_fs_ipc_FileSystem_DeleteExtSaveData(u32 *session, const ExtSaveDataId *id);
u32 nn_fs_ipc_FileSystem_OpenFile(u32 *session, u32 *file, u32 transaction, u64 archive, u32 pathType, const void *path, u32 pathSize, u32 flags, u32 attributes);
u32 nn_fs_ipc_FileSystem_OpenFileDirectly(u32 *session, u32 *file, u32 transaction, u32 archiveId, u32 archivePathType, const void *archivePath, u32 archivePathSize, u32 pathType, const void *path, u32 pathSize, u32 flags, u32 attributes);
u32 nn_fs_ipc_FileSystem_OpenArchive(u32 *session, u64 *archive, u32 archiveId, u32 pathType, const void *path, u32 pathSize);
u32 nn_fs_ipc_FileSystem_CloseArchive(u32 *session, u64 archive);
u32 nn_fs_ipc_FileSystem_SetPriority(u32 *session, u32 priority);
u32 nn_fs_ipc_FileSystem_GetPriority(u32 *session, u32 *priority);
u32 nn_fs_ipc_FileSystem_InitializeWithSdkVersion(u32 *session, u32 sdkVersion);
u32 nn_fs_ipc_File_SetPriority(u32 *session, u32 priority);
u32 nn_fs_ipc_File_OpenLinkFile(u32 *session, u32 *file);
u32 nn_fs_ipc_File_Read(u32 *session, u32 *bytesRead, u64 offset, void *buffer, u32 size);
u32 nn_fs_ipc_File_Close(u32 *session);
u32 nn_fs_ipc_File_GetSize(u32 *session, u64 *size);
u32 nn_fs_ipc_File_Write(u32 *session, u32 *bytesWritten, u64 offset, const void *buffer, u32 size, u32 option);
u32 nn_fs_ipc_Directory_Read(u32 *session, u32 *entriesRead, void *entries, u32 count);
u32 nn_fs_ipc_Directory_Close(u32 *session);

}

#endif
