#include "nn/fs/FileBase.h"

extern "C" {

/* Virtual slot: reads from the stream's file. */
void fileHolderTryRead(FileStream *stream, s32 *bytesRead, void *buffer, u32 size)
{
    nn_fs_detail_FileBase_TryRead(stream->file, bytesRead, buffer, size);
}

} /* extern "C" */
