#ifndef NN_FS_EXT_SAVE_DATA_ID_H
#define NN_FS_EXT_SAVE_DATA_ID_H

#include "common.h"

/* Names extra save data in the file service's requests: three words, copied into the command as one value. */
struct ExtSaveDataId {
    u32 words[3];
};

#endif
