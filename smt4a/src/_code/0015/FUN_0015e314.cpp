/* NON_MATCHING: 20 lines. The file table is laid out by nw::snd's SoundDataManager::CreateTable (a plain static
 * helper, which gives retail's pair-unrolled clear loop); retail keeps the zero in r6 (end's register) and the
 * constant 4 in r8, where armcc uses r8/r9 and saves sl too. */
#include "common.h"
#include "classes/ObjectCommandRequests.h"

struct ObjectCounterTable {
    u32 count;
    u32 values[1];
};

struct ObjectCounterTableOwner {
    u8 unk00[0x0c];
    struct {
        u32 unk00;
        u32 resource;
    } binding;                         /* 0x0c */
    u8 unk14[0x204];
    ObjectCounterTable *counters;       /* 0x218 */
};
extern "C" {
u32 FUN_00194f94(u32 resource);
void FUN_00300154(void *binding, s32 value); /* virtual setter: stores the word at +4 */

/* nw::snd's SoundDataManager::CreateTable(void **buffer, const SoundArchive *, void *endp), a member of the
 * library's own source: lays the file table out at *buffer and advances it. */
static bool createCounterTable(ObjectCounterTableOwner *owner, void **buffer, u32 resource, void *end)
{
    u32 requiredBytes = 4 + FUN_00194f94(resource) * sizeof(u32);
    u32 address = (u32)*buffer + requiredBytes;
    void *tableEnd = (void *)((address + 3) & ~3u);
    if ((s32)((u32)tableEnd - (u32)end) > 0)
        return false;

    owner->counters = (ObjectCounterTable *)*buffer;
    *buffer = tableEnd;
    owner->counters->count = FUN_00194f94(resource);
    for (u32 i = 0; i < owner->counters->count; i++)
        owner->counters->values[i] = 0;
    return true;
}

/* Initialize caller-provided counter storage and enqueue its resource binding. */
u32 FUN_0015e314(ObjectCounterTableOwner *owner, u32 resource, void *buffer, u32 bytes)
{
    void *end = (u8 *)buffer + bytes;
    void *cursor = buffer;
    if (!createCounterTable(owner, &cursor, resource, end))
        return 0;
    FUN_00300154(&owner->binding, resource);
    ObjectCommandQueue *queue = objectCommandQueueGet();
    ObjectCommand *command = objectCommandBegin(queue, 5);
    command->kind = 0x32;
    command->owner = (u32)owner;
    listAppendNode(queue, command);
    return 1;
}
}
