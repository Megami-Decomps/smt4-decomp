/* nn::fs::detail::FileBase: an open file, and the streams that hold one. */
#ifndef NN_FS_FILE_BASE_H
#define NN_FS_FILE_BASE_H

#include "common.h"

struct FileStream {
    /* 0x00 */ const void *vtable;
    /* 0x04 */ u32 file[1]; /* the FileBase */
};

extern "C" {
u32 nn_fs_detail_FileBase_TryRead(void *file, s32 *bytesRead, void *buffer, u32 size);
u32 nn_fs_detail_FileBase_TrySeek(void *file, s64 offset, s32 origin);
}

#endif
