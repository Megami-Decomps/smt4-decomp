#include "battle/btlReflect.h"


/* Queues reflect action 10: how a repelled (value 0) or drained (1) attack shows on its target. */
extern "C" void btlReflectInitKind10(s32 unit, u32 argument, u32 target, u32 value,
                            u32 parameter)
{
    ReflectAction *action = btlQueueReflectAction(g_btlActionReflect, (s16)unit, 0, argument);
    action->kind = 10;
    action->target = target;
    action->value = value;
    action->parameter = parameter;
}
