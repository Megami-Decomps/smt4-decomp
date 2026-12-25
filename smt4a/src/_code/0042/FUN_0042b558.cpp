#include "nn/fs/FileServerArchive.h"

extern "C" {

extern FsServerObjectHeap DAT_0062d34c;

/* Destroys the archive object and returns it to the archive heap. */
void FUN_0042b558(FsServerArchive *archive)
{
    FsServerObject *object = reinterpret_cast<FsServerObject *>(archive);
    object->vtable[13](object);
    fsServerObjectFree(&DAT_0062d34c, object);
}

} /* extern "C" */
