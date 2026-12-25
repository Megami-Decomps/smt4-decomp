#ifndef UI_PARTY_GRID_INDEX_H
#define UI_PARTY_GRID_INDEX_H

#include "code/Code002a.h"
#include "code/Code002a_VariantA.h"
#include "ui/GridNavigation.h"

/* The item under the cursor of a four-column list that scrolls by rows: the cursor column plus the row's first item. */
static __inline s32 partyGridGetCursorIndex(GridNavigation *grid)
{
    return listCursorGetRowOfChildIfUnblocked(grid) + listCursorGetRowIfUnblocked(grid) * 4;
}

#endif
