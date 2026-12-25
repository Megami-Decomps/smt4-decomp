/* NON_MATCHING: register allocation (retail keeps the second first-list flag in sl and the offset in r7) and the
 * rebased pair is stored with stm instead of strd. */
#include "common.h"
#include "AsdSDK/Source/Gfx/AsdGfxContext.h"
#include <string.h>

#define ASD_CMD_SNAPSHOT_MAGIC 0x42454344 /* "DCEB" */
#define ASD_CMD_SNAPSHOT_VERSION 0x10000
#define ASD_CMD_RECORD_LIST 1

/* unit-local: a saved piece of a command buffer, its bytes followed by the records that reference them */
struct AsdCmdSnapshot {
    /* 0x00 */ u32 magic;
    /* 0x04 */ u32 version;
    /* 0x08 */ u32 byteCount;
    /* 0x0C */ s32 recordCount;
    /* 0x10 */ u8 commands[1];
};

/* Writes `byteCount` command bytes from `offset` and `recordCount` records from `firstRecord` to `snapshot`,
 * rebasing the records' command pointers to the saved bytes. */
extern "C" void asdGxCommandBufferSaveSnapshot(AsdCmdBuffer *buffer, u32 offset, u32 byteCount, s32 firstRecord, s32 recordCount,
                             AsdCmdSnapshot *snapshot)
{
    bool noListSeen = true;
    for (s32 i = 0; i < recordCount; i++) {
        if (buffer->entries[firstRecord + i].kind == ASD_CMD_RECORD_LIST && noListSeen)
            noListSeen = false;
    }
    if (snapshot != NULL) {
        snapshot->magic = ASD_CMD_SNAPSHOT_MAGIC;
        snapshot->version = ASD_CMD_SNAPSHOT_VERSION;
        snapshot->byteCount = byteCount;
        snapshot->recordCount = recordCount;
        bool isFirstList = true;
        memcpy(snapshot->commands, buffer->start + offset, byteCount);
        memcpy(snapshot->commands + byteCount, &buffer->entries[firstRecord], recordCount * sizeof(AsdCmdRecord));
        AsdCmdRecord *record = reinterpret_cast<AsdCmdRecord *>(snapshot->commands + byteCount);
        for (s32 i = 0; i < recordCount; i++, record++) {
            if (record->kind == ASD_CMD_RECORD_LIST) {
                if (isFirstList) {
                    isFirstList = false;
                    record->byteCount -= buffer->start + offset - static_cast<const u8 *>(record->commands);
                    record->commands = NULL;
                } else {
                    record->commands = reinterpret_cast<const void *>(
                        static_cast<const u8 *>(record->commands) - (buffer->start + offset));
                }
            }
            record->done.runCallback = 0;
            record->done.resetState = 0;
        }
    }
}
