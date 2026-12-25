/* The recorded graphics commands gfxReplayRecordedCommands (smt4) and FUN_001963e0 (smt4a)
 * replay, and the GSP command builders they call. */
#ifndef ASDSDK_SOURCE_GFX_ASDGFXREPLAY_H
#define ASDSDK_SOURCE_GFX_ASDGFXREPLAY_H

#include "common.h"
#include "AsdSDK/Source/Gfx/AsdGfxContext.h"

/* The packed transfer options a type 3 command records (its `e` word). */
struct RecordedTransferOptions {
    u32 inputFormat : 3;
    u32 outputFormat : 3;
    u32 flipVertical : 1;
    u32 scaling : 2;
    u32 blockMode32 : 1;
    u32 outputTiled : 1;
    u32 keepTiled : 1;
    u32 : 20;
};

/* The recorded render-state command carried by a graphics queue entry. */
struct RenderCommand {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u8 last;   /* 1: ends the replay */
    /* 0x03 */ u8 unk03;
    /* 0x04 */ u32 a;
    /* 0x08 */ u32 b;
    /* 0x0C */ u32 c;
    /* 0x10 */ u32 d;
    union {
        /* 0x14 */ u32 e;
        /* 0x14 */ RecordedTransferOptions transferOptions;   /* type 3 */
    };
    /* 0x18 */ u32 f;
};
typedef char RenderCommandSizeCheck[sizeof(RenderCommand) == sizeof(AsdCmdRecord) ? 1 : -1];

/* The display-transfer flags word gxAddDisplayTransferCommand takes. */
struct DisplayTransferFlags {
    u32 flipVertical : 1;   /* bit 0 */
    u32 outputTiled : 1;    /* bit 1 */
    u32 crop : 1;           /* bit 2: the destination is smaller than the source */
    u32 : 2;
    u32 keepTiled : 1;      /* bit 5 */
    u32 : 2;
    u32 inputFormat : 3;    /* bits 8-10 */
    u32 : 1;
    u32 outputFormat : 3;   /* bits 12-14 */
    u32 : 1;
    u32 blockMode32 : 1;    /* bit 16 */
    u32 : 7;
    u32 scaling : 2;        /* bits 24-25 */
    u32 : 6;
};

extern "C" {
void gxAddDisplayTransferCommand(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void gxAddMemoryFillCommand(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h);
void gxAddTextureCopyCommand(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h);
}

#endif
