/* NON_MATCHING: readable rewrite compiles (211 vs 213 rows); register allocation of the action context and flag constants differs */
#include "common.h"
#include "battle/BtlUnitTarget.h"
#include "battle/BtlMainAccess.h"

struct ActionTarget {
    u8 unk00[0x50];
    u32 flags;                  // 0x50, bit 10: boosted
    u8 unk54[0x0e];
    s16 listedId;               // 0x62
};

struct ActionActor {
    u32 flags;                  // 0x00, bit 4: player side
    u8 unk04[0x68];
    s16 unk6c;
    s16 actionId;               // 0x6e
    u8 unk70[0x156];
    u16 status;                 // 0x1c6, bit 3: immune
};

struct ActionSlotRow {          // 10-byte rows from 0x9d4 of the action
    u16 minPower;               // +0
    u16 value;                  // +2
    u8 unk04[6];
};

struct ActionContext {
    u8 unk00[0x20];
    ActionActor* actor;         // 0x20
    ActionTarget* target;       // 0x24
    u8* source;                 // 0x28
};

struct BattleSide {
    u8 unk00[0x88];
    u32 phase;                  // 0x88
    u8 unk8c[0x2c];
    s32 mode;                   // 0xb8
};

extern "C" {

void btlShowListedActionMessage(s32* battle, ActionContext* ctx, s32 id, s32 value, s32 arg); // declcheck: local (kept as drafted until this unit is rewritten)
u32 btlSelectSurvivalSkill(u32 listedId); // declcheck: local (kept as drafted until this unit is rewritten)
void frameRangeExtend(s32* battle, ActionContext* ctx, s32 id, s32 a, s32 b, s32 c); // declcheck: local (kept as drafted until this unit is rewritten)
void btlUnitChangeTargetHp(s32* battle, ActionContext* ctx, s32 id, s32 amount); // declcheck: local (kept as drafted until this unit is rewritten)
void actionCreateKindSeventeen(s32 kind, ActionContext* ctx, s32 arg);
void btlQueueKeyedScalarReflectAction(s32 a, ActionContext* ctx, s32 b, s32 c, s32 d, s32 e, s32 f); // declcheck: local (kept as drafted until this unit is rewritten)
void btlQueueHit(s32 kind, ActionContext* ctx, ActionTarget* target, s32 a, s32 amount, s32 b, s32 c, s32 d, s32 e, // declcheck: local (kept as drafted until this unit is rewritten)
                  s32 f, s32 g, u8 h, s32 i, s32 j, s32 k, s32 l, s32 m, s32 n, s32 o, s32 p, s32 q, s32 r, s32 s, s32 t, s32 u);
void btlQueueHeal(s32 kind, ActionContext* ctx, ActionTarget* target, s32 a, u32 value, s32 b, s32 c, s32 d, u32 e, u32 f, u32 g, s32 h, s32 i); // declcheck: local (kept as drafted until this unit is rewritten)
s32 btlScriptUnitIsIncapacitated(s32 battle); // declcheck: local (kept as drafted until this unit is rewritten)

// Applies a heal/damage change of `amount` to the target and queues its effects; returns
// whether the target was left needing a follow-up message.
u8 FUN_003cfe14(s32* battle, ActionContext* ctx, s32 amount)
{
    u32 value = 0xffffffff;
    u8 result = 0;
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(ctx->actor) + 200) = 0;
    s32 affinity = btlSelectSurvivalSkill(ctx->target->listedId);
    if (affinity > 0 && amount > 0 && amount >= (s32)reinterpret_cast<ActionSlotRow*>(reinterpret_cast<u8*>(ctx) + ctx->target->listedId * 10 + 0x9d4)->minPower) {
        if (affinity != 2) {
            if (affinity == 1) value = 1;
        } else if ((ctx->actor->status & 8) == 0) {
            value = reinterpret_cast<ActionSlotRow*>(reinterpret_cast<u8*>(ctx) + ctx->target->listedId * 10 + 0x9d4)->value;
        } else {
            value = 1;
        }
        actionCreateKindSeventeen(0x1e, ctx, ctx->actor->actionId);
        btlMarkSurvivalSkillsUsed(ctx->target->listedId);
    }
    btlUnitChangeTargetHp(battle, ctx, ctx->target->listedId, -amount);
    s32 followUp = btlUnitTargetIsDefeated((BtlMainState **)battle, (BtlUnit *)ctx, ctx->target->listedId);
    if (followUp != 0)
        result = 1;
    if ((s32)value > 0) {
        result = 0;
    } else if (result && (ctx->actor->flags & 0x10) != 0 && reinterpret_cast<BattleSide*>(*battle)->mode == 1) {
        reinterpret_cast<BattleSide*>(*battle)->phase = 0xd;
    }
    u32 a = 0xffffffff, b = 0xffffffff, c = 0xffffffff;
    if ((ctx->actor->flags & 0x10) == 0) {
        a = 0;
        b = 0xb;
    }
    if (btlScriptUnitIsIncapacitated(*battle) == 0) c = 0;
    btlQueueHit(10, ctx, ctx->target, 0, amount, -1, -1,
                 reinterpret_cast<ActionSlotRow*>(reinterpret_cast<u8*>(ctx) + ctx->target->listedId * 10 + 0x9d4)->minPower,
                 *reinterpret_cast<s16*>(ctx->source + 0xea), 0, 0, result, 0, 1, 0, 0x1e, 0, a, c, b, -1, 1, 0, 1, 1);
    btlQueueKeyedScalarReflectAction(10, ctx, 0x1000185, 0, 0, 0, 0);
    if ((s32)value >= 0) {
        btlQueueHeal(0x1e, ctx, ctx->target, 0, value, -1, -1, 0, a, c, b, 0, 1);
        btlQueueKeyedScalarReflectAction(0x1e, ctx, 0x10001c5, 0, 1, 0, 0);
    }
    if (result != 0) {
        if ((ctx->target->flags & 0x400) != 0) {
            frameRangeExtend(battle, ctx, ctx->target->listedId, 10, 0x3c, 0x3c);
            btlShowListedActionMessage(battle, ctx, ctx->target->listedId, 0x46, 0);
        } else {
            frameRangeExtend(battle, ctx, ctx->target->listedId, 10, 0x1e, 0x1e);
            btlShowListedActionMessage(battle, ctx, ctx->target->listedId, 0x28, 0);
        }
    } else {
        frameRangeExtend(battle, ctx, ctx->target->listedId, 10, 0x1e, 0x1e);
    }
    return result;
}

} /* extern "C" */
