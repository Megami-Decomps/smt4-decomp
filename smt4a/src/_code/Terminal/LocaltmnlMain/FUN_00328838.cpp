/* NON_MATCHING: romwright 0.5.0 decompilation of `FUN_00328838` (_code @ 0x328838, 0x1238 bytes) from smt4a.cxi.
 * build.py compiles it with the retail compiler and objdiff compares it with the retail bytes: remove this marker once it matches. */
#include <stdio.h>
#include "romwright_types.h"
#include "gfx/CameraAnimationApply.h"
#include "title/titleMain.h"
#include "code/Code0013_Smt4a.h"
#include "gfx/CameraStereoDepth.h"

extern "C" {

int elementListSetShaderColor(...);
int modelOwnerSetSlotValueAndActivate(...);

int asdSequenceRequest(...);
int messageSetScriptDisplayMode(void);
int resourceListDestroy(void);
int asdMemFree(void);
int scrScriptProcessDestroy(void);
int placeWinRelease(void);
int messageSetMode(...);
int asdCameraInitAreas(void);
int ptrListRemoveClearOwner(...);
int resourceOwnerReleaseAndReset(...);
int floatInterpolateOverDuration(...);
int placeWindowStartClose(void);
int titleRestartSlotState3(...);
int gameStateClearFlag(void);
int naviMainSetFlagsAndActivate(...);
int mapPlaceSet(...);
int gameStateSetJumpRequest(...);
int campCommonBgRelease(void);
int campButtonHelpRelease(void);
int buttonHelpSetTextVisible(...);
int sysPlayVoice(...);
int soundApplyValueOrStop(...);
int soundChannelStopAll(...);
int FUN_003e5858(void);
int linkHolderClearFlag(...);
int resourceOwnerReleaseAll(void);
int VectorFloatToUnsigned(double, int);

int padQueryLogicalKey(...);
int asdLoadFileSyncNoContext(...);
int buttonHelpSetPreset(...);
int resOwnerRunNodeHandlers(...);
int effPartCreateFromSource(void);
int skelNodePoseChain(void);
int slotSetRequest(...);
int asdLoadFileSyncDefault(void);
int placeWinStartText(...);
int scrScriptProcessCreate(...);
int scrScriptProcessStartEntry(...);
int campCommonBgAcquire(void);
int placeWinCreate(void);
int campButtonHelpAcquire(void);
int soundChannelRequestIfEnabled(...);
int titleSetSlotValueState2(...);
int controllerGetSourceValue(...);
int controllerTargetNodeStart(...);
int linkHolderApplyFirst(...);
int slotTargetApplyActiveValue(...);
int linkedTargetSetFloat(...);
int linkHolderSetFlag(...);

int asdLoadFileWithSize(...);
int asdCameraInitializeDefaults(...);
int cameraMatrixCacheSetLookAt(...);
int stereoCameraSetPerspective(...);
int asdOperatorNew(void);
int asdMemoryAllocTraced(...);
int effectNodeUpdateTransform(unsigned int);
int controllerSelectionSetMode(...);
int cameraAnimationSampleAndAdvance(...);
int _ZN9Obj557af8C1EPK21AsdAnimCameraResource(void);
int controllerSetPosition(...);
int controllerSetPositionXyz(...);
int modelPlayClip(...);
int resourceOwnerLoadFileSync(void);
int moriModelContentLoadBody(unsigned int, int);
int FUN_0040ab7c(unsigned int, int);
int handleRegistryRegisterObject(int, unsigned int);
int moriModelManagerEnsureScene(...);
int resourceOwnerLoadNamed(...);
int playerLoadOutfitPartModel(unsigned int, unsigned int, int);
int playerModelStartBaseMotion(void);
int FUN_0045b538(int);
int VectorSignedToFloat(...);

typedef int romwright_code(...);
/* stack frame of void: 4 slot(s), 16 byte(s) */
typedef struct {
    unsigned int sp58; /* 0x58: local_58 */
    unsigned int sp78; /* 0x78: local_78 */
    unsigned int spDC; /* 0xdc: local_dc */
    unsigned int sp100; /* 0x100: local_100 */
} void_stack;

extern unsigned char LAB_00328c18; /* 0x328c18 */
extern unsigned char LAB_00328c6c; /* 0x328c6c */
extern unsigned char LAB_00328c8c; /* 0x328c8c */
extern unsigned char LAB_00328cac; /* 0x328cac */
extern unsigned char LAB_00328ccc; /* 0x328ccc */
extern unsigned char LAB_0032904c; /* 0x32904c */
extern unsigned char LAB_00329068; /* 0x329068 */
extern unsigned char LAB_00329084; /* 0x329084 */
extern unsigned char LAB_003290a0; /* 0x3290a0 */
extern unsigned char LAB_003290c4; /* 0x3290c4 */
extern unsigned char LAB_003290e4; /* 0x3290e4 */
extern unsigned char DAT_00526180; /* 0x526180 */
extern unsigned char DAT_00557c60; /* 0x557c60 */
extern int g_handleRegistry; /* 0x56fcc0 */
extern int g_localTmnl; /* 0x56fccc */
extern unsigned char DAT_005f1727; /* 0x5f1727 */
extern unsigned char DAT_005f1728; /* 0x5f1728 */
extern unsigned char DAT_005f1729; /* 0x5f1729 */
extern unsigned char DAT_005f172a; /* 0x5f172a */
extern int DAT_005f1b74; /* 0x5f1b74 */
extern int DAT_005f1b78; /* 0x5f1b78 */
extern unsigned int DAT_005f1b7c; /* 0x5f1b7c */

/* Unsupported intrinsic, declaration required: VectorSignedToFloat (CALLOTHER). */
/* Unsupported intrinsic, declaration required: NAN (FLOAT_NAN). */
/* Unsupported intrinsic, declaration required: VectorFloatToUnsigned (CALLOTHER). */
/* Supplied declaration required: asdSequenceRequest. */
/* Supplied declaration required: asdLoadFileWithSize. */
/* Supplied declaration required: asdCameraInitializeDefaults. */
/* Supplied declaration required: screenFadeStartIn. */
extern int pairedAvailabilityGetState(unsigned int);
/* Supplied declaration required: cameraMatrixCacheSetLookAt. */
/* Supplied declaration required: padQueryLogicalKey. */
/* Supplied declaration required: stereoCameraSetPerspective. */
/* Supplied declaration required: asdOperatorNew. */
/* Supplied declaration required: asdLoadFileSyncNoContext. */
/* Supplied declaration required: buttonHelpSetPreset. */
/* Supplied declaration required: messageSetScriptDisplayMode. */
/* Supplied declaration required: asdMemoryAllocTraced. */
/* Supplied declaration required: resourceListDestroy. */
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
extern int scrRunOpcodesStub(unsigned int);
/* Supplied declaration required: titleRestartSlotState3. */
/* Supplied declaration required: scrScriptProcessCreate. */
/* Supplied declaration required: scrScriptProcessStartEntry. */
extern int screenFadeIsBusy(void);
extern int messageGetChoiceResult(void);
/* Supplied declaration required: gameStateClearFlag. */
/* Supplied declaration required: naviMainSetFlagsAndActivate. */
/* Supplied declaration required: campCommonBgAcquire. */
/* Supplied declaration required: placeWinCreate. */
extern int effectTimelineChildrenFit(unsigned int);
/* Supplied declaration required: mapPlaceSet. */
/* Supplied declaration required: gameStateSetJumpRequest. */
/* Supplied declaration required: campButtonHelpAcquire. */
/* Supplied declaration required: campCommonBgRelease. */
/* Supplied declaration required: FUN_0036b824. */
/* Supplied declaration required: campButtonHelpRelease. */
/* Supplied declaration required: buttonHelpSetTextVisible. */
/* Supplied declaration required: sysPlayVoice. */
/* Supplied declaration required: soundApplyValueOrStop. */
/* Supplied declaration required: soundChannelRequestIfEnabled. */
/* Supplied declaration required: soundChannelStopAll. */
/* Supplied declaration required: titleSetSlotValueState2. */
/* Supplied declaration required: controllerSelectionSetMode. */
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
/* Supplied declaration required: controllerSetPosition. */
/* Supplied declaration required: controllerSetPositionXyz. */
/* Supplied declaration required: elementListSetShaderColor. */
/* Supplied declaration required: modelPlayClip. */
/* Supplied declaration required: modelOwnerSetSlotValueAndActivate. */
/* Supplied declaration required: resourceOwnerLoadFileSync. */
/* Supplied declaration required: moriModelContentLoadBody. */
/* Supplied declaration required: FUN_0040ab7c. */
extern unsigned int modelListInit(void);
/* Supplied declaration required: handleRegistryRegisterObject. */
/* Supplied declaration required: moriModelManagerEnsureScene. */
extern int FUN_0040af60(int);
/* Supplied declaration required: resourceOwnerLoadNamed. */
/* Supplied declaration required: playerLoadOutfitPartModel. */
/* Supplied declaration required: playerModelStartBaseMotion. */
/* Supplied declaration required: FUN_0045b538. */
extern int animationChannelsAllFinished(unsigned int);


unsigned int FUN_00328838(void)

{
/* irregular: irregular input(s): in_fpscr, in_s0; 81 native warning(s); review required */
  int temp_v0;
  unsigned char temp_v1;
  int temp_v2;
  unsigned int *puVar4;
  unsigned char *puVar5;
  unsigned int temp_v3;
  int *piVar7;
  int temp_v4;
  unsigned int temp_v5;
  int temp_v6;
  unsigned int in_fpscr;
  int in_s0;
  float temp_v7;
  float temp_v8;
  unsigned int temp_v9;
  unsigned int uStack_fc;
  unsigned char temp_v10 [12];
  unsigned char temp_v11 [12];
  int temp_v12;
  unsigned int temp_v13;
  unsigned int uStack_74;
  unsigned int uStack_70;
  unsigned int uStack_6c;
  unsigned int uStack_68;
  unsigned int uStack_64;
  unsigned int uStack_60;
  unsigned int uStack_5c;
  unsigned int temp_v14;
  unsigned int uStack_54;
  unsigned int uStack_50;
  unsigned int uStack_4c;
  unsigned int uStack_48;
  unsigned int uStack_44;
  unsigned int uStack_40;
  unsigned int uStack_3c;
  unsigned char temp_v15 [4];
  unsigned char temp_v16 [24];
  
  temp_v0 = g_localTmnl;
  if (*(unsigned int *)(g_localTmnl + 8) >= 2) {
    temp_v7 = (float)VectorSignedToFloat(*(unsigned int *)(g_localTmnl + 0x3c),
                                        (unsigned char)(in_fpscr >> 0x16) & 3);
    temp_v4 = *(int *)(g_localTmnl + *(int *)(g_localTmnl + 0x54c) * 4 + 0x30);
    temp_v8 = *(float *)(**(int **)(*(int *)(temp_v4 + 0x34) + 0x90) + 8);
    temp_v5 = (in_fpscr & 0xfffffff) | ((unsigned int)(temp_v8 < temp_v7) << 0x1f) |
            ((unsigned int)(temp_v8 == temp_v7) << 0x1e);
    in_fpscr = temp_v5 | ((unsigned int)((temp_v8 != temp_v8) || (temp_v7 != temp_v7)) << 0x1c);
    temp_v1 = (unsigned char)(temp_v5 >> 0x18);
    if (!((unsigned char)((temp_v1 >> 6) & 1) || temp_v1 >> 7 != ((unsigned char)(in_fpscr >> 0x1c) & 1))) {
      cameraAnimationSampleAndAdvance(temp_v4,&temp_v9,0);
    }
    else {
      cameraAnimationSampleAndAdvance(temp_v4,&temp_v9,0);
    }
    *(int *)(temp_v0 + 0x3c) = *(int *)(temp_v0 + 0x3c) + 1;
    asdCameraSetStereoDepth((void *)(temp_v0 + 0x40), 5.0f, 1.0f);
    cameraMatrixCacheSetLookAt(temp_v0 + 0x40,&temp_v9,temp_v10,temp_v11);
    stereoCameraSetPerspective(temp_v0 + 0x40,1);
    temp_v4 = 0;
    in_s0 = temp_v12;
    do {
      temp_v6 = temp_v0 + temp_v4 * 0xc;
      if (*(char *)(temp_v6 + 0x56c) != '\0') {
        effectNodeUpdateTransform(*(unsigned int *)(temp_v6 + 0x568));
        temp_v2 = effectTimelineChildrenFit(*(unsigned int *)(temp_v6 + 0x568));
        if (temp_v2 != 0) {
          *(unsigned char *)(temp_v6 + 0x56c) = 0;
        }
      }
      temp_v4 = temp_v4 + 1;
    } while (temp_v4 < 4);
  }
  temp_v4 = g_localTmnl;
  switch(*(unsigned int *)(temp_v0 + 8)) {
  case 0:
    temp_v6 = 0x130;
    asdOperatorNew();
    puVar4 = (unsigned int *)0x0;
    if (temp_v6 != 0) {
      puVar4 = (unsigned int *)_ZN9Obj557ae8C1Ev();
      *puVar4 = (unsigned int)&DAT_00557c60;
    }
    *(unsigned int **)(temp_v4 + 0x28) = puVar4;
    playerModelStartBaseMotion();
    temp_v5 = 0;
    do {
      playerLoadOutfitPartModel(*(unsigned int *)(temp_v4 + 0x28),temp_v5 & 0xff,0x1c0);
      temp_v5 = temp_v5 + 1;
    } while ((int)temp_v5 < 3);
    temp_v6 = 0x20;
    asdMemoryAllocTraced(0x20,&LAB_00328c18,0x1ab);
    temp_v3 = 0;
    if (temp_v6 != 0) {
      temp_v3 = modelListInit();
    }
    *(unsigned int *)(temp_v4 + 0x2c) = temp_v3;
    resourceOwnerLoadFileSync();
    moriModelContentLoadBody(*(unsigned int *)(temp_v4 + 0x2c),0);
    FUN_0040ab7c(*(unsigned int *)(temp_v4 + 0x2c),0);
    FUN_0045b538(*(int *)(*(int *)(temp_v4 + 0x2c) + 0xc) + 0xc);
    temp_v3 = *(unsigned int *)(*(int *)(temp_v4 + 0x2c) + 4);
    handleRegistryRegisterObject(g_handleRegistry,temp_v3);
    modelPlayClip(temp_v3,0,1);
    controllerSetPosition(temp_v3);
    controllerSetPositionXyz(temp_v3);
    asdLoadFileWithSize(&LAB_00328c6c,temp_v16,1);
    temp_v6 = 0x48;
    asdMemoryAllocTraced(0x48,&LAB_00328c18,0x1c1);
    if (temp_v6 != 0) {
      _ZN9Obj557af8C1EPK21AsdAnimCameraResource();
    }
    *(int *)(temp_v4 + 0x30) = temp_v6;
    controllerApplyAtUnitScale(reinterpret_cast<void *>(temp_v6), &temp_v9, 0);
    asdLoadFileWithSize(&LAB_00328c8c,temp_v16,1);
    temp_v6 = 0x48;
    asdMemoryAllocTraced(0x48,&LAB_00328c18,0x1c5);
    if (temp_v6 != 0) {
      _ZN9Obj557af8C1EPK21AsdAnimCameraResource();
    }
    *(int *)(temp_v4 + 0x34) = temp_v6;
    controllerApplyAtUnitScale(reinterpret_cast<void *>(temp_v6), &temp_v9, 0);
    asdLoadFileWithSize(&LAB_00328cac,temp_v16,1);
    temp_v6 = 0x48;
    asdMemoryAllocTraced(0x48,&LAB_00328c18,0x1c9);
    if (temp_v6 != 0) {
      _ZN9Obj557af8C1EPK21AsdAnimCameraResource();
    }
    *(int *)(temp_v4 + 0x38) = temp_v6;
    controllerApplyAtUnitScale(reinterpret_cast<void *>(temp_v6), &temp_v9, 0);
    *(unsigned int *)(temp_v4 + 0x54c) = 0xffffffff;
    temp_v6 = g_handleRegistry;
    resourceOwnerLoadNamed(g_handleRegistry,&LAB_00328ccc);
    temp_v2 = FUN_0040af60(temp_v6);
    if (temp_v2 != 0) {
      moriModelManagerEnsureScene(temp_v6,1);
    }
    controllerSelectionSetMode(temp_v4,2);
    asdCameraInitializeDefaults(temp_v4 + 0x40,1);
    temp_v7 = (float)VectorSignedToFloat(*(unsigned int *)(temp_v4 + 0x3c),(unsigned char)(in_fpscr >> 0x16) & 3);
    temp_v6 = *(int *)(temp_v4 + *(int *)(temp_v4 + 0x54c) * 4 + 0x30);
    temp_v8 = *(float *)(**(int **)(*(int *)(temp_v6 + 0x34) + 0x90) + 8);
    temp_v5 = (in_fpscr & 0xfffffff) | ((unsigned int)(temp_v8 < temp_v7) << 0x1f) |
            ((unsigned int)(temp_v8 == temp_v7) << 0x1e);
    in_fpscr = temp_v5 | ((unsigned int)((temp_v8 != temp_v8) || (temp_v7 != temp_v7)) << 0x1c);
    temp_v1 = (unsigned char)(temp_v5 >> 0x18);
    if (!((unsigned char)((temp_v1 >> 6) & 1) || temp_v1 >> 7 != ((unsigned char)(in_fpscr >> 0x1c) & 1))) {
      cameraAnimationSampleAndAdvance(temp_v6,&temp_v9,0);
    }
    else {
      cameraAnimationSampleAndAdvance(temp_v6,&temp_v9,0);
    }
    *(int *)(temp_v4 + 0x3c) = *(int *)(temp_v4 + 0x3c) + 1;
    asdCameraSetStereoDepth((void *)(temp_v4 + 0x40), 5.0f, 1.0f);
    cameraMatrixCacheSetLookAt(temp_v4 + 0x40,&temp_v9,temp_v10,temp_v11);
    stereoCameraSetPerspective(temp_v4 + 0x40,1);
    FUN_0036b824(temp_v4 + 0x40);
    *(int *)(g_handleRegistry + 0xc) = temp_v4 + 0x40;
    placeWinCreate();
    campCommonBgAcquire();
    campButtonHelpAcquire();
    puVar5 = &LAB_0032904c;
    asdLoadFileSyncNoContext(&LAB_0032904c,temp_v15,1,0x80);
    *(unsigned char **)(temp_v4 + 0x564) = puVar5;
    puVar5 = &LAB_00329068;
    asdLoadFileSyncNoContext(&LAB_00329068,temp_v15,1,0x80);
    *(unsigned char **)(temp_v4 + 0x570) = puVar5;
    puVar5 = &LAB_00329084;
    asdLoadFileSyncNoContext(&LAB_00329084,temp_v15,1,0x80);
    *(unsigned char **)(temp_v4 + 0x57c) = puVar5;
    puVar5 = &LAB_003290a0;
    asdLoadFileSyncNoContext(&LAB_003290a0,temp_v15,1,0x80);
    *(unsigned char **)(temp_v4 + 0x588) = puVar5;
    temp_v6 = 0;
    temp_v13 = 0;
    uStack_74 = 0x42c80000;
    uStack_70 = 0;
    uStack_6c = 0x3f800000;
    uStack_68 = 0;
    uStack_64 = 0x42c80000;
    uStack_60 = 0;
    uStack_5c = 0x3f800000;
    temp_v14 = 0;
    uStack_54 = 0x42c80000;
    uStack_50 = 0;
    uStack_4c = 0x3f800000;
    uStack_48 = 0;
    uStack_44 = 0x42c80000;
    uStack_40 = 0;
    uStack_3c = 0x3f800000;
    do {
      temp_v2 = temp_v4 + temp_v6 * 0xc;
      temp_v3 = *(unsigned int *)(temp_v2 + 0x564);
      effPartCreateFromSource();
      *(unsigned int *)(temp_v2 + 0x568) = temp_v3;
      skelNodePoseChain();
      temp_v6 = temp_v6 + 1;
      *(unsigned char *)(temp_v2 + 0x56c) = 0;
    } while (temp_v6 < 4);
    temp_v4 = bgmGetStateById(0x1000040);
    if (temp_v4 != 1) {
      soundChannelRequestIfEnabled(0x1000040,0,0x3c);
    }
    *(unsigned int *)(temp_v0 + 8) = 2;
    *(unsigned int *)(temp_v0 + 0xc) = 0;
    *(unsigned char *)(temp_v0 + 0x559) = 0;
    break;
  case 2:
    temp_v4 = fourPtrsAllNull(*(unsigned int *)(temp_v0 + 0x28));
    if (temp_v4 == 0) break;
    controllerTargetNodeStart(*(unsigned int *)(temp_v0 + 0x28),0);
    linkedTargetSetFloat(*(unsigned int *)(temp_v0 + 0x28));
    puVar5 = &LAB_003290c4;
    asdLoadFileSyncDefault();
    *(unsigned char **)(temp_v0 + 0x18) = puVar5;
    puVar5 = &LAB_003290e4;
    asdLoadFileSyncDefault();
    *(unsigned char **)(temp_v0 + 0x1c) = puVar5;
    temp_v4 = *(int *)(temp_v0 + 0x18);
    scrScriptProcessCreate(temp_v4,puVar5);
    *(int *)(temp_v0 + 0x20) = temp_v4;
    *(unsigned int *)(temp_v4 + 0x108) = 2;
    temp_v4 = pairedAvailabilityGetState(0);
    if (temp_v4 == 3) {
      screenFadeStartIn(0,10,0xff);
    }
    temp_v4 = pairedAvailabilityGetState(1);
    if (temp_v4 == 3) {
      screenFadeStartIn(1,10,0xff);
    }
    temp_v4 = g_localTmnl;
    if (*(int *)(*(int *)(g_localTmnl + 0x560) * 0x10 + 0x56fcd8) == 0) {
      sprintf((char *)&temp_v9,(const char *)&DAT_00526180);
    }
    if (*(int *)(*(int *)(temp_v4 + 0x560) * 0x10 + 0x56fcd8) == 1) {
      sprintf((char *)&temp_v9,"冂躂蒂䂁憂銂膂躂薂");
    }
    if (*(int *)(*(int *)(temp_v4 + 0x560) * 0x10 + 0x56fcd8) == 2) {
      sprintf((char *)&temp_v9,"劂銂蒂䂁憂銂膂躂薂");
    }
    if (*(int *)(*(int *)(temp_v4 + 0x560) * 0x10 + 0x56fcd8) == 3) {
      sprintf((char *)&temp_v9,"厂钂袂䂁憂銂膂躂薂＀");
    }
    placeWinStartText(&temp_v9);
    buttonHelpSetPreset(0x92);
    *(unsigned int *)(temp_v0 + 0xc) = 0;
    scrScriptProcessStartEntry(*(unsigned int *)(temp_v0 + 0x20),
                 *(unsigned int *)(*(int *)(temp_v0 + 0x560) * 0x10 + 0x56fcdc));
    temp_v3 = 4;
    *(unsigned int *)(temp_v0 + 8) = temp_v3;
    break;
  case 4:
    temp_v4 = scrRunOpcodesStub(*(unsigned int *)(temp_v0 + 0x20));
    if (temp_v4 != 2) break;
    temp_v4 = messageGetChoiceResult();
    if (temp_v4 != 0) {
      *(unsigned int *)(temp_v0 + 8) = 0xf;
      slotSetRequest(0,10,0xff);
      slotSetRequest(1,10,0xff);
      *(unsigned int *)(temp_v0 + 0xc) = 0;
    }
    else {
      *(unsigned int *)(temp_v0 + 8) = 0xe;
      *(unsigned int *)(temp_v0 + 0xc) = 0;
    }
    temp_v4 = linkHolderCallFirst(*(unsigned int *)(temp_v0 + 0x28));
    if ((temp_v4 != 0x13) || (controllerGetSourceValue(*(unsigned int *)(temp_v0 + 0x28)), in_s0 < 0x41a00000)) break;
    slotTargetApplyActiveValue(*(unsigned int *)(temp_v0 + 0x28));
    temp_v3 = *(unsigned int *)(temp_v0 + 0x28);
    linkedTargetSetFloat(temp_v3);
    break;
  case 5:
    temp_v4 = linkHolderCheckFirst(*(unsigned int *)(temp_v0 + 0x28));
    if (temp_v4 != 0) {
      linkHolderApplyFirst(*(unsigned int *)(temp_v0 + 0x28),0);
    }
    temp_v4 = 6;
    padQueryLogicalKey(6,2);
    if (temp_v4 == 0) {
      temp_v4 = 9;
      padQueryLogicalKey(9,2);
      if (temp_v4 == 0) {
        temp_v4 = 1;
        padQueryLogicalKey();
        if (temp_v4 == 0) {
          temp_v7 = (float)VectorSignedToFloat(*(unsigned int *)(temp_v0 + 0x3c),
                                              (unsigned char)(in_fpscr >> 0x16) & 3);
          temp_v8 = *(float *)(**(int **)(*(int *)(*(int *)(temp_v0 + *(int *)(temp_v0 + 0x54c) * 4 +
                                                          0x30) + 0x34) + 0x90) + 8);
          temp_v5 = (in_fpscr & 0xfffffff) | ((unsigned int)(temp_v8 < temp_v7) << 0x1f);
          in_fpscr = temp_v5 | ((unsigned int)((temp_v8 != temp_v8) || (temp_v7 != temp_v7)) << 0x1c);
          if (((unsigned char)(temp_v5 >> 0x1f) == ((unsigned char)(in_fpscr >> 0x1c) & 1)) ||
             (temp_v4 = animationChannelsAllFinished(*(unsigned int *)(*(int *)(temp_v0 + 0x2c) + 4)), temp_v4 == 0)) {
            temp_v7 = (float)VectorSignedToFloat(*(unsigned int *)(temp_v0 + 0x3c),
                                                (unsigned char)(in_fpscr >> 0x16) & 3);
            temp_v4 = (int)temp_v7;
            if ((temp_v4 >= 6) && (temp_v6 = pairedAvailabilityGetState(0), temp_v6 == 3)) {
              titleSetSlotValueState2(0,8);
            }
            if (temp_v4 != 0xb4) {
              if (temp_v4 != 0x13f) {
                if (temp_v4 == 0x144) {
                  linkHolderSetFlag(*(unsigned int *)(temp_v0 + 0x28));
                  break;
                }
                if (temp_v4 != 0x17f) break;
                *(unsigned int *)(temp_v0 + 8) = 6;
                *(unsigned int *)(temp_v0 + 0xc) = 0;
                break;
              }
              *(unsigned char *)(temp_v0 + 0x578) = 1;
              temp_v3 = *(unsigned int *)(temp_v0 + 0x574);
            }
            else {
              *(unsigned char *)(temp_v0 + 0x56c) = 1;
              temp_v3 = *(unsigned int *)(temp_v0 + 0x568);
            }
            resOwnerRunNodeHandlers(temp_v3);
          }
          else {
            *(unsigned int *)(temp_v0 + 8) = 6;
            *(unsigned int *)(temp_v0 + 0xc) = 0;
          }
          break;
        }
      }
    }
    temp_v4 = VectorSignedToFloat(*(unsigned int *)(temp_v0 + 0x3c),(unsigned char)(in_fpscr >> 0x16) & 3);
    if (temp_v4 >= 0x40c00001) {
      *(unsigned int *)(temp_v0 + 8) = 6;
      *(unsigned int *)(temp_v0 + 0xc) = 0;
      *(unsigned char *)(temp_v0 + 0x558) = 1;
    }
    break;
  case 6:
    if (*(char *)(temp_v0 + 0x558) != '\0') {
      slotSetRequest(0,10,0xff);
      slotSetRequest(1,10,0xff);
    }
    else {
      slotSetRequest(0,0x14,0xff);
      slotSetRequest(1,0x14,0xff);
    }
    *(unsigned int *)(temp_v0 + 8) = 7;
    *(unsigned int *)(temp_v0 + 0xc) = 0;
    break;
  case 7:
    temp_v4 = screenFadeIsBusy();
    if (temp_v4 != 0) break;
    linkHolderSetFlag(*(unsigned int *)(temp_v0 + 0x28));
    *(unsigned char *)(temp_v0 + 0x56c) = 0;
    *(unsigned char *)(temp_v0 + 0x578) = 0;
    *(unsigned int *)(temp_v0 + 8) = 9;
    *(unsigned int *)(temp_v0 + 0xc) = 0;
    *(unsigned int *)(temp_v0 + 0x560) = *(unsigned int *)(*(int *)(temp_v0 + 0x560) * 0x10 + 0x56fcd4);
    if (*(char *)(temp_v0 + 0x558) == '\0') break;
    soundChannelStopAll(0xf);
    soundApplyValueOrStop(0x10000b2,0);
    sysPlayVoice(0x10000b3);
    temp_v3 = 0xf;
    *(unsigned int *)(temp_v0 + 8) = temp_v3;
    break;
  case 9:
    if (*(char *)(temp_v0 + 0x558) != '\0') {
      controllerSelectionSetMode(temp_v0,2);
      *(unsigned char *)(temp_v0 + 0x550) = 1;
      *(unsigned int *)(temp_v0 + 0x554) = 0x88;
      controllerTargetNodeStart(*(unsigned int *)(temp_v0 + 0x28),0x1a);
      titleSetSlotValueState2(0,10);
      titleSetSlotValueState2(1,10);
    }
    else {
      controllerSelectionSetMode(temp_v0,1);
      *(unsigned char *)(temp_v0 + 0x550) = 1;
      *(unsigned int *)(temp_v0 + 0x554) = 0;
      controllerTargetNodeStart(*(unsigned int *)(temp_v0 + 0x28),0x1a);
      titleSetSlotValueState2(0,0x14);
      titleSetSlotValueState2(1,0x14);
    }
    *(unsigned int *)(temp_v0 + 8) = 10;
    *(unsigned int *)(temp_v0 + 0xc) = 0;
    break;
  case 10:
    temp_v6 = screenFadeIsBusy();
    temp_v4 = g_localTmnl;
    if (temp_v6 != 0) break;
    if (*(char *)(temp_v0 + 0x558) == '\0') {
      if (*(int *)(temp_v0 + 0x554) == 0x56) {
        if (*(int *)(*(int *)(g_localTmnl + 0x560) * 0x10 + 0x56fcd8) == 0) {
          sprintf((char *)&temp_v9,(const char *)&DAT_00526180);
        }
        if (*(int *)(*(int *)(temp_v4 + 0x560) * 0x10 + 0x56fcd8) == 1) {
          sprintf((char *)&temp_v9,"冂躂蒂䂁憂銂膂躂薂");
        }
        if (*(int *)(*(int *)(temp_v4 + 0x560) * 0x10 + 0x56fcd8) == 2) {
          sprintf((char *)&temp_v9,"劂銂蒂䂁憂銂膂躂薂");
        }
        if (*(int *)(*(int *)(temp_v4 + 0x560) * 0x10 + 0x56fcd8) == 3) {
          sprintf((char *)&temp_v9,"厂钂袂䂁憂銂膂躂薂＀");
        }
        placeWinStartText(&temp_v9);
        if (*(char *)(temp_v0 + 0x558) != '\0') {
          *(unsigned int *)(temp_v0 + 8) = 0xb;
          *(unsigned int *)(temp_v0 + 0xc) = 0;
          break;
        }
      }
      if (*(int *)(temp_v0 + 0x554) < 0x88) break;
    }
    *(unsigned int *)(temp_v0 + 8) = 0xb;
    *(unsigned int *)(temp_v0 + 0xc) = 0;
    break;
  case 0xb:
    *(unsigned int *)(temp_v0 + 0xc) = 0;
    slotSetRequest(0,0x14,0xff);
    slotSetRequest(1,0x14,0xff);
    *(unsigned int *)(temp_v0 + 8) = 0xf;
    break;
  case 0xe:
    temp_v4 = scrRunOpcodesStub(*(unsigned int *)(temp_v0 + 0x20));
    if (temp_v4 != 2) break;
    *(unsigned char *)(temp_v0 + 0x558) = 0;
    sysPlayVoice(0x10000b2);
    buttonHelpSetTextVisible(0);
    buttonHelpSetPreset(0x59);
    buttonHelpSetTextVisible(0);
    *(unsigned int *)(temp_v0 + 8) = 5;
    *(unsigned int *)(temp_v0 + 0xc) = 0;
    placeWindowStartClose();
    if (*(char *)(temp_v0 + 0x550) != '\0') {
      linkHolderClearFlag(*(unsigned int *)(temp_v0 + 0x28));
      linkHolderApplyFirst(*(unsigned int *)(temp_v0 + 0x28),0x13);
      *(unsigned char *)(temp_v0 + 0x550) = 0;
    }
    titleRestartSlotState3(0,0xff);
    *(unsigned char *)(temp_v0 + 0x56c) = 0;
    *(unsigned char *)(temp_v0 + 0x578) = 0;
    *(unsigned char *)(temp_v0 + 0x584) = 0;
    *(unsigned char *)(temp_v0 + 0x590) = 0;
    controllerSelectionSetMode(temp_v0,0);
    controllerTargetNodeStart(*(unsigned int *)(temp_v0 + 0x28),0x13);
    temp_v3 = *(unsigned int *)(temp_v0 + 0x28);
    linkedTargetSetFloat(temp_v3);
    break;
  case 0xf:
    temp_v4 = screenFadeIsBusy();
    if (temp_v4 == 0) {
      if (*(int *)(temp_v0 + 0x20) != 0) {
        scrScriptProcessDestroy();
        *(unsigned int *)(temp_v0 + 0x20) = 0;
      }
      if (*(int *)(temp_v0 + 0x18) != 0) {
        asdMemFree();
        *(unsigned int *)(temp_v0 + 0x18) = 0;
      }
      if (*(int *)(temp_v0 + 0x1c) != 0) {
        asdMemFree();
        *(unsigned int *)(temp_v0 + 0x1c) = 0;
      }
      if (*(int *)(temp_v0 + 0x24) != 0) {
        asdMemFree();
        *(unsigned int *)(temp_v0 + 0x24) = 0;
      }
      messageSetScriptDisplayMode();
      resourceOwnerReleaseAndReset(g_handleRegistry);
      temp_v4 = g_localTmnl;
      asdCameraInitAreas();
      if (*(int *)(temp_v4 + 0x28) != 0) {
        resourceOwnerReleaseAll();
        if (*(int **)(temp_v4 + 0x28) != (int *)0x0) {
          (**(romwright_code **)(**(int **)(temp_v4 + 0x28) + 4))();
        }
        *(unsigned int *)(temp_v4 + 0x28) = 0;
      }
      if (*(int *)(temp_v4 + 0x2c) != 0) {
        ptrListRemoveClearOwner(g_handleRegistry,*(unsigned int *)(*(int *)(temp_v4 + 0x2c) + 4));
        if (*(int **)(temp_v4 + 0x2c) != (int *)0x0) {
          (**(romwright_code **)(**(int **)(temp_v4 + 0x2c) + 4))();
          *(unsigned int *)(temp_v4 + 0x2c) = 0;
        }
      }
      temp_v6 = 0;
      do {
        temp_v2 = temp_v4 + temp_v6 * 4;
        piVar7 = *(int **)(temp_v2 + 0x30);
        if (piVar7 != (int *)0x0) {
          (**(romwright_code **)(*piVar7 + 4))();
          *(unsigned int *)(temp_v2 + 0x30) = 0;
        }
        temp_v6 = temp_v6 + 1;
      } while (temp_v6 < 3);
      placeWinRelease();
      campCommonBgRelease();
      campButtonHelpRelease();
      temp_v6 = 0;
      do {
        temp_v2 = temp_v4 + temp_v6 * 0xc;
        if (*(int *)(temp_v2 + 0x568) != 0) {
          resourceListDestroy();
          *(unsigned int *)(temp_v2 + 0x568) = 0;
        }
        if (*(int *)(temp_v2 + 0x564) != 0) {
          asdMemFree();
          *(unsigned int *)(temp_v2 + 0x564) = 0;
        }
        temp_v6 = temp_v6 + 1;
      } while (temp_v6 < 4);
      messageSetMode(1);
      gameStateClearFlag();
      temp_v0 = *(int *)(temp_v0 + 0x560) * 0x10;
      if ((DAT_005f1b74 == *(short *)(temp_v0 + 0x56fcd0)) &&
         (DAT_005f1b78 == *(char *)(temp_v0 + 0x56fcd2))) {
        gameStateSetJumpRequest(DAT_005f1b74,DAT_005f1b78,DAT_005f1b7c);
      }
      else {
        mapPlaceSet((int)*(short *)(temp_v0 + 0x56fcd0),(int)*(char *)(temp_v0 + 0x56fcd2),
                     (int)*(char *)(temp_v0 + 0x56fcd3));
        uStack_fc = (unsigned int)DAT_005f172a;
        temp_v9 = (unsigned int)DAT_005f1729;
        naviMainSetFlagsAndActivate(0,0,DAT_005f1727,DAT_005f1728);
      }
      gameStateClearFlag();
      asdSequenceRequest(6,0);
      return 0xffffffff;
    }
  }
  if (*(int *)(temp_v0 + 0x28) != 0) {
    FUN_003e5858();
  }
  if (*(char *)(temp_v0 + 0x550) != '\0') {
    temp_v4 = *(int *)(temp_v0 + 0x554) + 1;
    *(int *)(temp_v0 + 0x554) = temp_v4;
    if (temp_v4 < 0x33) {
      temp_v4 = *(int *)(temp_v0 + 0x554) - 0x1e;
      VectorSignedToFloat(temp_v4,(unsigned char)(in_fpscr >> 0x16) & 3);
      temp_v7 = 0.6f;
      floatInterpolateOverDuration(temp_v4);
      temp_v8 = 255.0f;
      temp_v4 = VectorFloatToUnsigned(temp_v7 * 255.0f,3);
      elementListSetShaderColor(*(unsigned int *)(*(int *)(temp_v0 + 0x2c) + 4),8,temp_v4 * 0x1010100 + 0xff);
      temp_v4 = *(int *)(temp_v0 + 0x554) - 0x1e;
      VectorSignedToFloat(temp_v4,(unsigned char)(in_fpscr >> 0x16) & 3);
      temp_v7 = 0.1f;
      floatInterpolateOverDuration(temp_v4);
      temp_v4 = VectorFloatToUnsigned(temp_v7 * temp_v8,3);
      modelOwnerSetSlotValueAndActivate(*(unsigned int *)(g_handleRegistry + 4),0,temp_v4 * 0x1010100 + 0xff);
    }
    if (*(int *)(temp_v0 + 0x554) == 0x28) {
      sysPlayVoice(0x10000c6);
      *(unsigned char *)(temp_v0 + 0x584) = 1;
      resOwnerRunNodeHandlers(*(unsigned int *)(temp_v0 + 0x580));
    }
    if (*(int *)(temp_v0 + 0x554) == 0x49) {
      sysPlayVoice(0x10000b3);
      *(unsigned char *)(temp_v0 + 0x590) = 1;
      resOwnerRunNodeHandlers(*(unsigned int *)(temp_v0 + 0x58c));
    }
    if (*(int *)(temp_v0 + 0x554) == 0x55) {
      linkHolderClearFlag(*(unsigned int *)(temp_v0 + 0x28));
      controllerTargetNodeStart(*(unsigned int *)(temp_v0 + 0x28),0x1a);
      linkedTargetSetFloat(*(unsigned int *)(temp_v0 + 0x28));
    }
    if ((*(int *)(temp_v0 + 0x554) >= 0x88) &&
       (temp_v4 = linkHolderCheckFirst(*(unsigned int *)(temp_v0 + 0x28)), temp_v4 != 0)) {
      linkHolderApplyFirst(*(unsigned int *)(temp_v0 + 0x28),0);
      controllerSelectionSetMode(temp_v0,2);
      *(unsigned char *)(temp_v0 + 0x550) = 0;
    }
  }
  return 0;
}

} /* extern "C" */
