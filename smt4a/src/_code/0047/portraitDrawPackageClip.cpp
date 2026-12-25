/* NON_MATCHING: 4 lines. Retail subtracts the horizontal offset (x1 - x0) with the vertical one, before the
 * link chain is read; this build subtracts it after the flag store. */
#include "util/BitsAndBytes.h"
#include "addon/AocLinkedTexture.h"
#include "gfx/TextureDrawRequest.h"
#include "AsdSDK/Source/Gfx/AsdGfxHelpers_Smt4a.h"
#include "addon/AocSystemA.h"

extern "C" {

void FUN_0019b770(const TextureTableEntryIV *sprite, TextureDrawRequest *request, void *node, u32 flags);

/* Draws the sprite of package texture `image` at (x1, y1), clipped to the width x height window whose top left
 * corner is (x0, y0). */
void portraitDrawPackageClip(AocSystemA *system, u32 p2, u32 a, s32 image, s32 x0, s32 y0, u32 scale, s32 x1, s32 y1, s32 width, s32 height)
{
    AocLinkedTexture *texture = (AocLinkedTexture *)aocFindLinkedResource(system, 23, image);
    TextureNode *node = asdTMTexTableGetNode(15, image);
    TextureDrawRequest request;
    requestParamsInitialize(&request, a, x1, y1, scale);
    const TextureTableEntryIV *sprite = &texture->bank->entry->handle->object->sprite;
    flagsSetBits(&request.flags, 0x28000);
    request.left = sprite->originX + (x1 - x0);
    request.right = request.left + width;
    request.top = sprite->originY + (y1 - y0);
    request.bottom = request.top + height;
    request.sourceWidth = width;
    request.sourceHeight = height;
    FUN_0019b770(sprite, &request, node, 0);
}

} /* extern "C" */
