#include "classes/WordVector.h"
#include <algorithm>

/* Empties the three arrays of cached pointers. */
extern "C" void FUN_00156a90(CursorFlagLists *arrays)
{
    std::fill(arrays->first.begin, arrays->first.end, static_cast<void *>(NULL));
    std::fill(arrays->second.begin, arrays->second.end, static_cast<void *>(NULL));
    std::fill(arrays->third.begin, arrays->third.end, static_cast<void *>(NULL));
}
