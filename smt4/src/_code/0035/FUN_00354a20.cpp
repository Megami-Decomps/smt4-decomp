/* NON_MATCHING: as the Apocalypse twin FUN_00429c08: retail keeps the hidden result in r9, its frame is smaller
 * and it loads the key pair with ldm after the prefix literal. */
#include "classes/WindowStatus.h"
#include "nn/Result.h"
#include "sys/WindowStatusCheck.h"

struct KeyPair {
    u32 first;
    u32 second;
};

/* A status record: its id string pair and the values the lookup passes on. */
struct StatusRecord {
    /* 0x00 */ u8 unk00[4];
    /* 0x04 */ u32 keyBase;
    /* 0x08 */ KeyPair key;
};

extern "C" {
extern const char DAT_0044e4c8[]; /* the record's path prefix */

s32 libc_toupper(s32 character);
u32 FUN_0035f774(const s8 *name, const char *prefix, s32 mode, u32 *base, u32 keyFirst, u32 keySecond);
s32 FUN_00354834(StatusRecord *record);
}

/* Upper-cases at most `limit` characters of the name and terminates the copy. */
static void copyUpper(s8 *upper, const s8 *name, u32 limit)
{
    u32 i;
    for (i = 0; i < limit && name[i] != '\0'; i++) {
        upper[i] = libc_toupper(name[i]);
    }
    upper[i] = '\0';
}

/* Looks the upper-cased name up in the record and returns its status; a failure code comes back as the result. */
extern "C" WindowStatusResult FUN_00354a20(StatusRecord *record, const s8 *name)
{
    nn::Result error = queryFailureResultOrZero(record);
    if (!nnResultIsFailure(error)) {
        s8 upper[32];
        copyUpper(upper, name, 31);
        WindowStatusResult status(FUN_0035f774(upper, DAT_0044e4c8, 3, &record->keyBase, record->key.first, record->key.second));
        recordValidatePair(record, status);
        if (windowStatusFailed(status)) {
            return status;
        }
        error = FUN_00354834(record);
        if (!nnResultIsFailure(error)) {
            return WindowStatusResult(0);
        }
    }
    return WindowStatusResult(error);
}
