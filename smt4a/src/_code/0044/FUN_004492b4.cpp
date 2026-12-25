#include "shard/Shard0044.h"
#include <algorithm>

/* Empties the three arrays of cached pointers. */
extern "C" void FUN_004492b4(MaterialFlagArrays *arrays)
{
    std::fill(arrays->first.begin, arrays->first.end, static_cast<void *>(NULL));
    std::fill(arrays->second.begin, arrays->second.end, static_cast<void *>(NULL));
    std::fill(arrays->third.begin, arrays->third.end, static_cast<void *>(NULL));
}
