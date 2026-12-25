/* NON_MATCHING: 4 lines: retail clears the last two fields through a written-back pointer (str r5, [r4, #16]!; mov r0, #0;
 * str r0, [r4, #12]). */
#include "AsdSDK/Source/Gfx/AsdTexManager/AsdTMTexResource.h"
#include "AsdSDK/Source/Gfx/AsdTexManager/AsdTMTexTable.h"

extern "C" {


extern void asdTextureRelease(AsdTexture *texture);
extern void asdMemFree(void *block);

/* Frees the buffer and texture of a texture table node and clears it. */
s32 asdTMTexTableReleaseNode(s32 table, s32 node)
{
    TexNode *entry = asdTMTexTableCallFileB(table, node);

    if (entry == NULL)
        return 0;
    if (entry->loaded.data != NULL) {
        asdMemFree(entry->loaded.data);
        entry->loaded.data = NULL;
    }
    if (entry->loaded.texture != NULL) {
        asdTextureRelease(entry->loaded.texture);
        entry->loaded.texture = NULL;
    }
    entry->loaded.state = 0;
    entry->loaded.count = 0;
    return 0;
}

} /* extern "C" */
