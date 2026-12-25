/* NON_MATCHING: same instructions; callee-saved registers are permuted (zero/result/source/index/count/key in r9/r7/r5/r4/r6/r8 vs retail r8/r6/r4/r5/r7/r9) */
#include "gamedata/ItemCodeInfo.h"

extern "C" {

char *strncpy(char *dst, const char *src, u32 length);

/* Reads the item id and its "sys.ItemCode" metadata value from the source (all zero when it is invalid). */
ItemCodeInfo FUN_0050081c(ItemPropertyResource **sourceRef)
{
    ItemPropertyResource *source = *sourceRef;
    ItemCodeInfo info = {0};

    if (source->contentMode) {
        info.id = *source->id;
        strncpy(info.code, findECardParameter(&source->attributes, "sys.ItemCode"), sizeof(info.code));
        info.code[sizeof(info.code) - 1] = '\0';
    }
    return info;
}

} /* extern "C" */
