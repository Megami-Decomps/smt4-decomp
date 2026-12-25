#include "gamedata/SpecialRecipeFlags.h"

/* Returns whether the special recipe's notice has been shown. */
extern "C" u32 saveHasShownSpecialRecipeNotice(s32 recipe)
{
    u8 *flag = specialRecipeFlagByte(recipe);
    if (flag != NULL) {
        return (*flag & SPECIAL_RECIPE_NOTICE_SHOWN) >> SPECIAL_RECIPE_NOTICE_BIT;
    }
    return 0;
}
