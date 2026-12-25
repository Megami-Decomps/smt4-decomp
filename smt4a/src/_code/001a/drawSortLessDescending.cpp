/* NON_MATCHING: only the two priority reads: retail reads the left one into r1 first and the right one into r0. */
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
        if (left->depth < right->depth) {
            return true;
        }
        return false;
    }
    if (order < 0) {
        return true;
    }
    return false;
}

} /* extern "C" */
