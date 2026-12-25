#include "nn/fs/ArchiveFile.h"

extern "C" {

u32 FUN_00356bbc(u32 *session, u64 size);

/* Sets the file's size through its session. */
u32 FUN_0035616c(FsArchiveFile *file, u64 size)
{
    u32 session = fileGetHandleChecked(file);
    return FUN_00356bbc(&session, size);
}

} /* extern "C" */
