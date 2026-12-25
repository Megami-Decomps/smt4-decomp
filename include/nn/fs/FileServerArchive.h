/* The archive object of nn::fs's FileServerArchive: one open archive of the file service. */
#ifndef NN_FS_FILE_SERVER_ARCHIVE_H
#define NN_FS_FILE_SERVER_ARCHIVE_H

#include "nn/fs/ArchiveFile.h"
#include "nn/fs/FileServerObject.h"

struct FsPath {
    /* 0x00 */ u32 type;
    /* 0x04 */ const void *data;
    /* 0x08 */ u32 size;
};

/* The longest path, in bytes, the archive's operations accept, and their error for a longer one. */
enum { FS_PATH_MAX_SIZE = 0x200 };
#define FS_RESULT_PATH_TOO_LONG 0xE0E046BF

struct FsServerArchive {
    /* 0x00 */ const FsServerObjectMethod *vtable;
    /* 0x04 */ u32 session;
    /* 0x08 */ u64 archive;
};
typedef char FsServerArchiveLayoutCheck[sizeof(FsServerArchive) == 0x10 ? 1 : -1];

/* A request argument whose default is zero: the transaction and the attributes. */
struct FsRequestDefault {
    __inline FsRequestDefault() : value(0) {}

    u32 value;
};

extern "C" u32 fsArchiveFileRequireHandle(FsArchiveFile *file);

/* The archive's session handle, reported when the archive is not open. */
static __inline u32 fsServerArchiveSession(FsServerArchive *archive)
{
    return fsArchiveFileRequireHandle(reinterpret_cast<FsArchiveFile *>(archive));
}

#endif
