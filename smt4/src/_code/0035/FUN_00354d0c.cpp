#include "nn/fs/FileBase.h"
#include "util/PlatformResultCheck.h"

extern "C" {

/* Seeks the stream's file, reporting a failure. */
void FUN_00354d0c(FileStream *stream, s64 offset, s32 origin)
{
    s32 result = nn_fs_detail_FileBase_TrySeek(stream->file, offset, origin);
    checkPlatformResult(result, __current_pc());
}

} /* extern "C" */
