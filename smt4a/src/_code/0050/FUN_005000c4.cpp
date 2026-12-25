/* NON_MATCHING: 55 lines: retail hoists the property count and the key string address out of the search loop and orders
 * its register moves differently. The search through findECardParameter (as smt4 FUN_003df244) gives retail's
 * instructions and frame, but with every callee-saved register permuted (60 lines). */
#include "gamedata/ItemCodeInfo.h"

extern "C" {
s32 libc_strncmp(const char *left, const char *right, u32 count);
char *strncpy(char *destination, const char *source, u32 count);

// Extract the resource id when available and its bounded sys.ItemCode property.
void FUN_005000c4(ItemCodeInfo *output, ItemPropertyResource **resource)
{
    ItemPropertyResource *properties = *resource;
    ItemCodeInfo result = {};
    if (properties->contentMode != 0) {
        result.id = *properties->id;
        const char *code = NULL;
        for (u32 i = 0; i < properties->attributes.count; ++i) {
            if (libc_strncmp(properties->attributes.entries[i].key, "sys.ItemCode", 64) == 0) {
                code = properties->attributes.entries[i].value;
                break;
            }
        }
        strncpy(result.code, code, sizeof(result.code));
        result.code[31] = '\0';
    }
    *output = result;
}
}
