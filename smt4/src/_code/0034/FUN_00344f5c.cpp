/* NON_MATCHING: restored help option argument; signed-byte mode dispatch, VFP frame and switch control-flow tails remain unrecovered. */
#include "romwright_types.h"
#include "shard/W6_W6Match3_BattleQueue.h"
#include "battle/BattleUnitSlot.h"
#include "battle/ActorCardAnimationApi.h"
#include "battle/BtlGlobals.h"
#include "battle/btlReflect.h"

extern "C" {

int btlUnitChangeTargetHp(...); // declcheck: local (kept as drafted until this unit is rewritten)
int actionCreateKindSeventeen(...);
int bgmSwitchCurrent(...);
int btlQueueHeal(...); // declcheck: local (kept as drafted until this unit is rewritten)
int gameMoneyAdd(...);
int messageBannerSetCountdown(...);
int messageDismissNumericBanner(...);
int messageBannerInitSelection(...);
int btlScriptQueueRequestIfIdle(...);
int FUN_003bf5a8(...);
int workAdoptGlobalHandle(...);

int FUN_0020ffd8(...);
int btlAppendPendingCommand(...);
int FUN_0023c1bc(...);
int FUN_0023c24c(...);
int btlReflectQueueTransitionPair(...);
int FUN_0023c428(...);
int modelSetAnimationChannels(...);
int FUN_0024057c(...);
int effectAreAllCompletionChecksReady(...);
int btlQueuePressTurnChange(...); // declcheck: local (kept as drafted until this unit is rewritten)
int scrScriptProcessStartEntry(...);
int buttonHelpGetMode(...);
int buttonHelpSetPreset(...);
int FUN_00343f44(...);
int btlEntryRemove(...);
int colorFadeStartRgb(...);
int btlEffectDisableModels(...);
int FUN_003d9f74(...);
int keyedValueFindPair(...);

int btlReflectSetValuePair(...);
int FUN_0023c5c0(...);
int btlReflectCreateKind18(...);
int FUN_0023cd08(...);
int FUN_0023f4e4(...);
int btlQueueKeyedScalarReflectAction(...); // declcheck: local (kept as drafted until this unit is rewritten)
int btlReflectQueueKind34(...);
int FUN_0027e5e4(...);
int btlScriptUnitIsIncapacitated(...); // declcheck: local (kept as drafted until this unit is rewritten)
int btlShowPressTurns(...); // declcheck: local (kept as drafted until this unit is rewritten)
int FUN_003445f8(...);
int btlUiInitializeDisplayChannel(...);
int btlUiReserveActionSlot(...);
int FUN_003bcdb0(...);
int btlAddClampedVital(...);
unsigned int btlDispatchTargetActionKind(int target, int kind, unsigned int argument);
int driftObjectStart(...);
int FUN_003c1a2c(...);
int FUN_003d6420(...);
int FUN_003d6644(...);
int FUN_003d6df0(...);
int transitionClearAxisVectors(...);
int FUN_003d86a0(...);
int btlReflectQueuePendingRosterFade(...);

int btlUnitClearMatchingPairs(...); // declcheck: local (kept as drafted until this unit is rewritten)
int asdModelSetUnitSlotColor(...); // declcheck: local (the shared declaration does not compile here or changes this unit)
int FUN_0023c700(...);
int FUN_00244fb0(...);
int slotResetIdle(...);
int FUN_0027dbc8(...);
int btlGetMainState(...);
int FUN_002b6b00(...);
int asdMemFree(...);
int asdModelBankGetModelUnk08(...);
int btlNumberPopupStep(...);
int FUN_00344cf4(...);
int resourcePairApply(...);
int FUN_003adc64(...);
int btlUiInitializeIndexedSlots(...);
int FUN_003c0390(unsigned int request, int entryIndex, unsigned char argument);
int btlMessageStartUnlessFlagged(...);
int FUN_003d1388(...);
int VectorSignedToFloat(...);

/* stack frame of param_1: 10 slot(s), 40 byte(s) */
typedef struct {
    unsigned int sp28; /* 0x28: local_28 */
    unsigned int sp38; /* 0x38: local_38 */
    unsigned int sp3C; /* 0x3c: local_3c */
    unsigned int sp48; /* 0x48: local_48 */
    unsigned int sp4C; /* 0x4c: local_4c */
    unsigned int sp50; /* 0x50: local_50 */
    unsigned int sp54; /* 0x54: local_54 */
    unsigned int sp58; /* 0x58: local_58 */
    unsigned int sp5C; /* 0x5c: local_5c */
    unsigned int sp60; /* 0x60: local_60 */
} param_1_stack;

extern int g_btlScriptUnit; /* 0x43427c */
extern int g_btlAux; /* 0x435d18 */ // declcheck: local (kept as drafted until this unit is rewritten)
extern int DAT_004398d4; /* 0x4398d4 */
extern int g_btlUiBlock; /* 0x439ca8 */

/* Unsupported intrinsic, declaration required: VectorSignedToFloat (CALLOTHER). */
extern int scrRunOpcodesStub(unsigned int);
/* Supplied declaration required: FUN_0020ffd8. */
/* Supplied declaration required: btlUnitChangeTargetHp. */
/* Supplied declaration required: actionCreateKindSeventeen. */
/* Supplied declaration required: btlAppendPendingCommand. */
/* Supplied declaration required: FUN_0023c1bc. */
/* Supplied declaration required: FUN_0023c24c. */
/* Supplied declaration required: btlReflectQueueTransitionPair. */
/* Supplied declaration required: FUN_0023c428. */
/* Supplied declaration required: btlReflectSetValuePair. */
/* Supplied declaration required: FUN_0023c5c0. */
/* Supplied declaration required: btlReflectCreateKind18. */
/* Supplied declaration required: btlUnitClearMatchingPairs. */
extern int FUN_0023c684(unsigned int);
/* Supplied declaration required: asdModelSetUnitSlotColor. */
/* Supplied declaration required: FUN_0023c700. */
/* Supplied declaration required: FUN_0023cd08. */
/* Supplied declaration required: modelSetAnimationChannels. */
/* Supplied declaration required: FUN_0023f4e4. */
/* Supplied declaration required: FUN_0024057c. */
/* Supplied declaration required: FUN_00244fb0. */
extern int FUN_0024502c(unsigned int, unsigned int);
/* Supplied declaration required: slotResetIdle. */
extern int tableIsSupportedKind(unsigned int, unsigned int);
/* Supplied declaration required: bgmSwitchCurrent. */
extern int FUN_002485b8(void);
/* Supplied declaration required: btlQueueKeyedScalarReflectAction. */
/* Supplied declaration required: btlReflectQueueKind34. */
extern int FUN_00256940(int, int, unsigned int);
/* Supplied declaration required: effectAreAllCompletionChecksReady. */
/* Supplied declaration required: btlQueuePressTurnChange. */
/* Supplied declaration required: FUN_0027dbc8. */
/* Supplied declaration required: btlQueueHeal. */
/* Supplied declaration required: FUN_0027e5e4. */
/* Supplied declaration required: btlUnitGet. */
/* Supplied declaration required: btlMainFindEntryByListedId. */
/* Supplied declaration required: btlScriptUnitIsIncapacitated. */
/* Supplied declaration required: btlGetMainState. */
/* Supplied declaration required: gameMoneyAdd. */
/* Supplied declaration required: scrScriptProcessStartEntry. */
extern int messageMainTargetIsClear(void);
/* Supplied declaration required: messageBannerSetCountdown. */
/* Supplied declaration required: messageDismissNumericBanner. */
/* Supplied declaration required: messageBannerInitSelection. */
/* Supplied declaration required: buttonHelpGetMode. */
/* Supplied declaration required: FUN_002b6b00. */
/* Supplied declaration required: buttonHelpSetPreset. */
extern unsigned int FUN_002bf80c(unsigned int);
/* Supplied declaration required: asdMemFree. */
extern int FUN_002d8e10(void);
/* Supplied declaration required: asdModelBankGetModelUnk08. */
extern unsigned int btlGetActingEntry(int);
/* Supplied declaration required: btlShowPressTurns. */
/* Supplied declaration required: btlScriptQueueRequestIfIdle. */
/* Supplied declaration required: FUN_00343f44. */
/* Supplied declaration required: btlNumberPopupStep. */
/* Supplied declaration required: FUN_003445f8. */
/* Supplied declaration required: FUN_00344cf4. */
extern unsigned int FUN_0039471c(unsigned int);
extern unsigned int FUN_0039474c(void);
/* Supplied declaration required: resourcePairApply. */
/* Supplied declaration required: FUN_003adc64. */
/* Supplied declaration required: btlUiInitializeDisplayChannel. */
/* Supplied declaration required: btlUiReserveActionSlot. */
/* Supplied declaration required: FUN_003ae574. */
/* Supplied declaration required: btlUiInitializeIndexedSlots. */
/* Supplied declaration required: FUN_003bcdb0. */
/* Supplied declaration required: FUN_003bf5a8. */
/* Supplied declaration required: btlAddClampedVital. */
/* Supplied declaration required: btlDispatchTargetActionKind. */
/* Supplied declaration required: FUN_003c0390. */
/* Supplied declaration required: btlMessageStartUnlessFlagged. */
/* Supplied declaration required: btlEntryRemove. */
/* Supplied declaration required: driftObjectStart. */
/* Supplied declaration required: colorFadeStartRgb. */
/* Supplied declaration required: FUN_003c1a2c. */
extern int btlSlotsGetMaxValue(int);
/* Supplied declaration required: FUN_003d1388. */
/* Supplied declaration required: FUN_003d6420. */
/* Supplied declaration required: FUN_003d6644. */
/* Supplied declaration required: FUN_003d6df0. */
/* Supplied declaration required: transitionClearAxisVectors. */
extern int cameraTestDefaultPose(int);
/* Supplied declaration required: FUN_003d86a0. */
/* Supplied declaration required: workAdoptGlobalHandle. */
extern int handlePoolRequestIsDone(int, int);
/* Supplied declaration required: btlEffectDisableModels. */
/* Supplied declaration required: FUN_003d9f74. */
/* Supplied declaration required: keyedValueFindPair. */
/* Supplied declaration required: btlReflectQueuePendingRosterFade. */

/* Makes the change btlQueuePressTurnChange queued (reflect action 30). */
static __inline void applyPressTurnChange(BtlMainState *battle, const ReflectAction *action)
{
    if ((battle->editorControl.flags & 8) != 0)     /* the editor's free actions */
        return;
    s32 solid = (s16)action->first + battle->pressTurns.solid;
    battle->pressTurns.solid = solid < 0 ? 0 : solid;
    s32 total = (s16)action->second + battle->pressTurns.total;
    battle->pressTurns.total = total < 0 ? 0 : total;
    if (action->value != 0)
        btlShowPressTurns(battle, 0);
}


unsigned int FUN_00344f5c(int *param_1)

{
/* irregular: 22 goto(s); irregular input(s): in_fpscr; 78 native warning(s); review required */
  char temp_v0;
  short *psVar2;
  short temp_v1;
  unsigned int temp_v2;
  unsigned int *puVar5;
  int temp_v3;
  unsigned int temp_v4;
  int temp_v5;
  unsigned int *puVar9;
  short temp_v6;
  unsigned int temp_v7;
  unsigned int temp_v8;
  unsigned int *unaff_r5;
  short *psVar13;
  int temp_v9;
  unsigned char temp_v10;
  unsigned char temp_v11;
  unsigned int in_fpscr;
  
  psVar13 = (short *)param_1[2];
joined_r0x00344f74:
  psVar2 = psVar13;
  temp_v5 = g_btlUiBlock;
  if (psVar2 == (short *)0x0) {
    return 0;
  }
  temp_v0 = (char)psVar2[2];
  psVar13 = *(short **)(psVar2 + 6);
  if (temp_v0 == '!') goto LAB_00344fa8;
  if (temp_v0 < '!') {
    if (temp_v0 == '\x12' || temp_v0 == '\x13') goto LAB_00344fa8;
  }
  else if (temp_v0 == '\"' || temp_v0 == '+') goto LAB_00344fa8;
  goto LAB_00344fc0;
LAB_00344fa8:
  if ((*(int *)(psVar2 + 10) != 0) && ((*(unsigned int *)(*(int *)(psVar2 + 10) + 0x54) & 7) != 0))
  goto joined_r0x00344f74;
LAB_00344fc0:
  if (0 < *psVar2) {
    *psVar2 = *psVar2 - 1;
    goto joined_r0x00344f74;
  }
  if (psVar2[1] < 0) {
    if (*(int *)(psVar2 + 8) == 0) {
      param_1[2] = (int)psVar13;
    }
    else {
      *(short **)(*(int *)(psVar2 + 8) + 0xc) = psVar13;
    }
    if (*(int *)(psVar2 + 6) == 0) {
      param_1[3] = *(int *)(psVar2 + 8);
    }
    else {
      *(int *)(*(int *)(psVar2 + 6) + 0x10) = *(int *)(psVar2 + 8);
    }
    param_1[1] = param_1[1] - 1;
    asdMemFree();
    goto joined_r0x00344f74;
  }
  if ((*(unsigned char *)((int)psVar2 + 5) & 2) != 0) goto joined_r0x00344f74;
  switch(temp_v0) {
  case '\0':
    if (*(int *)(psVar2 + 0x16) == 0) {
      temp_v5 = g_btlAux;
      FUN_0023c700(g_btlAux,(int)psVar2[0x12],(int)psVar2[0x13],(int)psVar2[0x24],
                   (int)psVar2[0x25],*(unsigned int *)(psVar2 + 0x14));
      if (temp_v5 != 0) {
        *(int *)(psVar2 + 0x20) = temp_v5;
        psVar2[1] = 1;
        *(int *)(psVar2 + 0x16) = *(int *)(psVar2 + 0x16) + 1;
      }
      break;
    }
    temp_v5 = *(int *)(psVar2 + 0x20);
    if ((temp_v5 != 0) && (*(int *)(temp_v5 + 4) < *(int *)(temp_v5 + 8))) {
      if ((char)psVar2[0x10] != '\0') {
        g_btlMain->flags = g_btlMain->flags | 0x8000000;
      }
      temp_v1 = 1;
      psVar2[1] = temp_v1;
      break;
    }
    g_btlMain->flags = g_btlMain->flags & 0xf7ffffff;
    temp_v1 = 0;
    psVar2[1] = temp_v1;
    break;
  case '\x01':
    btlNumberPopupStep(param_1,psVar2);
    break;
  case '\x02':
    puVar9 = (unsigned int *)btlGetMainState();
    btlMainFindEntryByListedId(reinterpret_cast<BtlMainState *>(puVar9), (int)*(short *)(*(int *)(psVar2 + 10) + 0x62));
    if ((puVar9 != (unsigned int *)0x0) && ((*puVar9 & 0x10) == 0)) {
      temp_v9 = (int)*(short *)((int)puVar9 + 0x6e);
      temp_v5 = *(int *)(psVar2 + 0x14);
      if ((*puVar9 & 0x20) != 0) {
        temp_v9 = 4;
      }
      if ((temp_v5 != 0) && (temp_v5 != 2)) {
        if ((temp_v5 == 1) || (temp_v5 == 3)) {
          FUN_003adc64(g_btlUiBlock,temp_v9);
        }
      }
      else {
        FUN_003adc64(g_btlUiBlock,temp_v9);
      }
    }
    break;
  case '\x03':
    temp_v7 = *(unsigned int *)(g_btlAux + 0x3028);
    if ((temp_v7 & 0x8000) != 0) {
      *(unsigned int *)(g_btlAux + 0x3028) = temp_v7 & 0xffff7fff;
    }
    else {
      *(unsigned int *)(g_btlAux + 0x3028) = temp_v7 | 2;
      temp_v5 = reinterpret_cast<int>(btlUnitGet(reinterpret_cast<BtlMainState *const *>(g_btlScriptUnit)));
      if (*(char *)(temp_v5 + 0x59c) != '\0') {
        resourcePairApply(*(unsigned int *)(temp_v5 + 0x594) & 0xffff,*(unsigned int *)(psVar2 + 4));
      }
    }
    break;
  case '\x04':
    if (*(int *)(psVar2 + 0x14) < 1) break;
    temp_v4 = btlGetMainState();
    VectorSignedToFloat((int)(char)psVar2[0x10],(unsigned char)(in_fpscr >> 0x16) & 3);
    VectorSignedToFloat((int)*(char *)((int)psVar2 + 0x21),(unsigned char)(in_fpscr >> 0x16) & 3);
    VectorSignedToFloat((int)(char)psVar2[0x11],(unsigned char)(in_fpscr >> 0x16) & 3);
    VectorSignedToFloat(*(int *)(psVar2 + 0x14) - *(int *)(psVar2 + 0x26),
                        (unsigned char)(in_fpscr >> 0x16) & 3);
    asdModelSetUnitSlotColor(temp_v4,*(int *)(psVar2 + 0x14) - *(int *)(psVar2 + 0x26),(int)(char)psVar2[0x10],
                 (int)*(char *)((int)psVar2 + 0x21));
    temp_v5 = *(int *)(psVar2 + 0x26);
    *(int *)(psVar2 + 0x26) = temp_v5 + 1;
    if (*(int *)(psVar2 + 0x14) <= temp_v5 + 1) break;
    temp_v1 = 1;
    psVar2[1] = temp_v1;
    break;
  case '\x05':
    if (*(int *)(psVar2 + 0x14) < 1) break;
    temp_v4 = btlGetMainState();
    VectorSignedToFloat(*(int *)(psVar2 + 0x14) - *(int *)(psVar2 + 0x26),
                        (unsigned char)(in_fpscr >> 0x16) & 3);
    asdModelBankGetModelUnk08((int)*(short *)(DAT_004398d4 + 0x8c),0);
    asdModelSetUnitSlotColor(temp_v4);
    temp_v5 = *(int *)(psVar2 + 0x26);
    *(int *)(psVar2 + 0x26) = temp_v5 + 1;
    if (*(int *)(psVar2 + 0x14) <= temp_v5 + 1) break;
    temp_v1 = 1;
    psVar2[1] = temp_v1;
    break;
  case '\x06':
    temp_v7 = **(unsigned int **)(psVar2 + 0xc);
    if ((temp_v7 & 0x10) != 0) break;
    temp_v5 = (int)*(short *)((int)*(unsigned int **)(psVar2 + 0xc) + 0x6e);
    if ((temp_v7 & 0x20) != 0) {
      temp_v5 = 4;
    }
    btlUiInitializeIndexedSlots(g_btlUiBlock,temp_v5);
    break;
  case '\a':
    FUN_00344cf4(param_1,psVar2);
    break;
  case '\b':
    puVar9 = (unsigned int *)btlGetMainState();
    btlMainFindEntryByListedId(reinterpret_cast<BtlMainState *>(puVar9), (int)*(short *)(*(int *)(psVar2 + 10) + 0x62));
    if (((puVar9 == (unsigned int *)0x0) || (temp_v7 = *puVar9, (temp_v7 & 0x10) != 0)) ||
       ((temp_v7 & 10) == 0)) break;
    temp_v5 = (int)*(short *)((int)puVar9 + 0x6e);
    temp_v2 = *(unsigned int *)(psVar2 + 0x14);
    if ((temp_v7 & 0x20) != 0) {
      temp_v5 = 4;
    }
    if (((((temp_v2 & 0x20) == 0) && ((temp_v2 & 0x40) == 0)) &&
        (((temp_v2 & 0x80) == 0 && (((temp_v2 & 0x100) == 0 && ((temp_v2 & 0x200) == 0)))))) &&
       ((temp_v2 & 8) == 0)) break;
    btlUiInitializeIndexedSlots(g_btlUiBlock,temp_v5);
    break;
  case '\t':
    temp_v5 = *(int *)(psVar2 + 10);
    temp_v9 = 0;
    if (temp_v5 != 0) {
      temp_v9 = (int)*(short *)(temp_v5 + 0x62);
    }
    temp_v3 = 0;
    if (temp_v5 != 0) {
      temp_v3 = temp_v9;
    }
    FUN_0023c700(g_btlAux,temp_v9,temp_v3,4,*(unsigned int *)(psVar2 + 0x14),
                 *(unsigned int *)(psVar2 + 0x26));
    break;
  case '\v':
    temp_v4 = btlGetMainState();
    temp_v1 = psVar2[0x12];
    if (temp_v1 != 0) {
      if (temp_v1 != 1) {
        if (temp_v1 == 2) {
          temp_v5 = tableIsSupportedKind(temp_v4,0);
joined_r0x003463c0:
          if (temp_v5 != 0) {
            temp_v1 = 0;
            psVar2[1] = temp_v1;
            break;
          }
        }
      }
      else {
        temp_v5 = FUN_0024502c(temp_v4,0);
        if (temp_v5 != 0) {
          slotResetIdle(temp_v4,0);
          temp_v1 = 2;
          psVar2[0x12] = temp_v1;
        }
      }
    }
    else {
      FUN_00244fb0(temp_v4,0,(int)psVar2[0x13],*(unsigned int *)(psVar2 + 0x14),
                   *(unsigned int *)(psVar2 + 0x26) & 0xff);
      temp_v1 = 1;
      psVar2[0x12] = temp_v1;
    }
    temp_v1 = 1;
    psVar2[1] = temp_v1;
    break;
  case '\f':
    temp_v4 = btlGetMainState();
    temp_v0 = (char)psVar2[0x10];
    if (temp_v0 != '\0') {
      if (temp_v0 != '\x01') {
        if (temp_v0 != '\x02') {
          if (temp_v0 == '\x03') {
            temp_v5 = tableIsSupportedKind(temp_v4,1);
            goto joined_r0x003463c0;
          }
        }
        else {
LAB_00345680:
          temp_v5 = *(int *)(psVar2 + 0x28);
          *(unsigned int *)(psVar2 + 0x28) = temp_v5 + 1U;
          if (*(unsigned int *)(psVar2 + 0x16) <= temp_v5 + 1U) {
            slotResetIdle(temp_v4,1);
            temp_v10 = 3;
            *(unsigned char *)(psVar2 + 0x10) = temp_v10;
          }
        }
      }
      else {
        temp_v5 = FUN_0024502c(temp_v4,1);
        if (temp_v5 != 0) {
          *(unsigned char *)(psVar2 + 0x10) = 2;
          goto LAB_00345680;
        }
      }
    }
    else {
      FUN_00244fb0(temp_v4,1,(int)psVar2[0x13],*(unsigned int *)(psVar2 + 0x14),
                   *(unsigned int *)(psVar2 + 0x26) & 0xff);
      temp_v10 = 1;
      *(unsigned char *)(psVar2 + 0x10) = temp_v10;
    }
    temp_v1 = 1;
    psVar2[1] = temp_v1;
    break;
  case '\r':
    if (g_btlUiBlock != -0x2460) {
      *(unsigned int *)(g_btlUiBlock + 0x5ce4) = 0;
      *(unsigned int *)(temp_v5 + 0x5ce8) = 0;
      *(unsigned int *)(temp_v5 + 0x5cec) = *(unsigned int *)(psVar2 + 0x18);
      *(unsigned int *)(temp_v5 + 0x5cf0) = *(unsigned int *)(psVar2 + 0x14);
      *(unsigned int *)(temp_v5 + 0x5cf4) = *(unsigned int *)(temp_v5 + 0x5cec);
      *(unsigned int *)(temp_v5 + 0x5cf8) = *(unsigned int *)(temp_v5 + 0x5cf0);
    }
    break;
  case '\x0e':
    temp_v5 = btlGetMainState();
    if ((*(unsigned int *)(temp_v5 + 0x44a0) & 0x140) != 0) {
      temp_v1 = 0;
      psVar2[1] = temp_v1;
      break;
    }
    if (psVar2[0x12] != 0) {
      if (psVar2[0x12] == 1) {
        temp_v7 = FUN_002b6b00();
        goto joined_r0x0034611c;
      }
    }
    else {
      if (*(int *)(psVar2 + 0x14) >= 1) {
        btlMessageStartUnlessFlagged(*(int *)(psVar2 + 0x14),*(unsigned int *)(psVar2 + 0xc));
      }
      else {
        FUN_0027dbc8(*(unsigned int *)(psVar2 + 0x26),1);
      }
      psVar2[0x12] = psVar2[0x12] + 1;
    }
    temp_v1 = 1;
    psVar2[1] = temp_v1;
    break;
  case '\x0f':
    temp_v5 = btlGetMainState();
    if ((*(unsigned int *)(temp_v5 + 0x44a0) & 0x140) == 0) {
      if (psVar2[0x12] != 0) {
        if (psVar2[0x12] == 1) {
          temp_v5 = FUN_002b6b00();
joined_r0x003459c0:
          if (temp_v5 == 0) {
            temp_v1 = 0;
            psVar2[1] = temp_v1;
            break;
          }
        }
        temp_v1 = 1;
        psVar2[1] = temp_v1;
        break;
      }
      temp_v1 = 0;
      temp_v11 = 0;
      temp_v9 = btlSlotsGetMaxValue(g_btlScriptUnit);
      unaff_r5 = (unsigned int *)0x0;
      if (temp_v9 != 5) {
        temp_v3 = FUN_0023c684(*(unsigned int *)(psVar2 + 0x14));
        if (temp_v3 == 0 || temp_v9 == 1) break;
        if (temp_v9 != 2) {
          if (temp_v9 != 3) {
            temp_v6 = *(short *)(temp_v3 + 2);
            if (temp_v6 != 0) goto LAB_0034583c;
          }
          else {
            temp_v6 = *(short *)(temp_v3 + 4);
            if (temp_v6 != 0) {
LAB_0034583c:
              temp_v1 = temp_v6;
              if (temp_v6 == 0) {
                if (*(short *)(temp_v3 + 2) != 0) {
                  temp_v1 = *(short *)(temp_v3 + 2);
                }
              }
            }
            else if (*(short *)(temp_v3 + 2) != 0) {
              temp_v1 = *(short *)(temp_v3 + 2);
            }
          }
        }
        else {
          temp_v6 = *(short *)(temp_v3 + 6);
          if (temp_v6 != 0) goto LAB_0034583c;
          if (*(short *)(temp_v3 + 2) != 0) {
            temp_v1 = *(short *)(temp_v3 + 2);
          }
        }
        temp_v7 = *(unsigned int *)(temp_v3 + 8);
        if ((temp_v7 & 1) != 0) {
          unaff_r5 = *(unsigned int **)(psVar2 + 0xc);
        }
        if ((temp_v7 & 0x10) != 0) {
          unaff_r5 = *(unsigned int **)(psVar2 + 0xc);
        }
        if ((temp_v7 & 8) != 0) {
          temp_v9 = 0;
          do {
            puVar9 = (unsigned int *)(*(int *)(temp_v5 + 0x1fc0) + temp_v9 * 0x288);
            if ((*(short *)(*(int *)(psVar2 + 0xc) + 0x6e) != *(short *)((int)puVar9 + 0x6e)) &&
               ((((*puVar9 & 1) == 0 || ((*puVar9 & 0x40) != 0)) ||
                ((*(unsigned short *)((int)puVar9 + 0x1c6) & 0x10) == 0)))) goto LAB_00345938;
            temp_v9 = temp_v9 + 1;
          } while (temp_v9 < 4);
          temp_v4 = 0x21;
          FUN_0027dbc8(temp_v4,1);
        }
        else {
LAB_00345938:
          btlMessageStartUnlessFlagged(temp_v1,unaff_r5);
        }
      }
      else {
        unaff_r5 = (unsigned int *)&g_btlScriptUnit;
        temp_v4 = 0x25;
        temp_v5 = g_btlScriptUnit;
        FUN_003d1388();
        temp_v11 = temp_v5 < 2;
        temp_v5 = reinterpret_cast<int>(btlUnitGet(reinterpret_cast<BtlMainState *const *>(g_btlScriptUnit)));
        btlUnitClearMatchingPairs(g_btlScriptUnit,(int)*(short *)(*(int *)(temp_v5 + 0x20) + 0x6e));
        FUN_0027dbc8(temp_v4,1);
      }
      if (temp_v11) break;
      psVar2[0x12] = psVar2[0x12] + 1;
      temp_v1 = 1;
      psVar2[1] = temp_v1;
      break;
    }
    temp_v1 = 0;
    psVar2[1] = temp_v1;
    break;
  case '\x10':
    temp_v5 = btlGetMainState();
    if ((*(unsigned int *)(temp_v5 + 0x44a0) & 0x140) == 0) {
      if (psVar2[0x12] == 0) {
        FUN_003c0390(*(unsigned int *)(psVar2 + 0x14),*(unsigned int *)(psVar2 + 0x26),1);
        psVar2[0x12] = psVar2[0x12] + 1;
        temp_v1 = 1;
        psVar2[1] = temp_v1;
        break;
      }
      if (psVar2[0x12] == 1) {
        temp_v5 = FUN_002b6b00();
        goto joined_r0x003459c0;
      }
      temp_v1 = 1;
      psVar2[1] = temp_v1;
      break;
    }
    temp_v1 = 0;
    psVar2[1] = temp_v1;
    break;
  case '\x11':
    temp_v5 = btlGetMainState();
    if ((*(unsigned int *)(temp_v5 + 0x44a0) & 0x140) == 0) {
      btlDispatchTargetActionKind(*(int *)(temp_v5 + 0x1fc0) + *(int *)(psVar2 + 0x14) * 0x288,
                   *(unsigned int *)(psVar2 + 0x26),1);
      break;
    }
    temp_v1 = 0;
    psVar2[1] = temp_v1;
    break;
  case '\x12':
  case '\x13':
    puVar5 = (unsigned int *)btlGetMainState();
    puVar9 = puVar5;
    btlMainFindEntryByListedId(reinterpret_cast<BtlMainState *>(puVar5), (int)*(short *)(*(int *)(psVar2 + 10) + 0x62));
    if (puVar9 == (unsigned int *)0x0) break;
    if ((char)psVar2[2] == '\x12') {
      if ((*puVar9 & 0x10) != 0) {
        temp_v5 = btlScriptUnitIsIncapacitated(puVar5);
        if (temp_v5 != 0) {
          driftObjectStart();
        }
        else {
          FUN_003c1a2c(*(unsigned int *)(psVar2 + 10),*(unsigned int *)(psVar2 + 0x26));
        }
      }
      else {
        temp_v5 = (int)*(short *)((int)puVar9 + 0x6e);
        if ((*puVar9 & 0x20) != 0) {
          temp_v5 = 4;
        }
        btlUiInitializeDisplayChannel(g_btlUiBlock,temp_v5);
        if (psVar2[0x12] != 0) {
          FUN_003d6df0(reinterpret_cast<int>(g_btlMain));
        }
      }
      break;
    }
    if ((char)psVar2[2] != '\x13') break;
    FUN_0027e5e4(*(unsigned int *)(psVar2 + 10));
    break;
  case '\x14':
    unaff_r5 = (unsigned int *)btlGetMainState();
    btlMainFindEntryByListedId(reinterpret_cast<BtlMainState *>(unaff_r5), (int)*(short *)(*(int *)(psVar2 + 10) + 0x62));
    if (unaff_r5 == (unsigned int *)0x0) break;
    if ((*unaff_r5 & 0x110) != 0) {
      temp_v5 = btlGetMainState();
      temp_v9 = 0;
      do {
        temp_v3 = (int)*(short *)((int)unaff_r5 + temp_v9 * 2 + 8);
        if (-1 < temp_v3) {
          FUN_0027e5e4(*(int *)(temp_v5 + 0x1e98) + temp_v3 * 0x114);
        }
        temp_v9 = temp_v9 + 1;
      } while (temp_v9 < 0x32);
      break;
    }
    FUN_0027e5e4(*(unsigned int *)(psVar2 + 10));
    break;
  case '\x15':
    FUN_003445f8(param_1,psVar2);
    break;
  case '\x16':
    temp_v5 = btlGetMainState();
    puVar9 = reinterpret_cast<unsigned int *>(btlUnitGet(reinterpret_cast<BtlMainState *const *>(g_btlScriptUnit)));
    unaff_r5 = (unsigned int *)(int)(short)*(unsigned int *)(psVar2 + 0x14);
    if (psVar2[0x13] != 0) {
      unaff_r5 = (unsigned int *)0x1;
    }
    if (((-1 < g_btlMain->unk760) &&
        (temp_v9 = FUN_00256940(reinterpret_cast<int>(g_btlMain),temp_v5,0), temp_v9 != 0)) &&
       (((*(unsigned int *)(temp_v5 + 0x44a0) & 0x1000) == 0 ||
        (temp_v9 = cameraTestDefaultPose(reinterpret_cast<int>(g_btlMain)), temp_v9 == 0)))) {
      btlReflectQueueKind34(0,*(unsigned int *)(psVar2 + 4));
    }
    if ((*puVar9 & 0x200) != 0) {
      unaff_r5 = (unsigned int *)0x0;
      *(unsigned int *)(temp_v5 + 0x44a0) = *(unsigned int *)(temp_v5 + 0x44a0) | 0x80;
      btlReflectCreateKind18(1,*(unsigned int *)(psVar2 + 4),0xffffffff,1,1);
      if ((*(unsigned int *)(temp_v5 + 0x44a4) & 2) != 0) {
        FUN_0023c5c0(0,*(unsigned int *)(psVar2 + 4));
      }
    }
    else {
      temp_v4 = btlGetActingEntry(temp_v5);
      if (psVar2[0x12] == 0) {
        temp_v4 = 0xffffffff;
      }
      else if ((*(unsigned int *)(temp_v5 + 0x44a4) & 2) != 0) {
        FUN_0023c5c0(0,*(unsigned int *)(psVar2 + 4));
      }
      btlReflectCreateKind18(1,*(unsigned int *)(psVar2 + 4),temp_v4,1,unaff_r5);
    }
    break;
  case '\x17':
    FUN_003d6420(reinterpret_cast<int>(g_btlMain),*(unsigned int *)(psVar2 + 0x14));
    break;
  case '\x18':
    temp_v4 = btlGetMainState();
    if (-1 < psVar2[0x12]) {
      FUN_003d6644(reinterpret_cast<int>(g_btlMain),temp_v4);
    }
    if (psVar2[0x13] != 0) {
      FUN_003d86a0(reinterpret_cast<int>(g_btlMain),0);
    }
    break;
  case '\x19':
    transitionClearAxisVectors(reinterpret_cast<int>(g_btlMain));
    break;
  case '\x1a':
    temp_v5 = param_1[2];
    do {
      while( 1 ) {
        temp_v9 = temp_v5;
        if (temp_v9 == 0) {
          temp_v5 = btlGetMainState();
          if (*(char *)(temp_v5 + 0x2f04) < '\x01') {
            btlGetMainState();
            FUN_0023f4e4();
            btlReflectSetValuePair(0,*(unsigned int *)(psVar2 + 4),0,1,1);
            goto LAB_00346258;
          }
          goto LAB_003453f8;
        }
        temp_v0 = *(char *)(temp_v9 + 4);
        temp_v5 = *(int *)(temp_v9 + 0xc);
        if (temp_v0 == '\x01') break;
        if (temp_v0 != '\0') {
          if (temp_v0 == '\a') {
            temp_v11 = *(int *)(temp_v9 + 8) == *(int *)(psVar2 + 4);
            if (temp_v11) {
              temp_v9 = *(int *)(temp_v9 + 0x28);
            }
            if (temp_v11 && temp_v9 == 3) goto LAB_003453f8;
          }
        }
        else if (*(int *)(temp_v9 + 8) == *(int *)(psVar2 + 4)) goto LAB_003453f8;
      }
    } while (*(int *)(temp_v9 + 8) != *(int *)(psVar2 + 4));
    temp_v1 = 1;
    psVar2[1] = temp_v1;
    break;
  case '\x1b':
    temp_v5 = btlGetMainState();
    *(char *)(temp_v5 + 0x2f04) = *(char *)(temp_v5 + 0x2f04) - '\x01';
    break;
  case '\x1c':
    if ((*(unsigned int *)(*param_1 + 0x44a8) & 4) == 0) {
      btlAddClampedVital((int)*(short *)(*(int *)(psVar2 + 10) + 0x62),*(unsigned int *)(psVar2 + 0x14));
    }
    break;
  case '\x1d':
    FUN_003bcdb0((int)*(short *)(*(int *)(psVar2 + 10) + 0x62),*(int *)(psVar2 + 0x14) != 0);
    unaff_r5 = (unsigned int *)btlGetMainState();
    temp_v7 = *(unsigned int *)(psVar2 + 0x26);
    temp_v11 = (temp_v7 & 0x10) != 0;
    if (temp_v11) {
      temp_v7 = *(unsigned int *)(psVar2 + 0x14);
    }
    if (temp_v11 && temp_v7 != 0) {
      puVar9 = (unsigned int *)*param_1;
      btlMainFindEntryByListedId(reinterpret_cast<BtlMainState *>(puVar9), (int)*(short *)(*(int *)(psVar2 + 10) + 0x62));
      if ((*puVar9 & 10) != 0) {
        temp_v5 = btlScriptUnitIsIncapacitated(unaff_r5);
        if (temp_v5 == 0) {
          btlQueueKeyedScalarReflectAction(0,*(unsigned int *)(psVar2 + 4),0x10001d3,0,1,0,0);
        }
        FUN_003ae574(reinterpret_cast<BtlUi *>(g_btlUiBlock),(int)*(short *)((int)puVar9 + 0x6e));
      }
      else if ((*puVar9 & 0x10) != 0) {
        temp_v5 = btlScriptUnitIsIncapacitated(unaff_r5);
        if (temp_v5 == 0) {
          btlQueueKeyedScalarReflectAction(0,*(unsigned int *)(psVar2 + 4),0x10001d3,0,1,0,0);
        }
        FUN_0023cd08(*param_1,(int)*(short *)(*(int *)(psVar2 + 10) + 0x62));
        btlUiReserveActionSlot(g_btlUiBlock,puVar9);
      }
    }
    break;
  case '\x1e':
    applyPressTurnChange(reinterpret_cast<BtlMainState *>(*param_1),
                         reinterpret_cast<const ReflectAction *>(psVar2));
    break;
  case ' ':
    btlReflectQueuePendingRosterFade(0,*(unsigned int *)(psVar2 + 4));
    break;
  case '!':
  case '\"':
    temp_v5 = *(int *)(psVar2 + 10);
    temp_v7 = *(unsigned int *)(temp_v5 + 0x50);
    if ((temp_v7 & 1) == 0 || (temp_v7 & 2) == 0) break;
    temp_v8 = 0;
    temp_v4 = 0;
    if (temp_v0 == '!' || temp_v0 == '\"') {
      temp_v4 = *(unsigned int *)(psVar2 + 0x14);
      temp_v8 = *(unsigned int *)(psVar2 + 0x26);
    }
    if (psVar2[0x12] == 0) {
      if (temp_v0 != '!') {
        if (temp_v0 == '\"') {
          FUN_0024057c(*param_1,temp_v5);
        }
      }
      else {
        colorFadeStartRgb(*param_1,temp_v5,temp_v4,temp_v8);
      }
      psVar2[0x12] = psVar2[0x12] + 1;
      temp_v1 = 1;
      psVar2[1] = temp_v1;
      break;
    }
    if (temp_v0 != '!') {
      if (temp_v0 != '\"') {
        temp_v1 = 1;
        psVar2[1] = temp_v1;
        break;
      }
      temp_v7 = temp_v7 & 0x2000;
    }
    else {
      temp_v7 = temp_v7 & 0x1000;
    }
joined_r0x0034611c:
    if (temp_v7 != 0) {
      temp_v1 = 1;
      psVar2[1] = temp_v1;
      break;
    }
    temp_v1 = 0;
    psVar2[1] = temp_v1;
    break;
  case '#':
    FUN_00343f44(param_1,psVar2);
    break;
  case '$':
    btlEntryRemove((int)*(short *)(*(int *)(psVar2 + 0xc) + 0x6e),0);
    btlPruneInvalidQueuedEntries((BtlMainState*)btlGetMainState());
    break;
  case '%':
    temp_v5 = *(int *)(psVar2 + 0x26);
    if (temp_v5 != 0) {
      if (temp_v5 != 1) {
        if ((temp_v5 != 2) ||
           (((temp_v5 = g_btlAux, keyedValueFindPair(g_btlAux,(int)psVar2[0x12]), temp_v5 != 0 &&
             (temp_v5 = effectAreAllCompletionChecksReady(), temp_v5 == 0)) &&
            ((*(unsigned int *)(*(int *)(psVar2 + 10) + 0x50) & 1) != 0)))) {
          temp_v1 = 1;
          psVar2[1] = temp_v1;
          break;
        }
        temp_v5 = btlGetMainState();
        *(char *)(temp_v5 + 0x2f04) = *(char *)(temp_v5 + 0x2f04) - '\x01';
        temp_v1 = 0;
        psVar2[1] = temp_v1;
        break;
      }
    }
    else {
      FUN_0023c428(g_btlAux,(int)*(short *)(*(int *)(psVar2 + 10) + 0x62));
      *(int *)(psVar2 + 0x26) = *(int *)(psVar2 + 0x26) + 1;
    }
    btlReflectQueueTransitionPair(0,*(unsigned int *)(psVar2 + 4),*(unsigned int *)(psVar2 + 10),0,0,0,0,0);
    FUN_0023c24c(g_btlAux,(int)psVar2[0x12],*(unsigned int *)(*(int *)(psVar2 + 10) + 0x5c));
    FUN_0023c1bc(*(unsigned int *)(psVar2 + 0x14) & 0xffff,*(unsigned int *)(psVar2 + 4));
    temp_v5 = *(int *)(psVar2 + 0x26) + 1;
    *(int *)(psVar2 + 0x26) = temp_v5;
    temp_v1 = 1;
    psVar2[1] = temp_v1;
    break;
  case '&':
    temp_v5 = *(int *)(psVar2 + 0x26);
    temp_v9 = (int)*(short *)(*(int *)(psVar2 + 10) + 0x62);
    if (temp_v5 != 0) {
      if (temp_v5 != 1) {
        if ((temp_v5 == 2) &&
           ((temp_v5 = handlePoolRequestIsDone(g_btlAux,temp_v9), temp_v5 == 0 ||
            ((*(unsigned int *)(*(int *)(psVar2 + 10) + 0x50) & 1) == 0)))) {
          temp_v5 = btlGetMainState();
          *(char *)(temp_v5 + 0x2f04) = *(char *)(temp_v5 + 0x2f04) - '\x01';
          temp_v1 = 0;
          psVar2[1] = temp_v1;
          break;
        }
        temp_v1 = 1;
        psVar2[1] = temp_v1;
        break;
      }
    }
    else {
      unaff_r5 = (unsigned int *)&g_btlAux;
      FUN_0023c428(g_btlAux,temp_v9);
      FUN_003d9f74(g_btlAux,temp_v9);
      *(int *)(psVar2 + 0x26) = *(int *)(psVar2 + 0x26) + 1;
    }
    btlReflectQueueTransitionPair(0,*(unsigned int *)(psVar2 + 4),*(unsigned int *)(psVar2 + 10),0,0,0,0,0);
    FUN_0023c24c(g_btlAux,(int)psVar2[0x12],*(unsigned int *)(*(int *)(psVar2 + 10) + 0x5c));
    FUN_0023c1bc(*(unsigned int *)(psVar2 + 0x14) & 0xffff,*(unsigned int *)(psVar2 + 4));
    *(int *)(psVar2 + 0x26) = *(int *)(psVar2 + 0x26) + 1;
    temp_v1 = 1;
    psVar2[1] = temp_v1;
    break;
  case '\'':
    unaff_r5 = (unsigned int *)(int)*(short *)(*(int *)(psVar2 + 10) + 0x62);
    temp_v5 = g_btlAux;
    keyedValueFindPair(g_btlAux,(int)psVar2[0x12]);
    if ((temp_v5 != 0) && ((*(unsigned int *)(*(int *)(psVar2 + 10) + 0x50) & 1) != 0)) {
      temp_v9 = *(int *)(psVar2 + 0x26);
      if (temp_v9 != 0) {
        if (temp_v9 != 1) {
          if (temp_v9 != 2) {
            if (temp_v9 == 3) {
              temp_v5 = effectAreAllCompletionChecksReady(temp_v5);
              goto joined_r0x003463c0;
            }
          }
          else {
            if ((*(unsigned short *)(*(int *)(psVar2 + 10) + 0x58) & 0x1000) != 0) {
              temp_v9 = FUN_0020ffd8();
              if (temp_v9 == 1) {
                modelSetAnimationChannels(temp_v5,2);
              }
              temp_v5 = 3;
              *(int *)(psVar2 + 0x26) = temp_v5;
              temp_v1 = 1;
              psVar2[1] = temp_v1;
              break;
            }
            temp_v9 = effectAreAllCompletionChecksReady(temp_v5);
            if (temp_v9 != 0) {
              modelSetAnimationChannels(temp_v5,1);
            }
          }
        }
        else {
          temp_v9 = effectAreAllCompletionChecksReady(temp_v5);
          if (temp_v9 != 0) {
            temp_v9 = FUN_0020ffd8(temp_v5);
            if (temp_v9 == 0) {
              modelSetAnimationChannels(temp_v5,1);
            }
            temp_v5 = 2;
            *(int *)(psVar2 + 0x26) = temp_v5;
          }
        }
        temp_v1 = 1;
        psVar2[1] = temp_v1;
        break;
      }
      FUN_0023c428(g_btlAux,unaff_r5);
      FUN_0023c24c(g_btlAux,(int)psVar2[0x12]);
      temp_v5 = 1;
      *(int *)(psVar2 + 0x26) = temp_v5;
      temp_v1 = 1;
      psVar2[1] = temp_v1;
      break;
    }
LAB_00346258:
    temp_v1 = 0;
    psVar2[1] = temp_v1;
    break;
  case '(':
    temp_v1 = *(short *)(*(int *)(psVar2 + 10) + 0x60);
    temp_v4 = btlGetMainState();
    btlAppendPendingCommand(temp_v4,5,(int)temp_v1,0,unaff_r5);
    puVar9 = (unsigned int *)btlGetMainState();
    btlMainFindEntryByListedId(reinterpret_cast<BtlMainState *>(puVar9), (int)*(short *)(*(int *)(psVar2 + 10) + 0x62));
    if (puVar9 != (unsigned int *)0x0) {
      *puVar9 = *puVar9 & 0xf7ffffff;
    }
    break;
  case ')':
    btlEffectDisableModels(g_btlAux);
    break;
  case '*':
    temp_v7 = **(unsigned int **)(psVar2 + 0xc);
    temp_v11 = (temp_v7 & 0x100) != 0;
    if (temp_v11) {
      temp_v7 = *(unsigned int *)(psVar2 + 0x14);
    }
    if (!temp_v11 || temp_v7 == 0) break;
    temp_v5 = btlGetMainState();
    temp_v9 = btlScriptUnitIsIncapacitated();
    if (temp_v9 != 0) {
      btlQueuePressTurnChange(0,*(unsigned int *)(psVar2 + 4),0,0,1);
      break;
    }
    if (*(int *)(psVar2 + 0x26) == 0) {
      temp_v10 = *(int *)(psVar2 + 0x14) == 1;
      if ((!temp_v10) && (*(int *)(psVar2 + 0x14) == 2)) {
        temp_v10 = 2;
      }
      scrScriptProcessStartEntry(*(unsigned int *)(temp_v5 + 0x2254),temp_v10);
      buttonHelpSetPreset(0x90);
      *(int *)(psVar2 + 0x26) = *(int *)(psVar2 + 0x26) + 1;
      temp_v1 = 1;
      psVar2[1] = temp_v1;
      break;
    }
    if ((*(int *)(psVar2 + 0x26) == 1) &&
       (temp_v5 = scrRunOpcodesStub(*(unsigned int *)(temp_v5 + 0x2254)), temp_v5 == 2)) {
      btlQueuePressTurnChange(0,*(unsigned int *)(psVar2 + 4),0,0,1);
      buttonHelpGetMode();
      buttonHelpSetPreset();
      break;
    }
    temp_v1 = 1;
    psVar2[1] = temp_v1;
    break;
  case '+':
    FUN_003bf5a8((int)*(short *)(*(int *)(psVar2 + 10) + 0x62),*(unsigned int *)(psVar2 + 0x14));
    break;
  case ',':
    channelRunMagnitudeQueries((int)*(short *)(*(int *)(psVar2 + 10) + 0x62),*(unsigned int *)(psVar2 + 0x14),
                 *(unsigned int *)(psVar2 + 0x26),0);
    break;
  case '-':
    if (*(int *)(psVar2 + 0x14) != 0) {
      FUN_0023c700(g_btlAux,(int)*(short *)(*(int *)(psVar2 + 10) + 0x62),
                   (int)*(short *)(*(int *)(psVar2 + 10) + 0x62),6,1,4);
    }
    else {
      FUN_0023c700(g_btlAux,(int)*(short *)(*(int *)(psVar2 + 10) + 0x62),
                   (int)*(short *)(*(int *)(psVar2 + 10) + 0x62),6,0,4);
    }
    break;
  case '.':
    unaff_r5 = (unsigned int *)btlGetMainState();
    temp_v4 = reinterpret_cast<int>(btlUnitGet(reinterpret_cast<BtlMainState *const *>(g_btlScriptUnit)));
    if (*(int *)(psVar2 + 0x14) == 0) {
      temp_v5 = 0;
      puVar9 = unaff_r5 + 0x7a6;
      puVar5 = unaff_r5 + 0x7f0;
      do {
        unaff_r5 = (unsigned int *)(*puVar5 + temp_v5 * 0x288);
        if (((((*unaff_r5 & 1) != 0) && ((*unaff_r5 & 0x40) == 0)) &&
            (temp_v7 = unaff_r5[0x32], temp_v7 != 0)) && (-1 < (short)unaff_r5[2])) {
          if (((*(unsigned short *)((int)unaff_r5 + 0x1c6) & 8) == 0) && (temp_v7 != 1)) {
            if ((temp_v7 != 2) || (temp_v9 = (int)*(short *)((int)unaff_r5 + 0x1b6), temp_v9 == -1))
            goto LAB_00346854;
          }
          else {
            temp_v9 = 1;
          }
          btlQueueHeal(0,*(unsigned int *)(psVar2 + 4),*puVar9 + (short)unaff_r5[2] * 0x114,0,temp_v9,
                       0xffffffff,0xffffffff,0,0,0,9,0,1);
          btlQueueKeyedScalarReflectAction(0,*(unsigned int *)(psVar2 + 4),0x10001c5,0,1,0,0);
          actionCreateKindSeventeen(0,*(unsigned int *)(psVar2 + 4),(int)*(short *)((int)unaff_r5 + 0x6e),
                       unaff_r5[0x32]);
          btlUnitChangeTargetHp(g_btlScriptUnit,temp_v4,(int)(short)unaff_r5[2],temp_v9);
          psVar2[0x14] = 1;
          psVar2[0x15] = 0;
          psVar2[1] = 1;
        }
LAB_00346854:
        temp_v5 = temp_v5 + 1;
      } while (temp_v5 < 0x6d);
      break;
    }
    temp_v5 = *(int *)(psVar2 + 0x14) + 1;
    *(int *)(psVar2 + 0x14) = temp_v5;
    if (temp_v5 >= 0x15) break;
    temp_v1 = 1;
    psVar2[1] = temp_v1;
    break;
  case '/':
    temp_v5 = *(int *)(psVar2 + 0x26);
    if (temp_v5 == 0) {
      temp_v5 = FUN_002485b8();
      if (temp_v5 == 0) {
        messageBannerInitSelection(0);
      }
      *(int *)(psVar2 + 0x26) = *(int *)(psVar2 + 0x26) + 1;
      temp_v1 = 1;
      psVar2[1] = temp_v1;
      break;
    }
    if (temp_v5 != 1) {
      if ((temp_v5 == 2) && (temp_v5 = messageMainTargetIsClear(), temp_v5 == 1)) {
        gameMoneyAdd(*(unsigned int *)(psVar2 + 0x14));
        messageDismissNumericBanner(1);
        temp_v1 = 0;
        psVar2[1] = temp_v1;
        break;
      }
    }
    else {
      temp_v5 = FUN_002d8e10();
      if (temp_v5 != 0) {
        messageBannerSetCountdown(*(unsigned int *)(psVar2 + 0x14),0);
        *(int *)(psVar2 + 0x26) = *(int *)(psVar2 + 0x26) + 1;
      }
    }
LAB_003453f8:
    temp_v1 = 1;
    psVar2[1] = temp_v1;
    break;
  case '0':
    temp_v5 = *param_1;
    temp_v7 = temp_v5 + 0x4900;
    temp_v11 = *(short *)(temp_v5 + 0x496c) == 0;
    if (temp_v11) {
      temp_v7 = (unsigned int)*(unsigned short *)(temp_v5 + 0x496e);
    }
    if (temp_v11 && temp_v7 == 0) {
      bgmSwitchCurrent(temp_v5,*(unsigned int *)(temp_v5 + 0x49dc));
    }
    break;
  case '1':
    temp_v5 = btlGetMainState();
    if (*(int *)(psVar2 + 0x14) != 0) {
      temp_v4 = FUN_0039471c(*(unsigned int *)(psVar2 + 0x16));
    }
    else if (*(int *)(psVar2 + 0x26) != 0) {
      temp_v4 = FUN_0039474c();
    }
    else {
      temp_v4 = FUN_002bf80c(*(unsigned int *)(psVar2 + 0x16));
    }
    if (0 < psVar2[0x12]) {
      *(unsigned int *)(temp_v5 + 0x49e8) = temp_v4;
    }
    break;
  case '2':
    temp_v5 = btlGetMainState();
    if (0 < *(int *)(temp_v5 + 0x49e4)) {
      btlQueueKeyedScalarReflectAction(0,*(unsigned int *)(psVar2 + 4),*(int *)(temp_v5 + 0x49e4),0,0,0,0);
    }
    break;
  case '3':
    temp_v7 = *(unsigned int *)(*(int *)(psVar2 + 10) + 0x50);
    if ((temp_v7 & 1) != 0 && (temp_v7 & 0x80) != 0) {
      puVar9 = (unsigned int *)*param_1;
      btlMainFindEntryByListedId(reinterpret_cast<BtlMainState *>(puVar9), (int)*(short *)(*(int *)(psVar2 + 10) + 0x62));
      if ((*puVar9 & 1) != 0 && (*puVar9 & 0x20) != 0) {
        btlScriptQueueRequestIfIdle(*param_1);
      }
    }
    break;
  case '4':
    workAdoptGlobalHandle(g_btlAux);
  }
  if ((*(unsigned char *)((int)psVar2 + 5) & 1) == 0) {
    psVar2[1] = psVar2[1] - 1;
  }
  psVar2[3] = psVar2[3] + 1;
  goto joined_r0x00344f74;
}

} /* extern "C" */
