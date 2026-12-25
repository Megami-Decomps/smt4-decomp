/* NON_MATCHING: names only: the four element constructors (empty functions) are FUN_0034b144,
 * objectPoolEmptyCallback, FUN_0034ad90 and FUN_0034bc70 in the image's symbols. */
#include "nn/os/WaitTimeSpans.h"

/* The map's collision tables as their file constructs them: records with empty out-of-line constructors, then the
 * number in use (FUN_002e039c, regionFindRecord, mapSelectContainingRegions and FUN_002d4fa0 name the fields). */
struct MapZoneStorage {
    MapZoneStorage();
    u8 unk00[0x20];
};
struct MapFloorStorage {
    MapFloorStorage();
    u8 unk00[0x1c];
};
struct MapSelectionStorage {
    MapSelectionStorage();
    u8 unk00[0x7c];
};
struct MapBoundsStorage {
    MapBoundsStorage();
    u8 unk00[0x1c];
};
template <class T, int N> struct MapRecordTable {
    T records[N];
    s32 count;
};

extern "C" {

/* The file's static initialiser constructs these. */
MapRecordTable<MapZoneStorage, 144> DAT_004be698;
MapRecordTable<MapFloorStorage, 256> g_regionTable;
MapRecordTable<MapSelectionStorage, 32> DAT_004c14a0;
MapRecordTable<MapBoundsStorage, 128> DAT_004c2424;

} /* extern "C" */
