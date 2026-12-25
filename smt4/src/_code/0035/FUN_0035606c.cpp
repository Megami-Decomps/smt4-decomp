#include "nn/fs/FileServerArchive.h"

extern "C" {

extern FsServerObjectHeap DAT_004d431c;

/* Destroys the archive object and returns it to the archive heap. */
void FUN_0035606c(FsServerArchive *archive)
{
    FsServerObject *object = reinterpret_cast<FsServerObject *>(archive);
    object->vtable[13](object);
    fsServerObjectFree(&DAT_004d431c, object);
}

} /* extern "C" */
