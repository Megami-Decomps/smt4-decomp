#include "nn/fs/FileServerObject.h"

extern "C" {

/* A directory of a RomFs archive: it belongs to the archive, whose directory heap it is allocated from. */
struct RomFsObject {
    /* 0x00 */ const FsServerObjectMethod *vtable;
    /* 0x04 */ u8 *archive;
};

/* Destroys the directory object and returns it to its archive's directory heap. */
void nn_fs_CTR_MPCore_detail_RomFsArchive_Directory_Close(RomFsObject *directory)
{
    directory->vtable[4](reinterpret_cast<FsServerObject *>(directory));
    fsServerObjectFree(reinterpret_cast<FsServerObjectHeap *>(directory->archive + 0xF4), reinterpret_cast<FsServerObject *>(directory));
}

} /* extern "C" */
