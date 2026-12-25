#include "common.h"
#include "shard/W5_W5Match7_SelectedRecord.h"

struct ResultListEntry {
    u8 unk00[0x20];
    u8 flags; // 0x20
    u8 kind; // 0x21
    u8 unk22[0x32];
    u16 firstId; // 0x54
    u16 secondId; // 0x56
};
struct ResultList {
    u8 unk00[0x7e8];
    s32 count; // 0x7e8
    ResultListEntry *entries[64]; // 0x7ec
    s32 labels[64]; // 0x8ec
};

// Append the result entry and cache its label id while the fixed label bank has room.
extern "C" void resultGetListEntryLabel(ResultList *list, ResultListEntry *entry, s32 mode)
{
    if (entry == NULL)
        return;
    list->entries[list->count] = entry;
    s32 index = list->count;
    if (index < 64) {
        s32 label = -1;
        switch (entry->kind) {
        case 1:
            if (mode == 1 && entry->flags == 0xff) {
                label = 0x1b59;
                break;
            }
            if (mode == 3 && entry->flags == 0xff) {
                label = 0x1b59;
                break;
            }
            /* fall through */
        case 2:
            label = 0x1b5a;
            break;
        case 3:
            label = 0x1b5e;
            break;
        case 4:
            label = 0x1b5f;
            break;
        case 5:
            if (dataTableHasMatchingEntry35(entry->secondId))
                label = 0x1bc6;
            break;
        case 6:
            label = 0x1b5c;
            break;
        case 9:
            if (dataTableHasMatchingEntry35(entry->firstId))
                label = 0x1bc6;
            break;
        case 10:
            label = 0x1bc8;
            break;
        }
        if (mode == 3) {
            if (entry->flags == 5)
                label = 0x1b5c;
            else if (entry->flags == 1)
                label = 0x1bc8;
        }
        list->labels[index] = label;
    }
    ++list->count;
}
