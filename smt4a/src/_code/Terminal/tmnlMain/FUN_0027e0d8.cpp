/* NON_MATCHING: romwright 0.5.0 decompilation of `FUN_0027e0d8` (_code @ 0x27e0d8, 0x1cd0 bytes) from smt4a.cxi.
 * build.py compiles it with the retail compiler and objdiff compares it with the retail bytes: remove this marker once it matches. */
#include <stdio.h>
#include "romwright_types.h"
#include "game/GameStateA.h"
#include "gamedata/GameFlags.h"
#include "gfx/CameraAnimationApply.h"
#include "gfx/CameraStereoDepth.h"

extern "C" {

int floatInterpolateOverDuration(...);
int FUN_003e5858(void);
int elementListSetShaderColor(...);
int modelOwnerSetSlotValueAndActivate(...);
int VectorFloatToUnsigned(double, int);

int asdSequenceRequest(...);
int jobStop(...);
int messageSetScriptDisplayMode(void);
int resourceListDestroy(void);
int asdMemFree(void);
int scrScriptProcessDestroy(void);
int placeWinRelease(void);
int messageSetMode(...);
int asdCameraInitAreas(void);
int resourceOwnerReleaseAndReset(...);
int placeWindowStartClose(void);
int gameStateClearFlag(void);
int naviMainSetFlagsAndActivate(...);
int mapPlaceSet(...);
int gameStateSetJumpRequest(...);
int useCounterSelectMode2(void);
int campCommonBgRelease(void);
int campButtonHelpRelease(void);
int FUN_003a2278(...);
int sysPlayVoice(...);
int linkHolderClearFlag(...);
int resourceOwnerReleaseAll(void);
int gameCounterAddSaturating(...);

int voiceRequestPlayFileByName(...);
int buttonHelpTransitionPresetFlags(...);
int resOwnerRunNodeHandlers(...);
int ptrListRemoveClearOwner(...);
int slotSetRequest(...);
int commandMenuRegisterItemCommands(...);
int scrRunOpcodesStub(...);
int useCounterStart(void);
int touchMenuClose(void);
int tmnlFindSlotForItem(...);
int msgWindowReset(void);
int buttonHelpSetPanelState(...);
int sortMenuAcquire(...);
int obj7ECSetPair(...);
int useCounterRelease(void);
int soundApplyValueOrStop(...);
int soundChannelStopAll(...);
int titleSetSlotValueState2(...);
int controllerGetSourceValue(...);
int linkHolderApplyFirst(...);
int slotTargetApplyActiveValue(...);
int linkHolderSetFlag(...);

int asdCameraInitializeDefaults(...);
int screenFadeStartIn(...);
int padQueryLogicalKey(...);
int asdLoadFileSyncNoContext(...);
int buttonHelpSetPreset(...);
int gameFlagIsSet(...);
int effPartCreateFromSource(void);
int skelNodePoseChain(void);
int asdLoadFileSyncDefault(void);
int placeWinStartText(...);
int titleRestartSlotState3(...);
int scrScriptProcessCreate(...);
int scrScriptProcessStartEntry(...);
int scrSetStringSlot(...);
int campCommonBgAcquire(void);
int placeWinCreate(void);
int campButtonHelpAcquire(void);
int FUN_0036b824(...);
int tmnlCollectDestinations(...);
int soundChannelRequestIfEnabled(...);
int controllerTargetNodeStart(...);
int linkedTargetSetFloat(...);
int moriModelManagerEnsureScene(...);
int modelSetDrawMode(...);

int asdLoadFileWithSize(...);
int cameraMatrixCacheSetLookAt(...);
int stereoCameraSetPerspective(...);
int asdOperatorNew(void);
int asdMemoryAllocTraced(...);
int effectNodeUpdateTransform(unsigned int);
int cameraAnimationSampleAndAdvance(...);
int _ZN9Obj557af8C1EPK21AsdAnimCameraResource(void);
int modelPlayClip(...);
int resourceOwnerLoadFileSync(void);
int moriModelContentLoadBody(...);
int FUN_0040ab7c(...);
int handleRegistryRegisterObject(...);
int resourceOwnerLoadNamed(...);
int playerLoadOutfitPartModel(unsigned int, unsigned int, int);
int playerModelStartBaseMotion(void);
int FUN_0045b538(...);
int VectorSignedToFloat(...);

typedef int romwright_code(...);
/* stack frame of void: 11 slot(s), 44 byte(s) */
typedef struct {
    unsigned int sp84; /* 0x84: local_84 */
    unsigned int sp88; /* 0x88: local_88 */
    unsigned int sp8C; /* 0x8c: local_8c */
    unsigned int sp90; /* 0x90: local_90 */
    unsigned int sp98; /* 0x98: local_98 */
    unsigned int sp9C; /* 0x9c: local_9c */
    unsigned int spA0; /* 0xa0: local_a0 */
    unsigned int spC0; /* 0xc0: local_c0 */
    unsigned int spE8; /* 0xe8: local_e8 */
    unsigned int sp114; /* 0x114: local_114 */
    unsigned int sp118; /* 0x118: local_118 */
} void_stack;

extern unsigned char LAB_0027e4bc; /* 0x27e4bc */
extern unsigned char LAB_0027e510; /* 0x27e510 */
extern unsigned char LAB_0027e52c; /* 0x27e52c */
extern unsigned char LAB_0027e548; /* 0x27e548 */
extern unsigned char LAB_0027e564; /* 0x27e564 */
extern unsigned char LAB_0027e888; /* 0x27e888 */
extern unsigned char LAB_0027e8a4; /* 0x27e8a4 */
extern unsigned char LAB_0027e8c0; /* 0x27e8c0 */
extern unsigned char LAB_0027e8dc; /* 0x27e8dc */
extern unsigned char LAB_0027ece0; /* 0x27ece0 */
extern unsigned char LAB_0027ecf8; /* 0x27ecf8 */
extern unsigned char LAB_0027ed10; /* 0x27ed10 */
extern unsigned char LAB_0027f148; /* 0x27f148 */
extern unsigned char LAB_0027f160; /* 0x27f160 */
extern unsigned char LAB_0027f174; /* 0x27f174 */
extern unsigned char LAB_0027fb98; /* 0x27fb98 */
extern unsigned char DAT_00526210; /* 0x526210 */
extern unsigned char DAT_00557c60; /* 0x557c60 */
extern int g_handleRegistry; /* 0x56fcc0 */
extern unsigned int *g_tmnl; /* 0x56fd30 */
extern char s_________0056fd3d[22]; /* 0x56fd3d */
extern unsigned int DAT_005f1600; /* 0x5f1600 */
extern unsigned char DAT_005f1748; /* 0x5f1748 */
extern int DAT_005f1a50; /* 0x5f1a50 */
extern unsigned char DAT_005f1ad5; /* 0x5f1ad5 */
extern int DAT_005f1b74; /* 0x5f1b74 */
extern int DAT_005f1b78; /* 0x5f1b78 */
extern unsigned int DAT_005f1b7c; /* 0x5f1b7c */

/* Unsupported intrinsic, declaration required: VectorSignedToFloat (CALLOTHER). */
/* Unsupported intrinsic, declaration required: NAN (FLOAT_NAN). */
#ifndef ROMWRIGHT_PIECE_2_2_DEFINED
#define ROMWRIGHT_PIECE_2_2_DEFINED
#define romwright_piece_2_2(upper, lower) ((unsigned int)(((unsigned int)(unsigned short)(upper) << 16) | (unsigned short)(lower)))
#endif
/* Unsupported intrinsic, declaration required: VectorFloatToUnsigned (CALLOTHER). */
/* Supplied declaration required: asdSequenceRequest. */
/* Supplied declaration required: asdLoadFileWithSize. */
/* Supplied declaration required: asdCameraInitializeDefaults. */
/* Supplied declaration required: screenFadeStartIn. */
extern int pairedAvailabilityGetState(unsigned int);
extern unsigned int messageVoiceBankGet(void);
/* Supplied declaration required: cameraMatrixCacheSetLookAt. */
/* Supplied declaration required: padQueryLogicalKey. */
/* Supplied declaration required: stereoCameraSetPerspective. */
extern unsigned int messageVoiceFlagsGet(void);
/* Supplied declaration required: asdOperatorNew. */
/* Supplied declaration required: voiceRequestPlayFileByName. */
/* Supplied declaration required: jobStop. */
extern int jobIsValid(unsigned int);
/* Supplied declaration required: asdLoadFileSyncNoContext. */
extern int padButtonRepeat(unsigned int);
/* Supplied declaration required: buttonHelpSetPreset. */
/* Supplied declaration required: buttonHelpTransitionPresetFlags. */
/* Supplied declaration required: messageSetScriptDisplayMode. */
/* Supplied declaration required: asdMemoryAllocTraced. */
/* Supplied declaration required: resourceListDestroy. */
/* Supplied declaration required: gameFlagIsSet. */
/* Supplied declaration required: asdMemFree. */
/* Supplied declaration required: effectNodeUpdateTransform. */
/* Supplied declaration required: scrScriptProcessDestroy. */
/* Supplied declaration required: resOwnerRunNodeHandlers. */
/* Supplied declaration required: placeWinRelease. */
/* Supplied declaration required: messageSetMode. */
/* Supplied declaration required: effPartCreateFromSource. */
/* Supplied declaration required: asdCameraInitAreas. */
/* Supplied declaration required: ptrListRemoveClearOwner. */
/* Supplied declaration required: resourceOwnerReleaseAndReset. */
/* Supplied declaration required: skelNodePoseChain. */
/* Supplied declaration required: floatInterpolateOverDuration. */
/* Supplied declaration required: slotSetRequest. */
extern int bgmGetStateById(unsigned int);
/* Supplied declaration required: asdLoadFileSyncDefault. */
/* Supplied declaration required: placeWinStartText. */
/* Supplied declaration required: placeWindowStartClose. */
/* Supplied declaration required: commandMenuRegisterItemCommands. */
/* Supplied declaration required: scrRunOpcodesStub. */
/* Supplied declaration required: titleRestartSlotState3. */
extern int messageMainIsWindowActive(void);
extern int useCounterIsFinished(void);
/* Supplied declaration required: useCounterStart. */
extern unsigned int gameDataGetPlayerName(void);
/* Supplied declaration required: touchMenuClose. */
/* Supplied declaration required: tmnlFindSlotForItem. */
/* Supplied declaration required: scrScriptProcessCreate. */
/* Supplied declaration required: scrScriptProcessStartEntry. */
extern int screenFadeIsBusy(void);
/* Supplied declaration required: msgWindowReset. */
/* Supplied declaration required: buttonHelpSetPanelState. */
extern int useCounterGetCurrentValue(void);
/* Supplied declaration required: gameStateClearFlag. */
/* Supplied declaration required: naviMainSetFlagsAndActivate. */
/* Supplied declaration required: scrSetStringSlot. */
/* Supplied declaration required: campCommonBgAcquire. */
/* Supplied declaration required: placeWinCreate. */
/* Supplied declaration required: sortMenuAcquire. */
extern int effectTimelineChildrenFit(unsigned int);
/* Supplied declaration required: mapPlaceSet. */
/* Supplied declaration required: gameStateSetJumpRequest. */
/* Supplied declaration required: useCounterSelectMode2. */
/* Supplied declaration required: obj7ECSetPair. */
/* Supplied declaration required: campButtonHelpAcquire. */
/* Supplied declaration required: campCommonBgRelease. */
/* Supplied declaration required: useCounterRelease. */
/* Supplied declaration required: FUN_0036b824. */
/* Supplied declaration required: campButtonHelpRelease. */
/* Supplied declaration required: tmnlCollectDestinations. */
/* Supplied declaration required: FUN_003a2278. */
/* Supplied declaration required: sysPlayVoice. */
/* Supplied declaration required: soundApplyValueOrStop. */
/* Supplied declaration required: soundChannelRequestIfEnabled. */
/* Supplied declaration required: soundChannelStopAll. */
/* Supplied declaration required: titleSetSlotValueState2. */
extern int linkHolderCallFirst(unsigned int);
/* Supplied declaration required: controllerGetSourceValue. */
/* Supplied declaration required: controllerTargetNodeStart. */
/* Supplied declaration required: linkHolderApplyFirst. */
/* Supplied declaration required: slotTargetApplyActiveValue. */
extern int linkHolderCheckFirst(unsigned int);
/* Supplied declaration required: linkedTargetSetFloat. */
/* Supplied declaration required: FUN_003e5858. */
extern int fourPtrsAllNull(unsigned int);
/* Supplied declaration required: linkHolderSetFlag. */
/* Supplied declaration required: linkHolderClearFlag. */
/* Supplied declaration required: resourceOwnerReleaseAll. */
extern unsigned int *_ZN9Obj557ae8C1Ev(void);
/* Supplied declaration required: controllerApplyAtUnitScale. */
/* Supplied declaration required: cameraAnimationSampleAndAdvance. */
/* Supplied declaration required: _ZN9Obj557af8C1EPK21AsdAnimCameraResource. */
/* Supplied declaration required: elementListSetShaderColor. */
/* Supplied declaration required: modelPlayClip. */
/* Supplied declaration required: modelOwnerSetSlotValueAndActivate. */
/* Supplied declaration required: gameCounterAddSaturating. */
/* Supplied declaration required: resourceOwnerLoadFileSync. */
/* Supplied declaration required: moriModelContentLoadBody. */
/* Supplied declaration required: FUN_0040ab7c. */
extern int moriModelContentIsLoaded(unsigned int);
extern unsigned int modelListInit(void);
/* Supplied declaration required: handleRegistryRegisterObject. */
/* Supplied declaration required: moriModelManagerEnsureScene. */
extern int FUN_0040af60(int);
/* Supplied declaration required: resourceOwnerLoadNamed. */
/* Supplied declaration required: playerLoadOutfitPartModel. */
/* Supplied declaration required: playerModelStartBaseMotion. */
/* Supplied declaration required: FUN_0045b538. */
/* Supplied declaration required: modelSetDrawMode. */
extern int animationChannelsAllFinished(unsigned int);

unsigned int FUN_0027e0d8(void)

{
/* irregular: 2 goto(s); irregular input(s): in_fpscr, in_s0; 98 native warning(s); review required */
  short temp_v0;
  unsigned char temp_v1;
  unsigned int *puVar3;
  char temp_v2;
  int temp_v3;
  unsigned int *puVar6;
  unsigned int temp_v4;
  unsigned int *puVar8;
  unsigned char *puVar9;
  unsigned int temp_v5;
  unsigned int temp_v6;
  int temp_v7;
  unsigned int in_fpscr;
  int in_s0;
  float temp_v8;
  float temp_v9;
  int temp_v10;
  unsigned char temp_v11 [4];
  unsigned char temp_v12 [8];
  unsigned char temp_v13 [12];
  unsigned char temp_v14 [12];
  int temp_v15;
  unsigned char temp_v16 [4];
  unsigned int temp_v17;
  unsigned int uStack_bc;
  unsigned int uStack_b8;
  unsigned int uStack_b4;
  unsigned int uStack_b0;
  unsigned int uStack_ac;
  unsigned int uStack_a8;
  unsigned int uStack_a4;
  unsigned int temp_v18;
  unsigned int temp_v19;
  unsigned int temp_v20;
  unsigned int uStack_94;
  unsigned int temp_v21;
  unsigned int temp_v22;
  unsigned int temp_v23;
  unsigned int temp_v24;
  unsigned char temp_v25 [28];
  
  puVar3 = g_tmnl;
  if ((unsigned int)g_tmnl[4] >= 2) {
    temp_v8 = (float)VectorSignedToFloat(g_tmnl[0x15],(unsigned char)(in_fpscr >> 0x16) & 3);
    temp_v7 = g_tmnl[g_tmnl[0x159] + 0x12];
    temp_v9 = *(float *)(**(int **)(*(int *)(temp_v7 + 0x34) + 0x90) + 8);
    temp_v6 = (in_fpscr & 0xfffffff) | ((unsigned int)(temp_v9 < temp_v8) << 0x1f) |
             ((unsigned int)(temp_v9 == temp_v8) << 0x1e);
    in_fpscr = temp_v6 | ((unsigned int)((temp_v9 != temp_v9) || (temp_v8 != temp_v8)) << 0x1c);
    temp_v1 = (unsigned char)(temp_v6 >> 0x18);
    if (!((unsigned char)((temp_v1 >> 6) & 1) || temp_v1 >> 7 != ((unsigned char)(in_fpscr >> 0x1c) & 1))) {
      cameraAnimationSampleAndAdvance(temp_v7,temp_v11,0);
    }
    else {
      cameraAnimationSampleAndAdvance(temp_v7,temp_v11,0);
    }
    puVar3[0x15] = puVar3[0x15] + 1;
    asdCameraSetStereoDepth(puVar3 + 0x16, 5.0f, 1.0f);
    cameraMatrixCacheSetLookAt(puVar3 + 0x16,temp_v11,temp_v13,temp_v14);
    stereoCameraSetPerspective(puVar3 + 0x16,1);
    temp_v7 = 0;
    in_s0 = temp_v15;
    do {
      if (*(char *)(puVar3 + temp_v7 * 3 + 0x160) != '\0') {
        effectNodeUpdateTransform(puVar3[temp_v7 * 3 + 0x15f]);
        temp_v3 = effectTimelineChildrenFit(puVar3[temp_v7 * 3 + 0x15f]);
        if (temp_v3 != 0) {
          *(unsigned char *)(puVar3 + temp_v7 * 3 + 0x160) = 0;
        }
      }
      temp_v7 = temp_v7 + 1;
    } while (temp_v7 < 4);
  }
  puVar8 = g_tmnl;
  switch(puVar3[4]) {
  case 0:
    temp_v7 = 0x130;
    asdOperatorNew();
    puVar6 = (unsigned int *)0x0;
    if (temp_v7 != 0) {
      puVar6 = (unsigned int *)_ZN9Obj557ae8C1Ev();
      *puVar6 = (unsigned int)&DAT_00557c60;
    }
    puVar8[0xf] = (unsigned int)puVar6;
    playerModelStartBaseMotion();
    temp_v6 = 0;
    do {
      playerLoadOutfitPartModel(puVar8[0xf],temp_v6 & 0xff,0x1c0);
      temp_v6 = temp_v6 + 1;
    } while ((int)temp_v6 < 3);
    temp_v2 = s_________0056fd3d[(unsigned int)*(unsigned char *)((int)puVar8 + 9) * 0x3c];
    puVar8[0x15d] = (int)temp_v2;
    if (temp_v2 != 0) {
      temp_v7 = 0x20;
      asdMemoryAllocTraced(0x20,&LAB_0027e4bc,0x356);
      temp_v4 = 0;
      if (temp_v7 != 0) {
        temp_v4 = modelListInit();
      }
      puVar8[0x11] = temp_v4;
      resourceOwnerLoadFileSync();
      moriModelContentLoadBody(puVar8[0x11],0);
      FUN_0045b538(*(int *)(puVar8[0x11] + 0xc) + 0xc);
      temp_v4 = *(unsigned int *)(puVar8[0x11] + 4);
      handleRegistryRegisterObject(g_handleRegistry,temp_v4);
      modelPlayClip(temp_v4,0,2);
    }
    else {
      temp_v7 = 0x20;
      asdMemoryAllocTraced(0x20,&LAB_0027e4bc,0x345);
      temp_v4 = 0;
      if (temp_v7 != 0) {
        temp_v4 = modelListInit();
      }
      puVar8[0x10] = temp_v4;
      resourceOwnerLoadFileSync();
      FUN_0040ab7c(puVar8[0x10],0);
      moriModelContentLoadBody(puVar8[0x10],0);
      FUN_0045b538(*(int *)(puVar8[0x10] + 0xc) + 0xc);
      temp_v4 = *(unsigned int *)(puVar8[0x10] + 4);
      handleRegistryRegisterObject(g_handleRegistry,temp_v4);
      modelPlayClip(temp_v4,0,2);
    }
    asdLoadFileWithSize(&LAB_0027e510,temp_v25,1);
    temp_v7 = 0x48;
    asdMemoryAllocTraced(0x48,&LAB_0027e4bc,0x378);
    if (temp_v7 != 0) {
      _ZN9Obj557af8C1EPK21AsdAnimCameraResource();
    }
    puVar8[0x12] = temp_v7;
    controllerApplyAtUnitScale(reinterpret_cast<void *>(temp_v7), temp_v11, 0);
    asdLoadFileWithSize(&LAB_0027e52c,temp_v25,1);
    temp_v7 = 0x48;
    asdMemoryAllocTraced(0x48,&LAB_0027e4bc,0x37c);
    if (temp_v7 != 0) {
      _ZN9Obj557af8C1EPK21AsdAnimCameraResource();
    }
    puVar8[0x13] = temp_v7;
    controllerApplyAtUnitScale(reinterpret_cast<void *>(temp_v7), temp_v11, 0);
    asdLoadFileWithSize(&LAB_0027e548,temp_v25,1);
    temp_v7 = 0x48;
    asdMemoryAllocTraced(0x48,&LAB_0027e4bc,0x380);
    if (temp_v7 != 0) {
      _ZN9Obj557af8C1EPK21AsdAnimCameraResource();
    }
    puVar8[0x14] = temp_v7;
    controllerApplyAtUnitScale(reinterpret_cast<void *>(temp_v7), temp_v11, 0);
    puVar8[0x159] = 0xffffffff;
    temp_v7 = g_handleRegistry;
    resourceOwnerLoadNamed(g_handleRegistry,&LAB_0027e564);
    temp_v3 = FUN_0040af60(temp_v7);
    if (temp_v3 != 0) {
      moriModelManagerEnsureScene(temp_v7,1);
    }
    modelSetDrawMode(puVar8,2);
    asdCameraInitializeDefaults(puVar8 + 0x16,1);
    temp_v8 = (float)VectorSignedToFloat(puVar8[0x15],(unsigned char)(in_fpscr >> 0x16) & 3);
    temp_v7 = puVar8[puVar8[0x159] + 0x12];
    temp_v9 = *(float *)(**(int **)(*(int *)(temp_v7 + 0x34) + 0x90) + 8);
    temp_v6 = (in_fpscr & 0xfffffff) | ((unsigned int)(temp_v9 < temp_v8) << 0x1f) |
             ((unsigned int)(temp_v9 == temp_v8) << 0x1e);
    in_fpscr = temp_v6 | ((unsigned int)((temp_v9 != temp_v9) || (temp_v8 != temp_v8)) << 0x1c);
    temp_v1 = (unsigned char)(temp_v6 >> 0x18);
    if (!((unsigned char)((temp_v1 >> 6) & 1) || temp_v1 >> 7 != ((unsigned char)(in_fpscr >> 0x1c) & 1))) {
      cameraAnimationSampleAndAdvance(temp_v7,temp_v11,0);
    }
    else {
      cameraAnimationSampleAndAdvance(temp_v7,temp_v11,0);
    }
    puVar8[0x15] = puVar8[0x15] + 1;
    asdCameraSetStereoDepth(puVar8 + 0x16, 5.0f, 1.0f);
    cameraMatrixCacheSetLookAt(puVar8 + 0x16,temp_v11,temp_v13,temp_v14);
    stereoCameraSetPerspective(puVar8 + 0x16,1);
    FUN_0036b824(puVar8 + 0x16);
    *(unsigned int **)(g_handleRegistry + 0xc) = puVar8 + 0x16;
    placeWinCreate();
    campCommonBgAcquire();
    campButtonHelpAcquire();
    puVar9 = &LAB_0027e888;
    asdLoadFileSyncNoContext(&LAB_0027e888,temp_v16,1,0x80);
    puVar8[0x15e] = (unsigned int)puVar9;
    puVar9 = &LAB_0027e8a4;
    asdLoadFileSyncNoContext(&LAB_0027e8a4,temp_v16,1,0x80);
    puVar8[0x161] = (unsigned int)puVar9;
    puVar9 = &LAB_0027e8c0;
    asdLoadFileSyncNoContext(&LAB_0027e8c0,temp_v16,1,0x80);
    puVar8[0x164] = (unsigned int)puVar9;
    puVar9 = &LAB_0027e8dc;
    asdLoadFileSyncNoContext(&LAB_0027e8dc,temp_v16,1,0x80);
    puVar8[0x167] = (unsigned int)puVar9;
    temp_v17 = 0;
    uStack_bc = 0x42c80000;
    uStack_b8 = 0;
    uStack_b4 = 0x3f800000;
    uStack_b0 = 0;
    uStack_ac = 0x42c80000;
    uStack_a8 = 0;
    uStack_a4 = 0x3f800000;
    temp_v23 = 0;
    temp_v22 = 0x42c80000;
    temp_v21 = 0;
    temp_v19 = 0x42c80000;
    temp_v18 = 0;
    temp_v20 = 0;
    uStack_94 = 0x3f800000;
    temp_v24 = 0x3f800000;
    temp_v7 = 0;
    do {
      temp_v4 = puVar8[temp_v7 * 3 + 0x15e];
      effPartCreateFromSource();
      puVar8[temp_v7 * 3 + 0x15f] = temp_v4;
      skelNodePoseChain();
      temp_v3 = temp_v7 + 1;
      *(unsigned char *)(puVar8 + temp_v7 * 3 + 0x160) = 0;
      temp_v7 = temp_v3;
    } while (temp_v3 < 4);
    *(unsigned char *)((int)puVar8 + 6) = 0;
    temp_v4 = gameDataGetPlayerName();
    scrSetStringSlot(0x33,temp_v4);
    temp_v7 = bgmGetStateById(0x1000040);
    if (temp_v7 != 1) {
      soundChannelRequestIfEnabled(0x1000040,0,0x3c);
    }
    puVar3[4] = 2;
    puVar3[5] = 0;
    *(unsigned char *)((int)puVar3 + 0x571) = 0;
    break;
  case 1:
    temp_v7 = padButtonRepeat(4);
    if (temp_v7 != 0) {
      temp_v6 = *(unsigned char *)((int)puVar3 + 9) - 1;
      if (temp_v6 >= 0x16) {
        temp_v2 = '\0';
      }
      else if ((int)temp_v6 < 0) {
        temp_v2 = '\x15';
      }
      else {
        temp_v2 = *(unsigned char *)((int)puVar3 + 9) - 1;
      }
      *(char *)((int)puVar3 + 9) = temp_v2;
    }
    temp_v7 = padButtonRepeat(3);
    if (temp_v7 != 0) {
      if (*(unsigned char *)((int)puVar3 + 9) + 1 >= 0x16) {
        temp_v2 = '\0';
      }
      else {
        temp_v2 = *(unsigned char *)((int)puVar3 + 9) + 1;
      }
      *(char *)((int)puVar3 + 9) = temp_v2;
    }
    temp_v7 = 0;
    padQueryLogicalKey(0,1);
    if (temp_v7 != 0) {
      puVar3[4] = 0;
      puVar3[5] = 0;
      titleRestartSlotState3(0,0xff);
      titleRestartSlotState3(1,0xff);
    }
    break;
  case 2:
    temp_v7 = fourPtrsAllNull(puVar3[0xf]);
    if (temp_v7 == 0) break;
    controllerTargetNodeStart(puVar3[0xf],0);
    linkedTargetSetFloat(puVar3[0xf]);
    puVar3[6] = g_gameState.mapId;
    puVar3[7] = DAT_005f1600;
    puVar9 = &LAB_0027ece0;
    asdLoadFileSyncDefault();
    puVar3[8] = (unsigned int)puVar9;
    puVar9 = &LAB_0027ecf8;
    asdLoadFileSyncDefault();
    puVar3[9] = (unsigned int)puVar9;
    temp_v7 = puVar3[8];
    scrScriptProcessCreate(temp_v7,puVar9);
    puVar3[10] = temp_v7;
    *(unsigned int *)(temp_v7 + 0x108) = 2;
    scrSetStringSlot(0x28,s_________0056fd3d + (unsigned int)*(unsigned char *)((int)puVar3 + 9) * 0x3c + 2);
    puVar9 = &LAB_0027ed10;
    asdLoadFileSyncDefault();
    puVar3[0xe] = (unsigned int)puVar9;
    temp_v7 = pairedAvailabilityGetState(0);
    if (temp_v7 == 3) {
      screenFadeStartIn(0,10,0xff);
    }
    temp_v7 = pairedAvailabilityGetState(1);
    if (temp_v7 == 3) {
      screenFadeStartIn(1,10,0xff);
    }
    temp_v7 = gameFlagIsSet(0x133);
    if ((temp_v7 != 0) && (temp_v7 = gameFlagIsSet(0x134), temp_v7 == 0)) {
      temp_v4 = 0xf;
    }
    else {
      temp_v7 = gameFlagIsSet(0x304);
      if (temp_v7 == 0) {
        if ((*(int *)((unsigned int)*(unsigned char *)((int)puVar3 + 9) * 0x3c + 0x56fd70) != 0x617) &&
           (temp_v7 = gameFlagIsSet(), temp_v7 == 0)) {
          puVar3[4] = 0x13;
          puVar3[5] = 0;
          buttonHelpSetPreset(0xa7);
          scrScriptProcessStartEntry(puVar3[10],0x16);
          gameFlagSetValue(*(unsigned int *)((unsigned int)*(unsigned char *)((int)puVar3 + 9) * 0x3c + 0x56fd70), 1, 1);
          break;
        }
        tmnlCollectDestinations(puVar3);
        sprintf((char *)temp_v12,(const char *)&DAT_00526210,
                     s_________0056fd3d + (unsigned int)*(unsigned char *)((int)g_tmnl + 9) * 0x3c + 2);
        placeWinStartText(temp_v12);
        puVar3[4] = 4;
        puVar3[5] = 0;
        buttonHelpSetPreset(0xbf);
        if (puVar3[0x180] == 0) {
          buttonHelpSetPreset(0xa7);
          scrScriptProcessStartEntry(puVar3[10],0x13);
          temp_v4 = 0xd;
          puVar3[4] = temp_v4;
          break;
        }
        scrScriptProcessStartEntry(puVar3[10],*(unsigned int *)((unsigned int)*(unsigned char *)((int)puVar3 + 9) * 0x3c + 0x56fd6c))
        ;
        buttonHelpSetPreset(0xa8);
        sortMenuAcquire(0xffffffff,2);
        obj7ECSetPair(puVar3[6],puVar3[7]);
        commandMenuRegisterItemCommands(puVar3);
        useCounterStart();
        puVar3[4] = 4;
        break;
      }
      buttonHelpSetPreset(0xa7);
      scrScriptProcessStartEntry(puVar3[10],0x14);
      temp_v4 = 0xd;
    }
    puVar3[4] = temp_v4;
    break;
  case 4:
    if (puVar3[5] != 0) {
      if (puVar3[5] == 1) {
        temp_v7 = messageMainIsWindowActive();
        if (temp_v7 != 0) {
          msgWindowReset();
        }
        temp_v7 = scrRunOpcodesStub(puVar3[10]);
        if (temp_v7 != 2) break;
        temp_v0 = *(short *)puVar3[puVar3[3] + 0x16a];
        if ((temp_v0 < 200) || (*(char *)((int)puVar3 + 6) == '\0')) {
          if (temp_v0 != 0x17) {
            if (temp_v0 == 0x16) {
              temp_v2 = *(char *)(puVar3 + 2);
              goto joined_r0x0027edb8;
            }
          }
          else {
            temp_v2 = *(char *)((int)puVar3 + 7);
joined_r0x0027edb8:
            if (temp_v2 != '\0') goto LAB_0027edcc;
          }
          buttonHelpSetPreset(0xbf);
          temp_v4 = messageVoiceFlagsGet();
          temp_v5 = messageVoiceBankGet();
          in_s0 = 0x3f34fdf4;
          voiceRequestPlayFileByName(&LAB_0027f148,temp_v5,temp_v4,1);
          *(unsigned char *)((int)puVar3 + 0x571) = 1;
          puVar3[4] = 0xe;
          puVar3[5] = 0;
        }
        else {
LAB_0027edcc:
          scrScriptProcessStartEntry(puVar3[10],0x12);
          puVar3[4] = 0xc;
          puVar3[5] = 0;
        }
      }
    }
    else {
      scrRunOpcodesStub(puVar3[10]);
      temp_v7 = useCounterIsFinished();
      if (temp_v7 != 0) {
        useCounterRelease();
        puVar3[4] = 0x12;
        puVar3[5] = 0;
        slotSetRequest(0,10,0xff);
        slotSetRequest(1,10,0xff);
        msgWindowReset();
      }
      else {
        temp_v7 = useCounterGetCurrentValue();
        if (temp_v7 != 0x69) {
          puVar8 = puVar3;
          tmnlFindSlotForItem(puVar3,temp_v7);
          puVar3[3] = (unsigned int)puVar8;
          if (*(short *)puVar3[(int)puVar8 + 0x16a] >= 0xc9) {
            temp_v4 = gameDataGetPlayerName();
            scrSetStringSlot(0x28,temp_v4);
          }
          else {
            scrSetStringSlot(0x28,(int)puVar3[(int)puVar8 + 0x16a] + 7);
          }
          msgWindowReset();
          puVar3[5] = 1;
        }
      }
    }
    temp_v7 = linkHolderCallFirst(puVar3[0xf]);
    if ((temp_v7 != 0x13) || (controllerGetSourceValue(puVar3[0xf]), in_s0 < 0x41a00000)) break;
    slotTargetApplyActiveValue(puVar3[0xf]);
    temp_v4 = puVar3[0xf];
    linkedTargetSetFloat(temp_v4);
    break;
  case 5:
    temp_v7 = linkHolderCheckFirst(puVar3[0xf]);
    if (temp_v7 != 0) {
      linkHolderApplyFirst(puVar3[0xf],0);
    }
    temp_v7 = 6;
    padQueryLogicalKey(6,2);
    if (temp_v7 == 0) {
      temp_v7 = 9;
      padQueryLogicalKey(9,2);
      if (temp_v7 == 0) {
        temp_v7 = 1;
        padQueryLogicalKey();
        if (temp_v7 == 0) {
          temp_v8 = (float)VectorSignedToFloat(puVar3[0x15],(unsigned char)(in_fpscr >> 0x16) & 3);
          temp_v9 = *(float *)(**(int **)(*(int *)(puVar3[puVar3[0x159] + 0x12] + 0x34) + 0x90) + 8);
          temp_v6 = (in_fpscr & 0xfffffff) | ((unsigned int)(temp_v9 < temp_v8) << 0x1f);
          in_fpscr = temp_v6 | ((unsigned int)((temp_v9 != temp_v9) || (temp_v8 != temp_v8)) << 0x1c);
          if (((unsigned char)(temp_v6 >> 0x1f) == ((unsigned char)(in_fpscr >> 0x1c) & 1)) ||
             (temp_v7 = animationChannelsAllFinished(*(unsigned int *)(puVar3[puVar3[0x15d] + 0x10] + 4)), temp_v7 == 0)
             ) {
            temp_v8 = (float)VectorSignedToFloat(puVar3[0x15],(unsigned char)(in_fpscr >> 0x16) & 3);
            temp_v7 = (int)temp_v8;
            if ((temp_v7 >= 6) && (temp_v3 = pairedAvailabilityGetState(0), temp_v3 == 3)) {
              titleSetSlotValueState2(0,8);
            }
            if (temp_v7 != 0xb4) {
              if (temp_v7 != 0x13f) {
                if (temp_v7 == 0x144) {
                  linkHolderSetFlag(puVar3[0xf]);
                  break;
                }
                if (temp_v7 != 0x17f) break;
                puVar3[4] = 6;
                puVar3[5] = 0;
                break;
              }
              *(unsigned char *)(puVar3 + 0x163) = 1;
              temp_v4 = puVar3[0x162];
            }
            else {
              *(unsigned char *)(puVar3 + 0x160) = 1;
              temp_v4 = puVar3[0x15f];
            }
            resOwnerRunNodeHandlers(temp_v4);
          }
          else {
            puVar3[4] = 6;
            puVar3[5] = 0;
          }
          break;
        }
      }
    }
    temp_v7 = VectorSignedToFloat(puVar3[0x15],(unsigned char)(in_fpscr >> 0x16) & 3);
    if (temp_v7 >= 0x40c00001) {
      puVar3[4] = 6;
      puVar3[5] = 0;
      *(unsigned char *)(puVar3 + 0x15c) = 1;
    }
    break;
  case 6:
    temp_v7 = gameFlagIsSet(0x133);
    if ((temp_v7 == 0) || (temp_v7 = gameFlagIsSet(0x134), temp_v7 != 0)) {
      if (*(char *)(puVar3 + 0x15c) != '\0') {
        slotSetRequest(0,10,0xff);
        slotSetRequest(1,10,0xff);
      }
      else {
        slotSetRequest(0,0x14,0xff);
        slotSetRequest(1,0x14,0xff);
      }
      puVar3[4] = 7;
      puVar3[5] = 0;
    }
    else {
      puVar3[4] = 0x10;
      slotSetRequest(0,10,0xff);
      slotSetRequest(1,10,0xff);
      puVar3[5] = 0;
    }
    break;
  case 7:
    temp_v7 = screenFadeIsBusy();
    if (temp_v7 != 0) break;
    touchMenuClose();
    useCounterRelease();
    buttonHelpSetPanelState(0);
    linkHolderSetFlag(puVar3[0xf]);
    *(unsigned char *)(puVar3 + 0x160) = 0;
    *(unsigned char *)(puVar3 + 0x163) = 0;
    temp_v7 = puVar3[3];
    puVar3[6] = (int)*(short *)puVar3[temp_v7 + 0x16a];
    puVar3[7] = (int)*(char *)(puVar3[temp_v7 + 0x16a] + 2);
    temp_v3 = 0;
    do {
      if (temp_v3 * 0x3c + 0x56fd38 == puVar3[temp_v7 + 0x16a]) {
        *(char *)((int)puVar3 + 9) = (char)temp_v3;
        break;
      }
      temp_v3 = temp_v3 + 1;
    } while (temp_v3 < 0x16);
    tmnlCollectDestinations(puVar3);
    if (*(char *)(puVar3 + 0x15c) == '\0') {
      if (puVar3[puVar3[0x15d] + 0x10] != 0) {
        ptrListRemoveClearOwner(g_handleRegistry,*(unsigned int *)(puVar3[puVar3[0x15d] + 0x10] + 4));
        if ((int *)puVar3[puVar3[0x15d] + 0x10] != (int *)0x0) {
          (**(romwright_code **)(*(int *)puVar3[puVar3[0x15d] + 0x10] + 4))();
          puVar3[puVar3[0x15d] + 0x10] = 0;
        }
      }
    }
    puVar3[0x15d] = (int)s_________0056fd3d[(unsigned int)*(unsigned char *)((int)puVar3 + 9) * 0x3c];
    puVar3[4] = 8;
    puVar3[5] = 0;
    buttonHelpTransitionPresetFlags(3);
    if (*(char *)(puVar3 + 0x15c) == '\0') break;
    soundChannelStopAll(0xf);
    soundApplyValueOrStop(0x10000b2,0);
    sysPlayVoice(0x10000b3);
    temp_v4 = 0x12;
    puVar3[4] = temp_v4;
    break;
  case 8:
    if (puVar3[0x15d] != 0) {
      temp_v7 = 0x20;
      asdMemoryAllocTraced(0x20,&LAB_0027e4bc,0x72b);
      temp_v4 = 0;
      if (temp_v7 != 0) {
        temp_v4 = modelListInit();
      }
      puVar3[0x11] = temp_v4;
      resourceOwnerLoadFileSync();
      moriModelContentLoadBody(puVar3[0x11],0);
      FUN_0045b538(*(int *)(puVar3[0x11] + 0xc) + 0xc);
    }
    else {
      temp_v7 = 0x20;
      asdMemoryAllocTraced(0x20,&LAB_0027e4bc,0x725);
      temp_v4 = 0;
      if (temp_v7 != 0) {
        temp_v4 = modelListInit();
      }
      puVar3[0x10] = temp_v4;
      resourceOwnerLoadFileSync();
      moriModelContentLoadBody(puVar3[0x10],0);
      FUN_0045b538(*(int *)(puVar3[0x10] + 0xc) + 0xc);
    }
    puVar3[4] = 9;
  case 9:
    temp_v7 = moriModelContentIsLoaded(puVar3[puVar3[0x15d] + 0x10]);
    if (temp_v7 != 0) {
      handleRegistryRegisterObject(g_handleRegistry,*(unsigned int *)(puVar3[puVar3[0x15d] + 0x10] + 4));
      if (*(char *)(puVar3 + 0x15c) != '\0') {
        modelSetDrawMode(puVar3,2);
        *(unsigned char *)(puVar3 + 0x15a) = 1;
        puVar3[0x15b] = 0x88;
        controllerTargetNodeStart(puVar3[0xf],0x1a);
        titleSetSlotValueState2(0,10);
        titleSetSlotValueState2(1,10);
      }
      else {
        modelSetDrawMode(puVar3,1);
        *(unsigned char *)(puVar3 + 0x15a) = 1;
        puVar3[0x15b] = 0;
        controllerTargetNodeStart(puVar3[0xf],0x1a);
        titleSetSlotValueState2(0,0x14);
        titleSetSlotValueState2(1,0x14);
      }
      puVar3[4] = 10;
      puVar3[5] = 0;
    }
    break;
  case 10:
    temp_v7 = screenFadeIsBusy();
    if (temp_v7 != 0) break;
    if (*(char *)(puVar3 + 0x15c) == '\0') {
      if (puVar3[0x15b] == 0x56) {
        sprintf((char *)temp_v12,(const char *)&DAT_00526210,
                     s_________0056fd3d + (unsigned int)*(unsigned char *)((int)g_tmnl + 9) * 0x3c + 2);
        placeWinStartText(temp_v12);
        if (*(char *)(puVar3 + 0x15c) != '\0') {
          puVar3[4] = 0xb;
          puVar3[5] = 0;
          break;
        }
      }
      if ((int)puVar3[0x15b] < 0x88) break;
    }
    puVar3[4] = 0xb;
    puVar3[5] = 0;
    break;
  case 0xb:
    buttonHelpSetPreset(0xbf);
    buttonHelpSetPanelState(0);
    puVar3[5] = 0;
    slotSetRequest(0,0x14,0xff);
    slotSetRequest(1,0x14,0xff);
    puVar3[4] = 0x12;
    break;
  case 0xc:
    temp_v7 = scrRunOpcodesStub(puVar3[10]);
    if (temp_v7 == 2) {
      puVar3[4] = 4;
      puVar3[5] = 0;
      useCounterSelectMode2();
    }
    break;
  case 0xd:
    temp_v7 = scrRunOpcodesStub(puVar3[10]);
    if (temp_v7 == 2) {
      puVar3[4] = 0x12;
      puVar3[5] = 0;
      slotSetRequest(0,10,0xff);
      slotSetRequest(1,10,0xff);
    }
    break;
  case 0xe:
    temp_v7 = scrRunOpcodesStub(puVar3[10]);
    if (temp_v7 != 2) break;
    gameCounterAddSaturating(0x21,1);
    *(unsigned char *)(puVar3 + 0x15c) = 0;
    sysPlayVoice(0x10000b2);
    placeWindowStartClose();
    buttonHelpSetPreset(0x59);
    puVar3[4] = 5;
    puVar3[5] = 0;
    if (*(char *)(puVar3 + 0x15a) != '\0') {
      linkHolderClearFlag(puVar3[0xf]);
      linkHolderApplyFirst(puVar3[0xf],0x13);
      *(unsigned char *)(puVar3 + 0x15a) = 0;
    }
    titleRestartSlotState3(0,0xff);
    *(unsigned char *)(puVar3 + 0x160) = 0;
    *(unsigned char *)(puVar3 + 0x163) = 0;
    *(unsigned char *)(puVar3 + 0x166) = 0;
    *(unsigned char *)(puVar3 + 0x169) = 0;
    modelSetDrawMode(puVar3,0);
    controllerTargetNodeStart(puVar3[0xf],0x13);
    temp_v4 = puVar3[0xf];
    linkedTargetSetFloat(temp_v4);
    break;
  case 0xf:
    gameCounterAddSaturating(0x21,1);
    *(unsigned char *)(puVar3 + 0x15c) = 0;
    sysPlayVoice(0x10000b2);
    placeWindowStartClose();
    buttonHelpSetPreset(0x59);
    puVar3[4] = 5;
    puVar3[5] = 0;
    if (*(char *)(puVar3 + 0x15a) != '\0') {
      linkHolderClearFlag(puVar3[0xf]);
      linkHolderApplyFirst(puVar3[0xf],0x13);
      *(unsigned char *)(puVar3 + 0x15a) = 0;
    }
    titleRestartSlotState3(0,0xff);
    *(unsigned char *)(puVar3 + 0x160) = 0;
    *(unsigned char *)(puVar3 + 0x163) = 0;
    *(unsigned char *)(puVar3 + 0x166) = 0;
    *(unsigned char *)(puVar3 + 0x169) = 0;
    modelSetDrawMode(puVar3,0);
    controllerTargetNodeStart(puVar3[0xf],0x13);
    linkedTargetSetFloat(puVar3[0xf]);
    break;
  case 0x10:
    temp_v7 = screenFadeIsBusy();
    if (temp_v7 == 0) {
      puVar9 = &LAB_0027f160;
      asdLoadFileSyncDefault();
      puVar3[0xb] = (unsigned int)puVar9;
      puVar9 = &LAB_0027f174;
      asdLoadFileSyncDefault();
      puVar3[0xc] = (unsigned int)puVar9;
      temp_v7 = puVar3[0xb];
      scrScriptProcessCreate(temp_v7,puVar9);
      puVar3[0xd] = temp_v7;
      *(unsigned int *)(temp_v7 + 0x108) = 2;
      scrScriptProcessStartEntry(puVar3[0xd],1);
      FUN_003a2278(1);
      puVar3[4] = 0x11;
      puVar3[5] = 0;
    }
    break;
  case 0x11:
    temp_v7 = scrRunOpcodesStub(puVar3[0xd]);
    if (temp_v7 != 2) break;
    if (puVar3[0xd] != 0) {
      scrScriptProcessDestroy();
      puVar3[0xd] = 0;
    }
    if (puVar3[0xb] != 0) {
      asdMemFree();
      puVar3[0xb] = 0;
    }
    if (puVar3[0xc] != 0) {
      asdMemFree();
      puVar3[0xc] = 0;
    }
    temp_v4 = 0x12;
    puVar3[4] = temp_v4;
    break;
  case 0x12:
    temp_v7 = messageMainIsWindowActive();
    if (temp_v7 != 0) {
      msgWindowReset();
    }
    temp_v7 = scrRunOpcodesStub(puVar3[10]);
    if ((temp_v7 == 2) && (temp_v7 = screenFadeIsBusy(), temp_v7 == 0)) {
      if (puVar3[10] != 0) {
        scrScriptProcessDestroy();
        puVar3[10] = 0;
      }
      if (puVar3[8] != 0) {
        asdMemFree();
        puVar3[8] = 0;
      }
      if (puVar3[9] != 0) {
        asdMemFree();
        puVar3[9] = 0;
      }
      if (puVar3[0xe] != 0) {
        asdMemFree();
        puVar3[0xe] = 0;
      }
      messageSetScriptDisplayMode();
      resourceOwnerReleaseAndReset(g_handleRegistry);
      puVar8 = g_tmnl;
      asdCameraInitAreas();
      if (puVar8[0xf] != 0) {
        resourceOwnerReleaseAll();
        if ((int *)puVar8[0xf] != (int *)0x0) {
          (**(romwright_code **)(*(int *)puVar8[0xf] + 4))();
        }
        puVar8[0xf] = 0;
      }
      temp_v7 = 0;
      do {
        if (puVar8[temp_v7 + 0x10] != 0) {
          ptrListRemoveClearOwner(g_handleRegistry,*(unsigned int *)(puVar8[temp_v7 + 0x10] + 4));
          if ((int *)puVar8[temp_v7 + 0x10] != (int *)0x0) {
            (**(romwright_code **)(*(int *)puVar8[temp_v7 + 0x10] + 4))();
            puVar8[temp_v7 + 0x10] = 0;
          }
        }
        temp_v7 = temp_v7 + 1;
      } while (temp_v7 < 2);
      temp_v7 = 0;
      do {
        if ((int *)puVar8[temp_v7 + 0x12] != (int *)0x0) {
          (**(romwright_code **)(*(int *)puVar8[temp_v7 + 0x12] + 4))();
          puVar8[temp_v7 + 0x12] = 0;
        }
        temp_v7 = temp_v7 + 1;
      } while (temp_v7 < 3);
      placeWinRelease();
      campCommonBgRelease();
      campButtonHelpRelease();
      temp_v7 = 0;
      do {
        if (puVar8[temp_v7 * 3 + 0x15f] != 0) {
          resourceListDestroy();
          puVar8[temp_v7 * 3 + 0x15f] = 0;
        }
        if (puVar8[temp_v7 * 3 + 0x15e] != 0) {
          asdMemFree();
          puVar8[temp_v7 * 3 + 0x15e] = 0;
        }
        temp_v7 = temp_v7 + 1;
      } while (temp_v7 < 4);
      if (*(char *)((int)puVar3 + 0x571) != '\0') {
        temp_v4 = messageVoiceFlagsGet();
        temp_v5 = messageVoiceBankGet();
        voiceRequestPlayFileByName(&LAB_0027fb98,temp_v5,temp_v4,1);
      }
      messageSetMode(1);
      if (*(char *)((int)puVar3 + 5) != '\0') {
        titleSetSlotValueState2(0,1);
        titleSetSlotValueState2(1);
        soundChannelStopAll(0xf);
        puVar3 = g_tmnl;
        temp_v7 = jobIsValid(*g_tmnl);
        if (temp_v7 != 0) {
          jobStop(*puVar3,0);
        }
      }
      else {
        gameStateClearFlag();
        temp_v7 = (unsigned int)*(unsigned char *)((int)puVar3 + 9) * 0x3c;
        temp_v3 = (int)*(short *)(temp_v7 + 0x56fd38);
        if (temp_v3 >= 200) {
          temp_v10 = romwright_piece_2_2(5,*(short *)(temp_v7 + 0x56fd38) - 200);
          asdSequenceRequest(0xe,&temp_v10,4);
        }
        else {
          if (temp_v3 >= 100) {
            temp_v10 = 0;
            naviMainSetFlagsAndActivate(0xb3,0x27,0,0,0);
            DAT_005f1a50 = -1;
            temp_v7 = (unsigned int)*(unsigned char *)((int)puVar3 + 9) * 0x3c;
            mapPlaceSet((int)*(short *)(temp_v7 + 0x56fd38),(int)*(char *)(temp_v7 + 0x56fd3a),
                         (int)*(char *)(temp_v7 + 0x56fd3b));
            temp_v4 = 8;
          }
          else {
            if ((DAT_005f1b74 == temp_v3) && (DAT_005f1b78 == *(char *)(temp_v7 + 0x56fd3a))) {
              gameStateSetJumpRequest(DAT_005f1b74,DAT_005f1b78,DAT_005f1b7c);
            }
            else {
              mapPlaceSet(temp_v3,(int)*(char *)(temp_v7 + 0x56fd3a),(int)*(char *)(temp_v7 + 0x56fd3b)
                          );
            }
            if (DAT_005f1a50 == -1) {
              DAT_005f1a50 = 2;
            }
            gameStateClearFlag();
            temp_v7 = gameFlagIsSet(0x170);
            if (((temp_v7 != 0) && (temp_v7 = gameFlagIsSet(0x171), temp_v7 == 0)) &&
               (*(short *)((unsigned int)*(unsigned char *)((int)puVar3 + 9) * 0x3c + 0x56fd38) == 3)) {
              DAT_005f1748 = 0;
              DAT_005f1ad5 = 1;
            }
            temp_v4 = 6;
          }
          asdSequenceRequest(temp_v4,0);
        }
      }
      return 0xffffffff;
    }
    break;
  case 0x13:
    temp_v7 = scrRunOpcodesStub(puVar3[10]);
    if (temp_v7 != 2) break;
    tmnlCollectDestinations(puVar3);
    sprintf((char *)temp_v12,(const char *)&DAT_00526210,
                 s_________0056fd3d + (unsigned int)*(unsigned char *)((int)g_tmnl + 9) * 0x3c + 2);
    placeWinStartText(temp_v12);
    puVar3[4] = 4;
    puVar3[5] = 0;
    buttonHelpSetPreset(0xbf);
    if (puVar3[0x180] != 0) {
      scrScriptProcessStartEntry(puVar3[10],*(unsigned int *)((unsigned int)*(unsigned char *)((int)puVar3 + 9) * 0x3c + 0x56fd6c));
      buttonHelpSetPreset(0xa8);
      sortMenuAcquire(0xffffffff,2);
      obj7ECSetPair(puVar3[6],puVar3[7]);
      commandMenuRegisterItemCommands(puVar3);
      useCounterStart();
      puVar3[4] = 4;
      break;
    }
    buttonHelpSetPreset(0xa7);
    scrScriptProcessStartEntry(puVar3[10],0x13);
    temp_v4 = 0xd;
    puVar3[4] = temp_v4;
  }
  if (puVar3[0xf] != 0) {
    FUN_003e5858();
  }
  if (*(char *)(puVar3 + 0x15a) != '\0') {
    temp_v7 = puVar3[0x15b];
    puVar3[0x15b] = temp_v7 + 1;
    if (temp_v7 + 1 < 0x33) {
      VectorSignedToFloat(puVar3[0x15b] - 0x1e,(unsigned char)(in_fpscr >> 0x16) & 3);
      temp_v8 = 0.6f;
      floatInterpolateOverDuration(puVar3[0x15b] - 0x1e);
      temp_v9 = 255.0f;
      temp_v7 = VectorFloatToUnsigned(temp_v8 * 255.0f,3);
      elementListSetShaderColor(*(unsigned int *)(puVar3[puVar3[0x15d] + 0x10] + 4),8,temp_v7 * 0x1010100 + 0xff);
      VectorSignedToFloat(puVar3[0x15b] - 0x1e,(unsigned char)(in_fpscr >> 0x16) & 3);
      temp_v8 = 0.1f;
      floatInterpolateOverDuration(puVar3[0x15b] - 0x1e);
      temp_v7 = VectorFloatToUnsigned(temp_v8 * temp_v9,3);
      modelOwnerSetSlotValueAndActivate(*(unsigned int *)(g_handleRegistry + 4),0,temp_v7 * 0x1010100 + 0xff);
    }
    if (puVar3[0x15b] == 0x28) {
      sysPlayVoice(0x10000c6);
      *(unsigned char *)(puVar3 + 0x166) = 1;
      resOwnerRunNodeHandlers(puVar3[0x165]);
    }
    if (puVar3[0x15b] == 0x49) {
      sysPlayVoice(0x10000b3);
      *(unsigned char *)(puVar3 + 0x169) = 1;
      resOwnerRunNodeHandlers(puVar3[0x168]);
    }
    if (puVar3[0x15b] == 0x55) {
      linkHolderClearFlag(puVar3[0xf]);
      controllerTargetNodeStart(puVar3[0xf],0x1a);
      linkedTargetSetFloat(puVar3[0xf]);
    }
    if (((int)puVar3[0x15b] >= 0x88) && (temp_v7 = linkHolderCheckFirst(puVar3[0xf]), temp_v7 != 0)) {
      linkHolderApplyFirst(puVar3[0xf],0);
      modelSetDrawMode(puVar3,2);
      *(unsigned char *)(puVar3 + 0x15a) = 0;
    }
  }
  return 0;
}

} /* extern "C" */
