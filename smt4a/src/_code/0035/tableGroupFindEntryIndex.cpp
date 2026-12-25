/* NON_MATCHING: the builtin strcmp unrolls the search in pairs and the layout matches retail; remaining: retail computes the
 * section pointer inside the search loop (add r7; ldr [r7]), needs no null test of it and re-indexes the table for the
 * data offset, where armcc indexes the kind directly and forms (and tests) the pointer after the loop. */
#include "gamedata/TableGroup.h"
#include <string.h>


/* Finds a name in the group's fixed-width name section (the first section of kind 0): its index, or -1. */
extern "C" s32 tableGroupFindEntryIndex(TableGroupHeader *table, const char *name)
{
    if (table == NULL) {
        return -1;
    }
    TableGroupSection *sections = table->sections;
    TableGroupSection *section = NULL;
    for (s32 sectionIndex = 0; sectionIndex < table->sectionCount; ++sectionIndex) {
        if (sections[sectionIndex].kind == 0) {
            section = &sections[sectionIndex];
            break;
        }
    }
    if (section == NULL) {
        return -1;
    }
    const char (*names)[0x20] = reinterpret_cast<const char (*)[0x20]>(
        reinterpret_cast<const u8 *>(table) + section->dataOffset);
    if (names == NULL) {
        return -1;
    }
    for (s32 index = 0; index < section->count; ++index) {
        if (strcmp(names[index], name) == 0) {
            return index;
        }
    }
    return -1;
}
