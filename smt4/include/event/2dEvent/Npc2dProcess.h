/* event/2dEvent/Npc2d.cpp: the process start its NPC portrait and texture creators share. */
#ifndef EVENT_2DEVENT_NPC2DPROCESS_H
#define EVENT_2DEVENT_NPC2DPROCESS_H

#include "event/NpcTextureWork.h"
#include "AsdSDK/Source/Sys/Kernel/AsdProcess.h"

extern "C" {
extern const s8 DAT_00403570[]; /* the process name */
void FUN_002db92c(u32 process);
}

/* Registers `work`'s process with its per-frame step and the shared end callback, which releases the textures and
 * frees the work. All five creators end with it. A plain static, as in the original file: `static __inline` gives
 * another order of the two callbacks in the literal pool. */
static u32 npc2dCreateProcess(NpcTextureWork *work, AsdProcUpdateFunc update)
{
    return asdProcessCreateSimple(DAT_00403570, 2, 0, 0, update, FUN_002db92c, (u32)work);
}

#endif
