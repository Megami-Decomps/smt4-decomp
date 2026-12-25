/* The file and directory objects of nn::fs's FileServerArchive, and the unit heaps they are allocated from. */
#ifndef NN_FS_FILE_SERVER_OBJECT_H
#define NN_FS_FILE_SERVER_OBJECT_H

#include "common.h"
#include "shard/W6_W6Match1_CriticalSection.h"
#include <stddef.h>

struct FsServerObject;
typedef void (*FsServerObjectMethod)(FsServerObject *object);

struct FsServerObject {
    /* 0x00 */ const FsServerObjectMethod *vtable;
    /* 0x04 */ u32 handle;
};

/* nn::fnd::UnitHeap as its allocation and release use it; a free unit's first word links to the next one. */
struct FsServerObjectHeap {
    /* 0x00 */ u8 unk00[0x24];
    /* 0x24 */ FsServerObject *freeList;
    /* 0x28 */ u8 unk28[4];
    /* 0x2C */ s32 usedCount;
    /* 0x30 */ u32 lock[3]; /* nn::os::CriticalSection */
};
typedef char FsServerObjectHeapLayoutCheck[offsetof(FsServerObjectHeap, freeList) == 0x24 &&
    offsetof(FsServerObjectHeap, usedCount) == 0x2c && offsetof(FsServerObjectHeap, lock) == 0x30 ? 1 : -1];

/* The heap's Free, which the deleting destructors of the file and directory objects have inlined. */
static __inline void fsServerObjectFree(FsServerObjectHeap *heap, FsServerObject *object)
{
    ScopedCriticalLock guard(static_cast<void *>(heap->lock));
    *reinterpret_cast<FsServerObject **>(object) = heap->freeList;
    heap->freeList = object;
    heap->usedCount--;
}

#endif
