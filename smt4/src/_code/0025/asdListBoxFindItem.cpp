/* NON_MATCHING: 2 lines: retail copies the id into r4 before it clears the result in r5, the build after. The search
 * starts from the job, as asdListBoxGetSelectedItemId's does (it fetches the work again before walking the list). With
 * the id taken as `const u32 &` both games are IDENTICAL, but nothing else shows a reference. */
#include "AsdSDK/Source/Util/AsdListBox.h"
#include "shard/JobWork.h"
#include "shard/W6_W6Match2_GeometryResources.h"

/* Finds the node of the list box's model whose item has the requested id. */
static __inline AsdListNode* listBoxFindNode(u32 job, u32 id)
{
    AsdListBoxModel* model = (AsdListBoxModel *)jobGetWork(job);
    for (AsdListNode* node = model->items.first; node != NULL; node = node->next) {
        if (((AsdListBoxItem*)node->item)->id == id)
            return node;
    }
    return NULL;
}

/* Looks up a list-box item by its id. */
extern "C" AsdListBoxItem* asdListBoxFindItem(u32 job, u32 id)
{
    AsdListBoxItem* item = NULL;
    AsdListNode* node = listBoxFindNode(job, id);
    if (node != NULL)
        item = (AsdListBoxItem*)node->item;
    return item;
}
