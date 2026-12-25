/* NON_MATCHING: retail sets the bytes-read argument after the other three, this build before the file pointer. */
#include "nn/fs/FileBase.h"
#include "util/PlatformResultCheck.h"

extern "C" {

/* Reads from the stream's file, reporting a failure; returns the number of bytes read. */
s32 FUN_00354ce0(FileStream *stream, void *buffer, u32 size)
{
    s32 bytesRead;
    s32 result = nn_fs_detail_FileBase_TryRead(stream->file, &bytesRead, buffer, size);
    checkPlatformResult(result, __current_pc());
    return bytesRead;
}

} /* extern "C" */
