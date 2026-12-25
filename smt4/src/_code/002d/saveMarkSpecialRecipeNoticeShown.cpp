#include "gamedata/SpecialRecipeFlags.h"

/* Marks the special recipe's notice as shown. */
extern "C" void saveMarkSpecialRecipeNoticeShown(s32 recipe)
{
    u8 *flag = specialRecipeFlagByte(recipe);
    if (flag != NULL) {
        *flag |= SPECIAL_RECIPE_NOTICE_SHOWN;
    }
}
