/* NON_MATCHING: 8 lines, registers only: in the confirm-mask test retail loads confirmAlt's low word into ip and
 * confirm's high word into r9 (swapped here). The cases are in retail's block order (15, 17, 20, 6, 19: case 15's
 * call branches into case 6's copy) and the unit is read through command->unit at each use. */
#include "common.h"
#include "shard/W6_W6Match3_BattleTiming.h"
#include "shard/W6_W6Match5_UnitCategory.h"
#include "battle/BtlUiGlobal.h"

extern "C" {

typedef struct BtlSkill {
    /* 0x00 */ u8 unk00[0x6A];
    /* 0x6A */ s16 animation;
} BtlSkill;

/* The acting unit (observed fields). */
typedef struct BtlInputUnit {
    /* 0x000 */ u64 input;              /* buttons held this frame */
    /* 0x008 */ u8 unk008[0x32C];
    /* 0x334 */ s16 repeatCount;
    /* 0x336 */ u8 unk336[0xCA];
    /* 0x400 */ u8 *model;
} BtlInputUnit;

typedef struct BtlActorRef {
    /* 0x00 */ BtlInputUnit *unit;
} BtlActorRef;

/* The command's UI target (observed field). */
typedef struct BtlCommandTarget {
    /* 0x000 */ u8 unk000[0x1BE];
    /* 0x1BE */ s16 kind;
} BtlCommandTarget;

typedef struct BtlCommand {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u8 unk04[0x1C];
    /* 0x20 */ BtlInputUnit *unit;
    /* 0x24 */ BtlSkill *skill;
    /* 0x28 */ BtlCommandTarget *target;
    /* 0x2C */ u16 uiEntry;
} BtlCommand;

typedef struct BtlModelOwner {
    /* 0x000 */ u8 unk000[0x400];
    /* 0x400 */ u8 *model;
} BtlModelOwner;

void FUN_004a9308(BtlUiA *block, u16 entry, s32 flag, s32 arg);
void btlQueuePressTurnChange(s32 delay, BtlCommand *command, s32 mode, BtlSkill *skill, s32 flag); // declcheck: local (kept as drafted until this unit is rewritten)
void btlQueueHelpMessage(s32 delay, BtlCommand *command, s32 mode, s32 kind, s32 flag); // declcheck: local (kept as drafted until this unit is rewritten)
void FUN_004c9160(s32 effect, BtlInputUnit *unit, s32 a, s32 b);
s32 FUN_003e7adc(BtlInputUnit *unit);
BtlModelOwner *btlFindFirstEntryMatchingCategoryAndRequiredMask(BtlInputUnit *unit); // declcheck: local (kept as drafted until this unit is rewritten)
void FUN_003f1b3c(BtlInputUnit *unit, u32 id, s32 slot, u32 *outA, u32 *outB);
void FUN_0047f4cc(u32 value, f32 x, f32 y, f32 z);

/* Handles the end of a command's input window: repeat inputs re-trigger the skill, otherwise the command's
 * UI kind picks the effect, then the animation window is extended. */
void FUN_004ecee8(BtlActorRef *ref, BtlCommand *command)
{
    s32 delay = (command->flags & 0x1080) == 0 ? 50 : 0;

    if (command->unit->repeatCount > 0) {
        if ((command->unit->input & (g_btlAction.entryEnemy | g_btlAction.entryGuest)) == 0) {
            FUN_004a9308(g_btlUiBlock, command->uiEntry, 0, 0);
        }
        btlQueuePressTurnChange(delay, command, 0, command->skill, 1);
        FUN_004c9160(50, command->unit, 0, 1);
        btlCommandExtendAnimationWindow((BtlActorRef *)ref, (BtlCommand *)command, command->skill->animation, 0, 5, 5);
        return;
    }
    if ((command->unit->input & (g_btlAction.entryPlayer | g_btlAction.entryDemon)) != 0 && FUN_003e7adc(ref->unit) == 0 &&
        (command->flags & 0x200000) != 0 &&
        (command->target->kind == 9 || command->target->kind == 10 || command->target->kind == 13)) {
        btlQueueHelpMessage(delay, command, 0, 0x47, 0);
        return;
    }
    switch (command->target->kind) {
    case 15:
        btlQueuePressTurnChange(delay, command, 0, command->skill, 1);
        break;
    case 17:
        return;
    case 20:
        FUN_004c9160(0x2E, command->unit, 0, 1);
        break;
    case 6:
        btlQueuePressTurnChange(0, command, 1, command->skill, 1);
        break;
    case 19: {
        BtlModelOwner *owner;

        FUN_004c9160(0x2D, command->unit, 0, 1);
        owner = btlFindFirstEntryMatchingCategoryAndRequiredMask(ref->unit);
        if (owner != NULL) {
            u32 id = unitMapIdToCategory(*(u16 *)(owner->model + 0x12C), 1);
            u32 outA;
            u32 outB;

            FUN_003f1b3c(ref->unit, id, 8, &outA, &outB);
            FUN_0047f4cc(outB, 1.0f, 0.707f, 0.707f);
        }
        break;
    }
    default:
        return;
    }
    btlCommandExtendAnimationWindow((BtlActorRef *)ref, (BtlCommand *)command, command->skill->animation, 0, 5, 5);
}

} /* extern "C" */
