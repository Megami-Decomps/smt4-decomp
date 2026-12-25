#include "shard/Shard004F.h"

extern "C" {

extern u32 textureCacheGetDirection(void);

u8 btlEffectTransitionTexturesReady(void)
{
    return textureCacheGetDirection() != 0;
}

} /* extern "C" */
