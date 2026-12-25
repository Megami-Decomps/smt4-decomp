/* Names extra save data: the media it is on and its save data id. */
#ifndef NN_FS_EXT_SAVE_DATA_SPECIFIER_H
#define NN_FS_EXT_SAVE_DATA_SPECIFIER_H

#include "nn/Result.h"
#include "nn/fs/ExtSaveDataId.h"

struct ExtSaveDataSpecifier {
    __inline ExtSaveDataSpecifier(u8 media, u64 saveDataId) { make(media, saveDataId); }
    /* The SDK also has this out of line (nn_fs_ExtSaveDataSpecifier_Make), with the stores in this order. */
    __inline void make(u8 media, u64 saveDataId)
    {
        reserved = 0;
        mediaType = media;
        unk01 = 0;
        idLow = static_cast<u32>(saveDataId);
        idHigh = static_cast<u32>(saveDataId >> 32);
    }
    __inline const ExtSaveDataId *id() const { return reinterpret_cast<const ExtSaveDataId *>(this); }

    /* 0x00 */ u8 mediaType;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u16 reserved;
    /* 0x04 */ u32 idLow;
    /* 0x08 */ u32 idHigh;
};
typedef char ExtSaveDataSpecifierSizeCheck[sizeof(ExtSaveDataSpecifier) == sizeof(ExtSaveDataId) ? 1 : -1];

/* The file service's "not found" descriptions (220-229) reported as one result. */
static __inline nn::Result extSaveDataResult(nn::Result result)
{
    nn::Result module = nnResultModule(result);
    if (module == 17 && nnResultDescriptionBits(result) >= 220 && nnResultDescriptionBits(result) <= 229) {
        return 0xC8804482;
    }
    return result;
}

#endif
