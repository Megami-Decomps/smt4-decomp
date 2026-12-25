#include "nn/fs/ArchiveFile.h"

extern "C" {

u32 FUN_0042c1f4(u32 *session, u64 size);

/* Sets the file's size through its session. */
u32 FUN_0042b70c(FsArchiveFile *file, u64 size)
{
    u32 session = fileGetHandleChecked(file);
    return FUN_0042c1f4(&session, size);
}

} /* extern "C" */
