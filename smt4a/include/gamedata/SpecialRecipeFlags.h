#ifndef GAMEDATA_SPECIAL_RECIPE_FLAGS_H
#define GAMEDATA_SPECIAL_RECIPE_FLAGS_H

#include "gamedata/GameSaveBlocks.h"
#include "gamedata/SpecialRecipeNotice.h"

/* The saved flag byte of a special recipe, or NULL for an id outside the table. */
static __inline u8 *specialRecipeFlagByte(s32 recipe)
{
    if (recipe >= SPECIAL_RECIPE_COUNT) {
        return NULL;
    }
    if (recipe < 0) {
        return NULL;
    }
    GameSaveBodyA *body = &g_gameDataBlocks.saveBlock->body;
    if (recipe >= SPECIAL_RECIPE_FIRST_TAIL_ID) {
        return &body->specialRecipeTail.flags[recipe - SPECIAL_RECIPE_FIRST_TAIL_ID];
    }
    return &body->specialRecipeFlags.flags[recipe];
}

#endif
