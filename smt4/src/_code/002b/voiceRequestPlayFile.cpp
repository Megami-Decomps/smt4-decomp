/* NON_MATCHING: 4 lines: the inlined free-slot search scales the slot index into r2 where retail uses r0 (the same
 * search as in the Apocalypse twin). */
#include <stdio.h>
#include "code/Code002b.h"
#include "sound/VoiceLoadQueue.h"

extern "C" {
void rt_aeabi_memclr(void *memory, u32 size);
s32 jyoucyuGetTableEntry(u32 index);
s32 eventIsSkipping(void);
char *libc_strcat(char *destination, const char *source);
char *libc_strcpy(char *destination, const char *source); // declcheck: local (the shared header keeps the decompiler's word-pointer view)
u32 FUN_00126468(void);

/* Reserves a voice request slot and schedules voice `id`'s wave file with its two gains; returns the slot, or -1
 * when nothing can be requested. */
s32 voiceRequestPlayFile(u32 group, u32 id, u8 volume, u8 flags, f32 leftGain, f32 rightGain)
{
    u32 failure = (u32)-1;
    char path[64], directory[64], number[64];
    rt_aeabi_memclr(path, sizeof(path));
    rt_aeabi_memclr(directory, sizeof(directory));
    rt_aeabi_memclr(number, sizeof(number));
    if (jyoucyuGetTableEntry(1) != 0)
        return failure;
    if (eventIsSkipping() != 0)
        return failure;
    if (g_soundObjectTable.disabled != 0 || volume == 0)
        return failure;
    sprintf(directory, "snd/voice/");
    sprintf(number, "%06d", (s32)id);
    libc_strcat(directory, number);
    sprintf(path, "%s.bcwav", directory);
    FUN_00126468();
    VoiceLoadQueue *queue = &g_soundObjectTable;
    s32 index = findFreeVoiceLoadRequest(queue);
    if (index == -1)
        return failure;
    VoiceLoadRequest *request = queue->at(index);
    if (request == NULL)
        return failure;
    request->status = 0;
    request->flags = flags;
    request->state = 1;
    request->id = id;
    request->group = group;
    request->gains[0] = leftGain;
    request->gains[1] = rightGain;
    request->volume = volume;
    libc_strcpy(request->path, path);
    asdLoadFileAsyncDefault((u32)path, 0, 3, (u32)workCommandArm, (u32)request);
    return index;
}
}
