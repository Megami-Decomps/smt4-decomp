#include "common.h"

extern "C" {

extern int textureCacheGetDirection(void);

u8 btlEffectTransitionTexturesReady(void)
{
    return textureCacheGetDirection() != 0;
}

} /* extern "C" */
