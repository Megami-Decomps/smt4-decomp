/* NON_MATCHING: retail reads the two priorities into r1/r0 (here r0/r2) and tests the name order
 * with branches around a shared `return true` block; armcc turns `order < 0` into a shift here. */
#include <string.h>
#include "gfx/DrawSortEntry.h"

extern "C" {

bool drawSortLessDescending(const DescendingCompare *compare, const SortEntry *left, const SortEntry *right)
{
    s32 leftPriority = left->piece->flags & 0xff;
    s32 rightPriority = right->piece->flags & 0xff;
    if (leftPriority > rightPriority) {
        return false;
    }
    if (leftPriority < rightPriority) {
        return true;
    }
    s32 order = strcmp(left->material->name, right->material->name);
    if (order == 0) {
        return left->depth < right->depth;
    }
    return order < 0;
}

} /* extern "C" */
