/* NON_MATCHING: 32 lines (the token-registry module's --fpu=softvfp): the key search through findECardParameter has
 * retail's shape (key hoisted into r9, the found value passed straight to strncpy); retail keeps the resource in r4 and
 * starts the index from the zero register (mov r5, r7), the build swaps r4/r5, and the 36-byte result copy is one
 * 8-register ldm/stm in retail (two 4-register ones here). */
#include "gamedata/ItemCodeInfo.h"

extern "C" {
char *strncpy(char *destination, const char *source, u32 count);

// Extract the resource id and its bounded sys.ItemCode property.
ItemCodeInfo FUN_003df244(ItemPropertyResource **resource)
{
    ItemPropertyResource *properties = *resource;
    ItemCodeInfo result = {};
    result.id = *properties->id;
    strncpy(result.code, findECardParameter(&properties->attributes, "sys.ItemCode"), sizeof(result.code));
    result.code[31] = '\0';
    return result;
}
}
