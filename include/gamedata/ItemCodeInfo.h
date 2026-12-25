#ifndef GAMEDATA_ITEM_CODE_INFO_H
#define GAMEDATA_ITEM_CODE_INFO_H
#include "common.h"
#include <stddef.h>
#include "net/ECardParameters.h"

/* An item resource: its id and its key/value attributes (the same parameter table an eCard response carries,
 * searched with findECardParameter). */
struct ItemPropertyResource {
    u8 unk00[0x10];
    const u32 *id; // 0x10
    u32 contentMode; // 0x14
    ECardParameters attributes; // 0x18
};
struct ItemCodeInfo {
    u32 id;
    char code[32];
};
typedef char ItemPropertyResourceLayoutCheck[sizeof(ItemPropertyResource) == 0x20 &&
    offsetof(ItemPropertyResource, attributes) == 0x18 ? 1 : -1];
typedef char ItemCodeInfoSizeCheck[sizeof(ItemCodeInfo) == 0x24 ? 1 : -1];
#endif
