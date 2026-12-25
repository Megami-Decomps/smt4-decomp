/* NON_MATCHING: 4 lines: retail clears the last two fields through a written-back pointer (str r5, [r4, #16]!; mov r0, #0;
 * str r0, [r4, #12]). */
#include "AsdSDK/Source/Gfx/AsdTexManager/AsdTMTexResource.h"
#include "AsdSDK/Source/Gfx/AsdTexManager/AsdTMTexTable.h"

extern "C" {
TexNode *asdTMTexTableGetNode(s32, s32);
void asdTextureRelease(AsdTexture *);
void asdMemFree(void *);

// Release a texture node's auxiliary data and texture, then clear its loaded state.
s32 asdTMTexTableReleaseNode(s32 table, s32 index)
{
    TexNode *node = asdTMTexTableGetNode(table, index);
    if (node == NULL)
        return 0;
    if (node->loaded.data != NULL) {
        asdMemFree(node->loaded.data);
        node->loaded.data = NULL;
    }
    if (node->loaded.texture != NULL) {
        asdTextureRelease(node->loaded.texture);
        node->loaded.texture = NULL;
    }
    node->loaded.state = 0;
    node->loaded.count = 0;
    return 0;
}
}
