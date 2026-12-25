/* The file interface nn::fs's UserFileSystem forwards to; the archive kinds implement it. */
#ifndef NN_FS_FILE_DEVICE_H
#define NN_FS_FILE_DEVICE_H

#include "common.h"

#define FS_RESULT_INVALID_ARGUMENT 0xE0E046BC

class FileDevice {
public:
    /* 0x00 */ virtual u32 tryRead(u32 *bytesRead, u64 offset, void *buffer, u32 size) = 0;
    /* 0x04 */ virtual u32 tryWrite(u32 *bytesWritten, u64 offset, const void *buffer, u32 size, u32 option) = 0;
    /* 0x08 */ virtual void unk08() = 0;
    /* 0x0C */ virtual void unk0c() = 0;
    /* 0x10 */ virtual u32 trySetSize(u64 size) = 0;
    /* 0x14 */ virtual void unk14() = 0;
    /* 0x18 */ virtual u32 trySetPriority(u32 priority) = 0;
};

#endif
