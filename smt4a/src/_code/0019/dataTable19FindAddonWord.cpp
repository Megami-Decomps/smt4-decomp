#include "gamedata/DataTable.h"
#include "gamedata/DataTableAccess_Smt4a.h"
#include "addon/AocSystemA.h"
#include "addon/PackageWordTable.h"

extern "C" {
// Looks up a one-based record in addon data, then falls back to its table-0x19 section.
u32* dataTable19FindAddonWord(TableRequest* request, u32 index)
{
    if (request->section == 0) {
        return NULL;
    }
    u32* record = aocPackageFindWordForRecord(g_aocSystem, request, index);
    if (record == NULL) {
        WordTable* table = static_cast<WordTable*>(dataTableGetEntries(dataTableGet(0x19, request->section)));
        u32* entries = reinterpret_cast<u32*>(table + 1);
        record = entries + index - 1;
    }
    return record;
}
}
