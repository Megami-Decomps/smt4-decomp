#ifndef BATTLE_BTLEFFECTTIMING_H
#define BATTLE_BTLEFFECTTIMING_H

#include "common.h"

/* When the parts of the running battle effect show, in frames from the start of a hit. `effects` is g_btlAux. They read
 * the effect's request (BtlEffectRequest) or its timing entry of the name given here, and return -1 when there is none
 * or while effects are skipped. */
extern "C" {

/* Frames between the hits, or the targets, of one action; 0 while effects are skipped. */
int btlEffectGetRepeatDelay(void *effects);
/* The target reacts; 0 while effects are skipped. */
s32 btlEffectGetHitFrame(void *effects);
/* The damage number appears; while effects are skipped -1 with `strict`, else 0. */
s32 btlEffectGetNumberFrame(void *effects, s32 strict);
/* PANEL: the target's status panel changes, and the id the entry gives for it. */
s32 btlEffectGetPanelFrame(void *effects);
s32 btlEffectGetPanelId(void *effects);
/* BADSTATUS: an ailment shows. */
s32 btlEffectGetAilmentFrame(void *effects);
/* NOT_EFT: the attack bounces off or is absorbed; 30 without an entry. */
s32 btlEffectGetNotEffectFrame(void *effects);
/* DEAD, or DEAD_LEGION for a legion: the target falls; 5 while effects are skipped. */
s32 btlEffectGetDeathFrame(void *effects, u32 legion);

} /* extern "C" */

#endif
