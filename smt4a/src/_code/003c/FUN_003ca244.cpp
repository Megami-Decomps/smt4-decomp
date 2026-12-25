/* NON_MATCHING: registers only (12 lines): retail keeps the compared item in sl and the quantity in ip, swapped
 * here. Declaring `offset` before `quantity` removes the difference, but no evidence supports that order. */
#include "map/mapDepart.h"
#include "kernel/jyoucyuGetTableEntry.h"
#include "map/MapDepartItems.h"
#include "map/MapDepartJobWorkA.h"

extern "C" {
extern MapDepart *g_mapDepart;
s32 itemGetTable8Sub3Value(s32 item);

/* Collapse repeated collected items into a stable list with quantities and source attributes. */
void FUN_003ca244(void)
{
    MapDepartJobWorkA *owner;
    s32 index;
    s32 count;
    s32 quantity;
    s32 offset;

    owner = (MapDepartJobWorkA *)g_mapDepart;
    s16 ids[16] = {};
    u8 attributes[16] = {};
    for (index = 0; index < DAT_005f1d74.sourceCount; ++index) {
        ids[index] = (s16)DAT_005f1d74.sourceIds[index];
        attributes[index] = DAT_005f1d74.sourceAttributes[index];
    }
    count = 0;
    for (index = 0; index < DAT_005f1d74.sourceCount; ++index) {
        if (ids[index] != 0) {
            quantity = 1;
            for (offset = 1; offset < DAT_005f1d74.sourceCount - index; ++offset) {
                if (ids[index + offset] != 0 && ids[index + offset] == ids[index]) {
                    ids[index + offset] = 0;
                    attributes[index + offset] = 0;
                    quantity++;
                }
            }
            DAT_005f1d74.ids[count] = ids[index];
            DAT_005f1d74.attributes[count] = attributes[index];
            DAT_005f1d74.quantities[count] = (s16)quantity;
            if (itemGetTable8Sub3Value(DAT_005f1d74.ids[count]) != 0)
                owner->flaggedItemCount++;
            count++;
        }
    }
    DAT_005f1d74.count = (s16)count;
    for (index = 0; index < DAT_005f1d74.count; ++index)
        jyoucyuGetTableEntry(0);
}
}
