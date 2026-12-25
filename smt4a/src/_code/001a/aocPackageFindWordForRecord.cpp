#include "addon/aocMain.h"
#include "addon/AocPackage.h"
#include "addon/AocSystemA.h"
#include "addon/PackageWordTable.h"
#include "gamedata/DataTable.h"
#include "gamedata/DataTable25Apocalypse.h"
#include "gamedata/DataTableAccess_VariantA.h"

extern "C" {
/* Finds the loaded add-on package whose kind-11 table holds `request` and returns that
 * package's word for it, or NULL when no package holds the record. */
u32 *aocPackageFindWordForRecord(AocSystemA *system, TableRequest *request, u32 index)
{
    for (s32 i = 0; i < system->packageCount; i++) {
        AocPackage *package = &system->packages[i];
        if (packageEntryIsLoaded(package)) {
            AocPackageDirectoryEntry *names = packageEntryGetDirectory(package);
            u32 fileCount = packageEntryGetFileCount(package);
            for (u32 j = 0; j < fileCount; j++) {
                if (names[j].kind == 11) {
                    u32 data = reinterpret_cast<u32>(package->files[j].data);
                    void *table = dataTableFileGetTable(data, 0);
                    DataTable25RecordA *records = (DataTable25RecordA *)dataTableGetEntries(table);
                    s32 count = dataTableGetCount(table);
                    for (s32 k = 0; k < count; k++) {
                        if (&records[k] == (DataTable25RecordA *)request) {
                            WordTable *words = (WordTable *)dataTableGetEntries(
                                dataTableFileGetTable(data, request->section));
                            u32 *entries = (u32 *)(words + 1);
                            return entries + index - 1;
                        }
                    }
                }
            }
        }
    }
    return NULL;
}

} /* extern "C" */
