#include "nn/fs/FileServerObject.h"

extern "C" {

/* A file of a RomFs archive: it belongs to the archive, whose file heap it is allocated from. */
struct RomFsObject {
    /* 0x00 */ const FsServerObjectMethod *vtable;
    /* 0x04 */ u8 *archive;
};

/* Destroys the file object and returns it to its archive's file heap. */
void nn_fs_CTR_MPCore_detail_RomFsArchive_File_Close(RomFsObject *file)
{
    file->vtable[12](reinterpret_cast<FsServerObject *>(file));
    fsServerObjectFree(reinterpret_cast<FsServerObjectHeap *>(file->archive + 0xB8), reinterpret_cast<FsServerObject *>(file));
}

} /* extern "C" */
