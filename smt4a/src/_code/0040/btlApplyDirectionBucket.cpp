#include "battle/BtlMainAccess.h"
#include "battle/BtlSideLimits.h"
#include "battle/btlMain.h"
#include "map/MapVector.h"

struct BattleDirectionEntry {
    /* 0x00 */ u8 unk00[8];
    /* 0x08 */ u32 handle;
    /* 0x0c */ u8 unk0c[0x18];
    /* 0x24 */ s16 x;
    /* 0x26 */ s16 y;
    /* 0x28 */ u32 kind;
    /* 0x2c */ u32 flags;
};

struct BattleCameraAngle {
    /* 0x000 */ u8 unk000[0x58c];
    /* 0x58c */ u32 centerBits;
};

extern "C" {
extern BtlAuxA *g_btlAux; // declcheck: local (the shared declaration does not compile here or changes this unit)
extern BattleCameraAngle *g_btlCamera;
MapVector btlApplyDirectionBucketEffect(BtlAuxA *, u32 kind, s32 x, s32 y);
void btlQueueActionMessage(u32 unused, u32 handle, u32 flags, s32 a, s32 b, s32 direction, s32 c); // declcheck: local (the shared declaration does not compile here or changes this unit)

// Choose one of five facing buckets using fixed or camera-relative angle thresholds.
void btlApplyDirectionBucket(u32 unused, BattleDirectionEntry *entry)
{
    u32 kind = entry->kind;
    s32 x = entry->x;
    s32 y = entry->y;
    u32 flags = entry->flags;
    f32 angle = btlApplyDirectionBucketEffect(g_btlAux, kind, x, y).x;
    btlGetMainState();
    s32 direction;
    switch (kind) {
    case 2:
    case 5:
    case 8:
    case 9:
    case 12:
        if (btlIsBelow(angle, -0.99f - 1.975f))
            direction = 5;
        else if (btlIsBelow(angle, -0.99f))
            direction = 4;
        else if (btlIsAbove(angle, 2.94f))
            direction = 1;
        else if (btlIsAbove(angle, 2.94f - 1.975f))
            direction = 2;
        else
            direction = 3;
        break;
    case 6:
    case 7:
    case 11:
        direction = 3;
        break;
    default:
        const f32 farLeft = -17.0f; /* the outer left limit, relative to the camera's center angle */
        union { u32 bits; f32 value; } word;
        word.bits = g_btlCamera->centerBits;
        f32 center = word.value;
        if (btlIsBelow(angle, center + farLeft))
            direction = 5;
        else if (btlIsBelow(angle, center + -9.0f))
            direction = 4;
        else if (btlIsAbove(angle, center + 17.0f))
            direction = 1;
        else if (btlIsAbove(angle, center + 9.0f))
            direction = 2;
        else
            direction = 3;
        break;
    }
    btlQueueActionMessage(0, entry->handle, flags, 0, 0, direction, 0);
}
}
