#include "nn/fs/FileServerObject.h"

extern "C" {

/* A file of a RomFs archive: it belongs to the archive, whose file heap it is allocated from. */
struct RomFsObject {
    /* 0x00 */ const FsServerObjectMethod *vtable;
    /* 0x04 */ u8 *archive;
};

/* Destroys the file object and returns it to its archive's file heap. */
void FUN_0042a9cc(RomFsObject *file)
{
    file->vtable[13](reinterpret_cast<FsServerObject *>(file));
    fsServerObjectFree(reinterpret_cast<FsServerObjectHeap *>(file->archive + 0xB8), reinterpret_cast<FsServerObject *>(file));
}

} /* extern "C" */
