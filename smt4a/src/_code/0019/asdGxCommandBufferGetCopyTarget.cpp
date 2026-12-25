/* NON_MATCHING: the 7th argument (4th word on the stack; the 6th is unused) is passed through VFP (vldr/vstr) in the build but through r7 (ldr, stm sp, {r5, r7}) in retail, which also keeps the loop id in r8; the hash chain walk and the copy-target address now match. */
#include "AsdSDK/Source/Gfx/Model/AsdModel.h"

extern "C" {
extern u8 *g_commandBufferCursor;

void asdGxCommandBufferSaveSnapshot(AsdCmdBuffer *buffer, u32 first, AsdCmdRecord *entries, u32 second, s32 index, u32 third);

/* Finds the command buffer named `handle`, records how much of it has been written when it is the active one,
 * then passes on the command record entries[index]; returns the address of that record's copy target. */
void *asdGxCommandBufferGetCopyTarget(u32 handle, u32 first, AsdCmdRecord *entries, u32 second, s32 index, u32 unused, u32 third)
{
    void *target = &entries[index].unk10;
    CommandBufferHandleNode *node = g_asdGfxContext.buffers[handle & 31];

    if (node != NULL) {
        u32 id;
        do {
            id = node->buffer.unk00;
            if (id != handle) {
                node = node->next;
            }
        } while (id != handle && node != NULL);
    }
    if (g_asdGfxContext.cmdBuffer == &node->buffer) {
        node->buffer.writeOffset = g_commandBufferCursor - node->buffer.start;
    }
    asdGxCommandBufferSaveSnapshot(&node->buffer, first, entries, second, index, third);
    return target;
}

} /* extern "C" */
