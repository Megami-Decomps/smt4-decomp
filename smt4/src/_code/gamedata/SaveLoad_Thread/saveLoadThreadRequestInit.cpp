/* NON_MATCHING: 28 lines (fields stored in the Apocalypse twin's order): the build parks the stack argument `size`
 * in s16 (vpush d8) where retail keeps it in r4 until the request pointer moves there after the stm. */
#include "gamedata/SaveLoadThreadRequest.h"
#include "shard/Sys43e310.h"
#include "AsdSDK/AsdDebug.h"
#include "AsdSDK/Source/Sys/File/AsdLoadFile.h"

extern "C" {
extern const char DAT_00404290[];
extern const char DAT_004042ac[];
void *asdMemoryAlloc(u32 heap, u32 alignment, u32 flags, u32 bytes, u32 clear);

// Initialize a save/load request and start loading its interface resources.
void saveLoadThreadRequestInit(u8 kind, u32 file, u32 slot, void *payload, u32 size)
{
    asdDebugTrace("c:\\SMT4\\XRD686\\sdds4\\Patch\\gamedata\\SaveLoad_Thread.cpp", 254);
    SaveLoadThreadRequest *request = (SaveLoadThreadRequest *)asdMemoryAlloc(0x100, 0x100, 0, sizeof(SaveLoadThreadRequest), 1);
    g_saveLoadThread.request = request;
    request->kind = kind;
    request->firstResult = -1;
    request->file = file;
    request->secondResult = -1;
    request->slot = slot;
    request->payload = payload;
    request->payloadSize = size;
    request->step = 0;
    request->script = NULL;
    request->messageFile = NULL;
    request->modelFile = NULL;
    asdLoadFileAsyncSimple(DAT_00404290, reinterpret_cast<u32 *>(&request->messageFile), 0);
    if (request->modelFile == NULL) {
        asdLoadFileAsyncSimple(DAT_004042ac, reinterpret_cast<u32 *>(&request->modelFile), 0);
    }
    g_saveLoadThread.result = -1;
    g_saveLoadThread.unk02 = 0;
    g_saveLoadThread.unk03 = 0;
}
}
