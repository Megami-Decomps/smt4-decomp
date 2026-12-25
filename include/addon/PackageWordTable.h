/* The word tables of data table 0x19 and of the kind-11 add-on package files (Apocalypse). */
#ifndef ADDON_PACKAGEWORDTABLE_H
#define ADDON_PACKAGEWORDTABLE_H

#include "common.h"

struct AocSystemA;

/* The table-25 record a lookup is made for; `section` selects its word table. */
struct TableRequest {
    u8 unk00[0x26]; // 0x00
    u8 section;      // 0x26
};

struct WordTable {
    u32 count;      // 0x00
};

extern "C" {
/* The one-based word `index` of the add-on package that holds `request`, or NULL. */
u32 *aocPackageFindWordForRecord(AocSystemA *system, TableRequest *request, u32 index);
}

#endif
