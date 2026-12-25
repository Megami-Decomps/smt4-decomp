/* NON_MATCHING: the same steps in the same order (tests/behaviour); retail keeps the two counts and the battle in
 * callee-saved registers and `unit` in its stack home, the build the other way round. */
#include "battle/BtlActionResult.h"
#include "battle/BtlTurns.h"
#include "battle/btlReflect.h"
#include "battle/BattleHelpers_VariantB.h"
#include "battle/BtlActionResolve.h"
extern "C" {

/* The battle flags this file tests. */
struct BtlReflectFlags {
    /* 0x00 */ u8 unk00[0x38];
    /* 0x38 */ u64 missesCostThree;
    /* 0x40 */ u64 quiet;
};
extern BtlReflectFlags g_btlReflectFlags;

#define HELP_KEY_TURNS_LOST 0x01000216

/* Says that press turns are lost, unless effects are skipped or the battle flag forbids it. */
static __inline void announceLoss(BtlMainStateA *battle, s32 frame, u32 unit)
{
    if (btlScriptUnitHasFlags(battle) == 0 &&
        (battle->stateFlags64.bits & g_btlReflectFlags.quiet) == 0)
        btlQueueActionMessage(frame, unit, HELP_KEY_TURNS_LOST, 0, 0, 0, 0);
}

/* Queues what `result` (BtlTurnResult) does to the press turns of the side that acts. The change is made when the
 * queue reaches it (reflect action 0x27); with `animate` the icons then follow. */
u32 btlQueuePressTurnChange(s32 frame, u32 unit, u32 result, u32 unused, s32 animate)
{
    s32 solidChange = 0;
    s32 totalChange = 0;
    s32 extraLoss = 0;
    if ((btlGetMainState()->stateFlags64.bits & g_btlReflectFlags.missesCostThree) != 0)
        extraLoss = 1;
    BtlMainStateA *battle = btlGetMainState();
    s32 solid = battle->pressTurns.solid;
    s32 total = battle->pressTurns.total;
    bool noneSolid = solid == 0;
    bool someBlink = solid < total;

    switch (result) {
    case BTL_TURN_NORMAL:
    case BTL_TURN_NO_EFFECT:
    case BTL_TURN_ONE_B:
    case BTL_TURN_TALK:
    case BTL_TURN_ONE_C:
        if (!someBlink)
            solidChange = -1;
        totalChange = -1;
        break;
    case BTL_TURN_PASS:
    case BTL_TURN_SUMMON:
        if (someBlink)
            totalChange = -1;
        else
            solidChange = -1;
        break;
    case BTL_TURN_WEAKNESS:
    case BTL_TURN_CRITICAL:
        if (!noneSolid)
            solidChange = -1;
        else
            totalChange = -1;
        break;
    case BTL_TURN_MISSED:
    case BTL_TURN_NULLED:
        if (someBlink) {
            s32 left = total - extraLoss;
            totalChange = -2 - extraLoss;
            if (left - 2 < solid)
                solidChange = left - solid - 2;
        } else {
            totalChange = -2 - extraLoss;
            solidChange = totalChange;
        }
        announceLoss(battle, frame, unit);
        break;
    case BTL_TURN_REPELLED:
    case BTL_TURN_DRAINED:
    case BTL_TURN_TALK_FAILED:
    case BTL_TURN_ESCAPE:
        totalChange = -10;
        solidChange = totalChange;
        announceLoss(battle, frame, unit);
        break;
    case BTL_TURN_GAIN_1:
        totalChange = 1;
        break;
    case BTL_TURN_GAIN_2:
        totalChange = 2;
        break;
    case BTL_TURN_GAIN_3:
        totalChange = 3;
        break;
    case BTL_TURN_GAIN_4:
        totalChange = 4;
        break;
    case BTL_TURN_LOSE_1:
        if (!someBlink)
            solidChange = -1;
        totalChange = -1;
        announceLoss(battle, frame, unit);
        break;
    case BTL_TURN_LOSE_2:
        if (!someBlink) {
            totalChange = -2;
            solidChange = totalChange;
        } else {
            totalChange = -2;
            if (solid > total - 2)
                solidChange = total - solid - 2;
        }
        announceLoss(battle, frame, unit);
        break;
    case BTL_TURN_LOSE_3:
        if (!someBlink) {
            totalChange = -3;
            solidChange = totalChange;
        } else {
            totalChange = -3;
            if (solid > total - 3)
                solidChange = total - solid - 3;
        }
        announceLoss(battle, frame, unit);
        break;
    case BTL_TURN_LOSE_4:
        if (!someBlink) {
            totalChange = -4;
            solidChange = totalChange;
        } else {
            totalChange = -4;
            if (solid > total - 4)
                solidChange = total - solid - 4;
        }
        announceLoss(battle, frame, unit);
        break;
    case BTL_TURN_RESTORE_1:
        solidChange = 1;
        if (!someBlink)
            totalChange = 1;
        break;
    case BTL_TURN_RESTORE_8:
        solidChange = 8;
        if (!someBlink)
            totalChange = 8;
        break;
    }

    if (battle->pressTurns.solid + solidChange > BTL_PRESS_TURN_LIMIT)
        solidChange = BTL_PRESS_TURN_LIMIT - battle->pressTurns.solid;
    if (battle->pressTurns.total + totalChange > BTL_PRESS_TURN_LIMIT)
        totalChange = BTL_PRESS_TURN_LIMIT - battle->pressTurns.total;
    f32 first = (f32)solidChange;
    f32 second = (f32)totalChange;
    ReflectAction *action = btlQueueReflectAction(g_btlActionReflect, (s16)frame, 0, unit);
    action->kind = 0x27;
    action->first = (s16)first;
    action->second = (s16)second;
    action->value = animate;
    return 1;
}

} /* extern "C" */
