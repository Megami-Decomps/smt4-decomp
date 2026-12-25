/* NON_MATCHING: romwright 0.5.0 decompilation of `FUN_00135c30` (_code @ 0x135c30, 0xfc8 bytes) from smt4a.cxi.
 * build.py compiles it with the retail compiler and objdiff compares it with the retail bytes: remove this marker once it matches. */
#include "romwright_types.h"
#include "code/Code0013_Smt4a.h"

extern "C" {

int FUN_00137f94(...);
int appletReplySleepQueryAllow(...);
int asdProcessPauseAll(...);
int FUN_00138cc4(...);
int appletUnlockAndRestoreDisplay(...);
int FUN_00139518(...);
int titleSelectMovieResource(...);
int FUN_0013b7e0(...);
int FUN_0013b8f8(...);
int FUN_0015a410(...);
int appletUnlockAndSleepIfShellClosed(...);
int FUN_0015a5c0(...);
int appletIsExitRequested(...);
int sleepQueryAnswer(...);

int faderStepAll(...);
int asdProcessUpdate(...);
int gameDataFlagsClearBits(...);
int FUN_001386b4(...);
int contentUnmount(...);
int randSetLcgState(...);
int asdPrimSwapBuffers(...);
int FUN_00138aa4(...);
int gameDataBlocksMaskClearBits(...);
int FUN_00139ab0(...);
int FUN_00139b6c(...);
int asdGxSubmitFrame(...);
int resourceRunDeferredDestroys(...);
int asdGxResumeAndApplyPreset(...);
int asdProcessSetGroupEnabled(...);
int asdGxPresetsGetDepth(...);
int titleCloseMoviePlayer(...);
int asdGxSetChannelFlags(...);
int soundFlushEventQueue(...);
int bgmRequestChannelsUpdate(...);
int titleConfigApplyTarget(...);
int dataTable02Sub3GetRecord(...);
int FUN_0013bb34(...);
int FUN_0013be20(...);
int FUN_00140ba4(...);
int asdGxWaitForPreviousFrame(...);
int clockGetTicksAsMicroseconds(...);
int VectorSignedToFloat(...);
int software_interrupt(...);

int FUN_00137144(...);
int ifTouchAcquireUser(...);
int gameDataAllocBlocks(...);
int FUN_0013778c(...);
int asdSequenceRequest(...);
int soundEffectInitializeDelay(...);
int gameDataBlocksReleaseHold(...);
int titleConfigApply(...);
int FUN_001389ec(...);
int modelStartWorkerProcesses(...);
int frameTexCreate(...);
int FUN_001394ec(...);
int FUN_00139508(...);
int FUN_0013963c(...);
int FUN_0013a11c(...);
int titleConfigSetDefaults(...);
int FUN_0013a48c(...);
int asdGxSetFrameInterval(...);
int soundInitializePersistentSlots(...);
int soundSetupArchiveAndSlots(...);
int voiceRequestInitialize(...);
int renderCtxSetupScreenCamera(...);
int FUN_0013b3d0(...);
int asdGxLoadMaterialShader(...);
int FUN_0013ba0c(...);
int FUN_0013ba3c(...);
int FUN_0013ba70(...);
int asdTMTexTableLoadTmx(...);
int asdTMTexTablePrepareNodeImage(...);
int asdProcessCreateSimple(...);

int FUN_00136df8(...);
int asdTextSystemInit(...);
int asdProcessInit(...);
int asdMemoryInit(...);
int asdNgcInit(...);
int appletCloseApplication(...);
int screenFadeSlotsReset(...);
int commandQueueResetDefaults(...);
int gfxInitDefaultDrawColor(...);
int asdPrimInit(...);
int asdFileHashPackOpen(...);
int asdTMTexTableLoadList(...);
int asdModelInitializeSceneLights(...);
int gfxSetupResGraphicsFile(...);
int FUN_00139c90(...);
int FUN_0013a1e4(...);
int asdRenderContextCreate(...);
int asdGxPresetVectorSet(...);
int asdGxPresetRequest(...);
int asdMemorySetUseAllocatorA(...);
int handleRegistryCreate(...);
int FUN_0013b5c8(...);
int sysInitializeServices(...);
int FUN_0013b790(...);
int randomStateSeed(...);
int systemInitializeAndResetSharedState(...);
int asdGxCommandListCreate(...);
int asdLoadFileSyncNoContext(...);
int jyoucyuGetTableEntry(...);
int __aeabi_vec_ctor_nocookie_nodtor(...);

typedef int romwright_code(...);
/* stack frame of void: 24 slot(s), 94 byte(s) */
typedef struct {
    unsigned int spC; /* 0xc: local_c */
    unsigned int sp10; /* 0x10: local_10 */
    unsigned int sp14; /* 0x14: local_14 */
    unsigned int sp1C; /* 0x1c: local_1c */
    unsigned int sp20; /* 0x20: local_20 */
    unsigned int sp24; /* 0x24: local_24 */
    unsigned int sp28; /* 0x28: local_28 */
    unsigned int sp2C; /* 0x2c: local_2c */
    unsigned int sp30; /* 0x30: local_30 */
    unsigned int sp34; /* 0x34: local_34 */
    unsigned int sp38; /* 0x38: local_38 */
    unsigned int sp3C; /* 0x3c: local_3c */
    unsigned int sp40; /* 0x40: local_40 */
    unsigned int sp44; /* 0x44: local_44 */
    unsigned int sp48; /* 0x48: local_48 */
    unsigned int sp4C; /* 0x4c: local_4c */
    unsigned int sp54; /* 0x54: local_54 */
    unsigned int sp5C; /* 0x5c: local_5c */
    unsigned int sp60; /* 0x60: local_60 */
    unsigned short sp64; /* 0x64: local_64 */
    unsigned int sp68; /* 0x68: local_68 */
    unsigned int spE0; /* 0xe0: local_e0 */
    unsigned int spE4; /* 0xe4: local_e4 */
    unsigned int spE8; /* 0xe8: local_e8 */
} void_stack;

extern unsigned char LAB_00136020; /* 0x136020 */
extern unsigned char LAB_0013602c; /* 0x13602c */
extern unsigned char LAB_0013605c; /* 0x13605c */
extern unsigned char LAB_00136078; /* 0x136078 */
extern unsigned char LAB_00136090; /* 0x136090 */
extern unsigned char LAB_001360a4; /* 0x1360a4 */
extern unsigned char LAB_001364b8; /* 0x1364b8 */
extern unsigned char LAB_001364cc; /* 0x1364cc */
extern unsigned char LAB_001364dc; /* 0x1364dc */
extern unsigned char LAB_001364ec; /* 0x1364ec */
extern unsigned char LAB_00136500; /* 0x136500 */
extern unsigned char LAB_00136514; /* 0x136514 */
extern unsigned char LAB_00136524; /* 0x136524 */
extern unsigned char LAB_00136538; /* 0x136538 */
extern unsigned char LAB_00136548; /* 0x136548 */
extern unsigned char LAB_00136558; /* 0x136558 */
extern unsigned char LAB_00136568; /* 0x136568 */
extern unsigned char LAB_00136578; /* 0x136578 */
extern unsigned char LAB_00136590; /* 0x136590 */
extern unsigned char LAB_001365a4; /* 0x1365a4 */
extern unsigned char LAB_001365b8; /* 0x1365b8 */
extern unsigned char LAB_001365d0; /* 0x1365d0 */
extern unsigned char LAB_001365e8; /* 0x1365e8 */
extern unsigned char LAB_001365fc; /* 0x1365fc */
extern unsigned char LAB_0013660c; /* 0x13660c */
extern unsigned char LAB_00136620; /* 0x136620 */
extern int titleEndCommandList(...); /* 0x136f30 */
extern int titleSubmitCommandList(...); /* 0x136f74 */
extern int titlePrepareDrawFrame(...); /* 0x136fc0 */
extern int titleBeginCommandList(...); /* 0x137020 */
extern int titleSceneStep(...); /* 0x13705c */
extern int titleSubmitCommandAndUpdateMode(...); /* 0x1370bc */
extern int titleRunActiveCommand(...); /* 0x13710c */
extern unsigned char LAB_00137668; /* 0x137668 */
extern unsigned char LAB_0013767c; /* 0x13767c */
extern int titleStopCommandRecording(...); /* 0x138068 */
extern unsigned char LAB_001380dc; /* 0x1380dc */
extern unsigned char LAB_001380f8; /* 0x1380f8 */
extern unsigned char LAB_001385ec; /* 0x1385ec */
extern int renderCtxBeginPass(...); /* 0x138634 */
extern int titleStartCommandRecording(...); /* 0x138804 */
extern unsigned char LAB_00138850; /* 0x138850 */
extern unsigned char LAB_00138890; /* 0x138890 */
extern unsigned char LAB_001388ac; /* 0x1388ac */
extern int renderCtxApplyCurrentA(...); /* 0x13a968 */
extern int renderCtxApplyCurrentB(...); /* 0x13a998 */
extern int titleTimedOverlayDraw(...); /* 0x13a9c8 */
extern unsigned char LAB_0013ba98; /* 0x13ba98 */
extern unsigned int g_handleRegistry; /* 0x56fcc0 */
extern unsigned char g_titleFlags; /* 0x57ffd0 */
extern signed char DAT_0057ffd1; /* 0x57ffd1 */
extern signed char DAT_0057ffd2; /* 0x57ffd2 */
extern unsigned char DAT_0057ffd3; /* 0x57ffd3 */
extern signed char g_jyoucyuLevel; /* 0x57ffd4 */
extern unsigned int DAT_0057ffd8; /* 0x57ffd8 */
extern unsigned int DAT_0057ffdc; /* 0x57ffdc */
extern int iRam0057ffe0; /* 0x57ffe0 */
extern unsigned int DAT_0057ffe4; /* 0x57ffe4 */
extern float DAT_0057ffe8; /* 0x57ffe8 */
extern int iRam0057ffec; /* 0x57ffec */
#ifndef ROMWRIGHT_STORAGE_uRam0057fff0_8_8_DEFINED
#define ROMWRIGHT_STORAGE_uRam0057fff0_8_8_DEFINED
/* Storage views; not a recovered source structure. */
union romwright_storage_uRam0057fff0_8_8 {
    unsigned long long whole;
    unsigned char u1[8];
    signed char s1[8];
    unsigned short u2[4];
    short s2[4];
    unsigned int u4[2];
    int s4[2];
    float f4[2];
    unsigned long long u8[1];
    long long s8[1];
    double f8[1];
};
typedef char romwright_storage_uRam0057fff0_8_8_size_check[(sizeof(union romwright_storage_uRam0057fff0_8_8) == 8) ? 1 : -1];
typedef char romwright_storage_uRam0057fff0_8_8_u1_width_check[(sizeof(((union romwright_storage_uRam0057fff0_8_8 *)0)->u1[0]) == 1) ? 1 : -1];
typedef char romwright_storage_uRam0057fff0_8_8_s1_width_check[(sizeof(((union romwright_storage_uRam0057fff0_8_8 *)0)->s1[0]) == 1) ? 1 : -1];
typedef char romwright_storage_uRam0057fff0_8_8_u2_width_check[(sizeof(((union romwright_storage_uRam0057fff0_8_8 *)0)->u2[0]) == 2) ? 1 : -1];
typedef char romwright_storage_uRam0057fff0_8_8_s2_width_check[(sizeof(((union romwright_storage_uRam0057fff0_8_8 *)0)->s2[0]) == 2) ? 1 : -1];
typedef char romwright_storage_uRam0057fff0_8_8_u4_width_check[(sizeof(((union romwright_storage_uRam0057fff0_8_8 *)0)->u4[0]) == 4) ? 1 : -1];
typedef char romwright_storage_uRam0057fff0_8_8_s4_width_check[(sizeof(((union romwright_storage_uRam0057fff0_8_8 *)0)->s4[0]) == 4) ? 1 : -1];
typedef char romwright_storage_uRam0057fff0_8_8_f4_width_check[(sizeof(((union romwright_storage_uRam0057fff0_8_8 *)0)->f4[0]) == 4) ? 1 : -1];
typedef char romwright_storage_uRam0057fff0_8_8_u8_width_check[(sizeof(((union romwright_storage_uRam0057fff0_8_8 *)0)->u8[0]) == 8) ? 1 : -1];
typedef char romwright_storage_uRam0057fff0_8_8_s8_width_check[(sizeof(((union romwright_storage_uRam0057fff0_8_8 *)0)->s8[0]) == 8) ? 1 : -1];
typedef char romwright_storage_uRam0057fff0_8_8_f8_width_check[(sizeof(((union romwright_storage_uRam0057fff0_8_8 *)0)->f8[0]) == 8) ? 1 : -1];
#endif
extern union romwright_storage_uRam0057fff0_8_8 uRam0057fff0; /* 0x57fff0 */
#ifndef ROMWRIGHT_STORAGE_uRam0057fff8_8_8_DEFINED
#define ROMWRIGHT_STORAGE_uRam0057fff8_8_8_DEFINED
/* Storage views; not a recovered source structure. */
union romwright_storage_uRam0057fff8_8_8 {
    unsigned long long whole;
    unsigned char u1[8];
    signed char s1[8];
    unsigned short u2[4];
    short s2[4];
    unsigned int u4[2];
    int s4[2];
    float f4[2];
    unsigned long long u8[1];
    long long s8[1];
    double f8[1];
};
typedef char romwright_storage_uRam0057fff8_8_8_size_check[(sizeof(union romwright_storage_uRam0057fff8_8_8) == 8) ? 1 : -1];
typedef char romwright_storage_uRam0057fff8_8_8_u1_width_check[(sizeof(((union romwright_storage_uRam0057fff8_8_8 *)0)->u1[0]) == 1) ? 1 : -1];
typedef char romwright_storage_uRam0057fff8_8_8_s1_width_check[(sizeof(((union romwright_storage_uRam0057fff8_8_8 *)0)->s1[0]) == 1) ? 1 : -1];
typedef char romwright_storage_uRam0057fff8_8_8_u2_width_check[(sizeof(((union romwright_storage_uRam0057fff8_8_8 *)0)->u2[0]) == 2) ? 1 : -1];
typedef char romwright_storage_uRam0057fff8_8_8_s2_width_check[(sizeof(((union romwright_storage_uRam0057fff8_8_8 *)0)->s2[0]) == 2) ? 1 : -1];
typedef char romwright_storage_uRam0057fff8_8_8_u4_width_check[(sizeof(((union romwright_storage_uRam0057fff8_8_8 *)0)->u4[0]) == 4) ? 1 : -1];
typedef char romwright_storage_uRam0057fff8_8_8_s4_width_check[(sizeof(((union romwright_storage_uRam0057fff8_8_8 *)0)->s4[0]) == 4) ? 1 : -1];
typedef char romwright_storage_uRam0057fff8_8_8_f4_width_check[(sizeof(((union romwright_storage_uRam0057fff8_8_8 *)0)->f4[0]) == 4) ? 1 : -1];
typedef char romwright_storage_uRam0057fff8_8_8_u8_width_check[(sizeof(((union romwright_storage_uRam0057fff8_8_8 *)0)->u8[0]) == 8) ? 1 : -1];
typedef char romwright_storage_uRam0057fff8_8_8_s8_width_check[(sizeof(((union romwright_storage_uRam0057fff8_8_8 *)0)->s8[0]) == 8) ? 1 : -1];
typedef char romwright_storage_uRam0057fff8_8_8_f8_width_check[(sizeof(((union romwright_storage_uRam0057fff8_8_8 *)0)->f8[0]) == 8) ? 1 : -1];
#endif
extern union romwright_storage_uRam0057fff8_8_8 uRam0057fff8; /* 0x57fff8 */
extern unsigned char g_mobiclipProcess; /* 0x588038 */
extern unsigned int g_appletCloseReason; /* 0x5891bc */
extern int g_renderCtx; /* 0x59dbb4 */

#ifndef ROMWRIGHT_ZEXT_4_8_DEFINED
#define ROMWRIGHT_ZEXT_4_8_DEFINED
#define romwright_zext_4_8(value) ((unsigned long long)(unsigned int)(value))
#endif
/* Unsupported intrinsic, declaration required: software_interrupt (CALLOTHER). */
#ifndef ROMWRIGHT_PIECE_4_4_DEFINED
#define ROMWRIGHT_PIECE_4_4_DEFINED
#define romwright_piece_4_4(upper, lower) ((unsigned long long)(((unsigned long long)(unsigned int)(upper) << 32) | (unsigned int)(lower)))
#endif
#ifndef ROMWRIGHT_CARRY_4_DEFINED
#define ROMWRIGHT_CARRY_4_DEFINED
#define romwright_carry_4(left, right) ((unsigned char)((unsigned long long)(unsigned int)(left) + (unsigned long long)(unsigned int)(right) > 0xffffffffULL))
#endif
/* Unsupported intrinsic, declaration required: VectorSignedToFloat (CALLOTHER). */
/* Supplied declaration required: faderStepAll. */
/* Supplied declaration required: FUN_00136df8. */
/* Supplied declaration required: FUN_00137144. */
/* Supplied declaration required: ifTouchAcquireUser. */
/* Supplied declaration required: asdTextSystemInit. */
/* Supplied declaration required: gameDataAllocBlocks. */
/* Supplied declaration required: FUN_0013778c. */
/* Supplied declaration required: gameDataSmallBlockFinalize. */
/* Supplied declaration required: asdProcessInit. */
/* Supplied declaration required: asdProcessUpdate. */
extern unsigned long long FUN_00137e5c(void);
/* Supplied declaration required: gameDataFlagsClearBits. */
/* Supplied declaration required: asdSequenceRequest. */
/* Supplied declaration required: FUN_00137f94. */
/* Supplied declaration required: soundEffectInitializeDelay. */
extern int engineGetStateFlag(void);
/* Supplied declaration required: asdMemoryInit. */
/* Supplied declaration required: asdNgcInit. */
/* Supplied declaration required: appletCloseApplication. */
/* Supplied declaration required: FUN_001386b4. */
/* Supplied declaration required: gameDataBlocksReleaseHold. */
/* Supplied declaration required: titleConfigApply. */
/* Supplied declaration required: appletReplySleepQueryAllow. */
/* Supplied declaration required: screenFadeSlotsReset. */
extern unsigned long long randSetSeed(unsigned int);
/* Supplied declaration required: contentUnmount. */
extern int gameDataBlocksFlagGet(void);
/* Supplied declaration required: randSetLcgState. */
extern unsigned long long appletProcessSleepQuery(void);
extern int FUN_00138940(void);
/* Supplied declaration required: FUN_001389ec. */
/* Supplied declaration required: asdProcessPauseAll. */
/* Supplied declaration required: commandQueueResetDefaults. */
/* Supplied declaration required: asdPrimSwapBuffers. */
/* Supplied declaration required: FUN_00138aa4. */
/* Supplied declaration required: modelStartWorkerProcesses. */
extern int FUN_00138ca4(void);
extern int FUN_00138cb4(void);
/* Supplied declaration required: FUN_00138cc4. */
/* Supplied declaration required: gameDataBlocksMaskClearBits. */
/* Supplied declaration required: appletUnlockAndRestoreDisplay. */
/* Supplied declaration required: gfxInitDefaultDrawColor. */
/* Supplied declaration required: asdPrimInit. */
/* Supplied declaration required: frameTexCreate. */
/* Supplied declaration required: asdFileHashPackOpen. */
/* Supplied declaration required: FUN_001394ec. */
/* Supplied declaration required: FUN_00139508. */
/* Supplied declaration required: FUN_00139518. */
/* Supplied declaration required: FUN_0013963c. */
extern int FUN_00139828(void);
/* Supplied declaration required: asdTMTexTableLoadList. */
extern unsigned long long appletProcessHomeButton(void);
/* Supplied declaration required: asdModelInitializeSceneLights. */
/* Supplied declaration required: FUN_00139ab0. */
/* Supplied declaration required: FUN_00139b6c. */
extern unsigned long long FUN_00139c4c(void);
/* Supplied declaration required: gfxSetupResGraphicsFile. */
/* Supplied declaration required: FUN_00139c90. */
/* Supplied declaration required: asdGxSubmitFrame. */
/* Supplied declaration required: FUN_0013a11c. */
/* Supplied declaration required: resourceRunDeferredDestroys. */
/* Supplied declaration required: FUN_0013a1e4. */
/* Supplied declaration required: asdRenderContextCreate. */
/* Supplied declaration required: asdGxResumeAndApplyPreset. */
/* Supplied declaration required: titleConfigSetDefaults. */
/* Supplied declaration required: asdProcessSetGroupEnabled. */
/* Supplied declaration required: FUN_0013a48c. */
/* Supplied declaration required: asdGxPresetsGetDepth. */
/* Supplied declaration required: asdGxPresetVectorSet. */
extern unsigned int FUN_0013a608(unsigned int);
/* Supplied declaration required: asdGxPresetRequest. */
/* Supplied declaration required: asdGxSetFrameInterval. */
/* Supplied declaration required: titleSelectMovieResource. */
/* Supplied declaration required: titleCloseMoviePlayer. */
/* Supplied declaration required: asdMemorySetUseAllocatorA. */
/* Supplied declaration required: asdGxSetChannelFlags. */
/* Supplied declaration required: soundInitializePersistentSlots. */
/* Supplied declaration required: soundFlushEventQueue. */
/* Supplied declaration required: soundSetupArchiveAndSlots. */
/* Supplied declaration required: bgmRequestChannelsUpdate. */
/* Supplied declaration required: voiceRequestInitialize. */
extern unsigned int voiceRequestUpdate(void);
/* Supplied declaration required: renderCtxSetupScreenCamera. */
/* Supplied declaration required: FUN_0013b3d0. */
/* Supplied declaration required: handleRegistryCreate. */
/* Supplied declaration required: titleConfigApplyTarget. */
/* Supplied declaration required: asdGxLoadMaterialShader. */
/* Supplied declaration required: FUN_0013b5c8. */
/* Supplied declaration required: sysInitializeServices. */
/* Supplied declaration required: FUN_0013b790. */
/* Supplied declaration required: FUN_0013b7e0. */
/* Supplied declaration required: FUN_0013b8f8. */
/* Supplied declaration required: FUN_0013ba0c. */
/* Supplied declaration required: FUN_0013ba3c. */
/* Supplied declaration required: FUN_0013ba70. */
/* Supplied declaration required: dataTable02Sub3GetRecord. */
/* Supplied declaration required: FUN_0013bb34. */
extern int FUN_0013bdb8(unsigned int);
/* Supplied declaration required: FUN_0013be20. */
/* Supplied declaration required: randomStateSeed. */
/* Supplied declaration required: asdTMTexTableLoadTmx. */
/* Supplied declaration required: FUN_00140ba4. */
/* Supplied declaration required: systemInitializeAndResetSharedState. */
/* Supplied declaration required: asdTMTexTablePrepareNodeImage. */
/* Supplied declaration required: asdProcessCreateSimple. */
/* Supplied declaration required: asdGxCommandListCreate. */
/* Supplied declaration required: FUN_0015a410. */
/* Supplied declaration required: appletUnlockAndSleepIfShellClosed. */
/* Supplied declaration required: FUN_0015a5c0. */
/* Supplied declaration required: appletIsExitRequested. */
/* Supplied declaration required: asdGxWaitForPreviousFrame. */
/* Supplied declaration required: asdLoadFileSyncNoContext. */
extern unsigned int packNibblesAndByte(unsigned int, unsigned int, unsigned int);
extern unsigned int renderCtxPackPassFlags(unsigned int, unsigned int);
extern unsigned long long sleepAllow(unsigned int);
/* Supplied declaration required: sleepQueryAnswer. */
/* Supplied declaration required: jyoucyuGetTableEntry. */
/* Supplied declaration required: __aeabi_vec_ctor_nocookie_nodtor. */
/* Supplied declaration required: clockGetTicksAsMicroseconds. */
extern void nn_cfg_CTR_Initialize(void);
extern void nn_pl_CTR_InitializeGameCoin(void);
extern int nngxIsStereoVisionAllowed(void);


void FUN_00135c30(void)

{
/* irregular: 3 unstructured edge(s); 2 goto(s); irregular input(s): in_fpscr; 123 native warning(s); review required */
  long long temp_v0;
  long long temp_v1;
  int temp_v2;
  unsigned int temp_v3;
  romwright_code **ppcVar5;
  unsigned int temp_v4;
  unsigned int temp_v5;
  unsigned int temp_v6;
  unsigned int temp_v7;
  unsigned int temp_v8;
  unsigned int temp_v9;
  unsigned int temp_v10;
  unsigned int temp_v11;
  unsigned int temp_v12;
  unsigned int temp_v13;
  unsigned int temp_v14;
  unsigned char temp_v15;
  unsigned int in_fpscr;
  float temp_v16;
  float temp_v17;
  float temp_v18;
  unsigned long long temp_v19;
  unsigned long long temp_v20;
  unsigned long long temp_v21;
  romwright_code *temp_v22;
  unsigned int temp_v23;
  unsigned int temp_v24;
  unsigned int temp_v25;
  unsigned short temp_v26;
  unsigned int temp_v27;
  int temp_v28;
  unsigned int uStack_58;
  unsigned int temp_v29;
  unsigned int uStack_50;
  unsigned int temp_v30;
  unsigned int temp_v31;
  unsigned int temp_v32;
  unsigned int temp_v33;
  unsigned int temp_v34;
  unsigned int temp_v35;
  unsigned int temp_v36;
  int temp_v37;
  unsigned int temp_v38;
  unsigned int temp_v39;
  unsigned int temp_v40;
  unsigned int temp_v41;
  unsigned int temp_v42;
  unsigned int uStack_18;
  unsigned int temp_v43;
  unsigned int temp_v44;
  unsigned int temp_v45;
  
  ppcVar5 = &temp_v22;
  nn_cfg_CTR_Initialize();
  randomStateSeed(0,0x12345678);
  asdMemoryInit(0x100000);
  asdMemorySetUseAllocatorA(1);
  FUN_00136df8();
  systemInitializeAndResetSharedState();
  temp_v2 = jyoucyuGetTableEntry(0);
  if (temp_v2 == 0) {
    asdFileHashPackOpen(&LAB_0013602c,&LAB_00136020,1);
  }
  FUN_0013b790();
  nn_pl_CTR_InitializeGameCoin();
  FUN_0013b5c8();
  sysInitializeServices();
  temp_v2 = FUN_00138940();
  if (temp_v2 == 0) {
    appletCloseApplication();
  }
  asdNgcInit();
  temp_v31 = 0;
  temp_v33 = 0;
  temp_v34 = 0;
  temp_v29 = 0x80000;
  uStack_50 = 0x80;
  temp_v28 = 0x100000;
  uStack_58 = 0x800;
  DAT_0057ffd1 = '\x01';
  temp_v30 = 0x100000;
  temp_v32 = 0x501;
  temp_v35 = 0x8d62;
  temp_v36 = 0x8d62;
  FUN_00139c90(&temp_v28);
  asdGxPresetRequest(1);
  asdRenderContextCreate();
  temp_v2 = g_renderCtx;
  *(unsigned int *)(g_renderCtx + 0x1378) = 0;
  temp_v3 = packNibblesAndByte(6,7,0);
  *(unsigned int *)(temp_v2 + 0x1390) = temp_v3;
  temp_v2 = g_renderCtx;
  temp_v3 = renderCtxPackPassFlags(5,1);
  *(unsigned int *)(temp_v2 + 0x1384) = temp_v3;
  gfxInitDefaultDrawColor();
  asdGxPresetVectorSet(0);
  asdGxPresetVectorSet(1);
  __aeabi_vec_ctor_nocookie_nodtor(&temp_v22,&LAB_0013ba98,0x3c,2);
  *(unsigned int *)((int)ppcVar5 + 0x80) = 0;
  *(unsigned short *)((int)ppcVar5 + 0x84) = 0x8058;
  *(unsigned int *)((int)ppcVar5 + 0x88) = 0;
  temp_v27 = 0x400;
  temp_v26 = 0x8d62;
  temp_v25 = 2;
  FUN_0013a1e4(&temp_v22);
  temp_v37 = 5;
  temp_v38 = 5;
  temp_v39 = 0x80;
  temp_v41 = 4;
  temp_v40 = 0x80;
  temp_v42 = 4;
  uStack_18 = 8;
  temp_v44 = 4;
  temp_v43 = 8;
  temp_v45 = 4;
  asdModelInitializeSceneLights(&temp_v37,0);
  asdLoadFileSyncNoContext(&LAB_0013605c,0,1,0x80);
  gfxSetupResGraphicsFile();
  temp_v3 = FUN_0013a608(1);
  handleRegistryCreate();
  asdGxCommandListCreate();
  DAT_0057ffd8 = temp_v3;
  asdGxCommandListCreate();
  DAT_0057ffdc = temp_v3;
  asdTextSystemInit();
  asdPrimInit(0x100000);
  asdProcessInit(0x163);
  commandQueueResetDefaults();
  asdTMTexTableLoadList(&LAB_00136078);
  screenFadeSlotsReset();
  ifTouchAcquireUser();
  FUN_00137144();
  FUN_0013a11c();
  FUN_0013ba70();
  FUN_0013ba3c();
  FUN_0013ba0c();
  FUN_001394ec(7);
  FUN_001389ec(2);
  asdGxLoadMaterialShader();
  asdTMTexTableLoadTmx(0x21,0);
  asdTMTexTablePrepareNodeImage(0x21,0);
  gameDataAllocBlocks();
  FUN_00139508(0);
  asdGxSetFrameInterval(1);
  soundSetupArchiveAndSlots();
  soundInitializePersistentSlots();
  voiceRequestInitialize();
  soundEffectInitializeDelay();
  titleConfigSetDefaults();
  titleConfigApply();
  FUN_0013963c();
  asdSequenceRequest(0x1b,0);
  temp_v22 = (romwright_code *)&LAB_001385ec;
  temp_v23 = 0;
  temp_v24 = 0;
  asdProcessCreateSimple(&LAB_00136090,0x65,0);
  temp_v22 = titleStartCommandRecording;
  temp_v23 = 0;
  temp_v24 = 0;
  asdProcessCreateSimple(&LAB_001360a4,0x66,0);
  temp_v22 = titleStopCommandRecording;
  temp_v23 = 0;
  temp_v24 = 0;
  asdProcessCreateSimple(&LAB_001364b8,0x6b,0);
  temp_v22 = titlePrepareDrawFrame;
  temp_v23 = 0;
  temp_v24 = 0;
  asdProcessCreateSimple(&LAB_001364cc,0x70,0);
  temp_v22 = renderCtxApplyCurrentA;
  temp_v23 = 0;
  temp_v24 = 0;
  asdProcessCreateSimple(&LAB_001364dc,0x77,0);
  temp_v22 = (romwright_code *)&LAB_001380f8;
  temp_v23 = 0;
  temp_v24 = 0;
  asdProcessCreateSimple(&LAB_001364ec,0x74,0);
  temp_v22 = titleEndCommandList;
  temp_v23 = 0;
  temp_v24 = 0;
  asdProcessCreateSimple(&LAB_00136500,0x76,0);
  temp_v22 = titleBeginCommandList;
  temp_v23 = 0;
  temp_v24 = 0;
  asdProcessCreateSimple(&LAB_001364cc,0x88,0);
  temp_v22 = titleSubmitCommandList;
  temp_v23 = 0;
  temp_v24 = 0;
  asdProcessCreateSimple(&LAB_00136514,0xcb,0);
  temp_v22 = renderCtxBeginPass;
  temp_v23 = 0;
  temp_v24 = 0;
  asdProcessCreateSimple(&LAB_00136524,0xcc,0);
  temp_v22 = titleRunActiveCommand;
  temp_v23 = 0;
  temp_v24 = 0;
  asdProcessCreateSimple(&LAB_00136538,0xcd,0);
  temp_v22 = titleSceneStep;
  temp_v23 = 0;
  temp_v24 = 0;
  asdProcessCreateSimple(&LAB_00136548,0xd2,0);
  temp_v22 = renderCtxApplyCurrentB;
  temp_v23 = 0;
  temp_v24 = 0;
  asdProcessCreateSimple(&LAB_00136558,0xd3,0);
  temp_v22 = titleSubmitCommandAndUpdateMode;
  temp_v23 = 0;
  temp_v24 = 0;
  asdProcessCreateSimple(&LAB_00136568,0xe4,0);
  temp_v22 = (romwright_code *)&LAB_00138890;
  temp_v23 = 0;
  temp_v24 = 0;
  asdProcessCreateSimple(&LAB_00136578,0x7e,0);
  temp_v23 = 0;
  temp_v22 = (romwright_code *)&LAB_001388ac;
  temp_v24 = 0;
  asdProcessCreateSimple(&LAB_00136590,0xda,0);
  temp_v22 = (romwright_code *)&LAB_00138890;
  temp_v23 = 0;
  temp_v24 = 0;
  asdProcessCreateSimple(&LAB_001365a4,0x78,0);
  temp_v23 = 0;
  temp_v22 = (romwright_code *)&LAB_001388ac;
  temp_v24 = 0;
  asdProcessCreateSimple(&LAB_001365b8,0xd4,0);
  temp_v22 = (romwright_code *)&LAB_00138850;
  temp_v23 = 0;
  temp_v24 = 0;
  asdProcessCreateSimple(&LAB_001365d0,0xe5,0);
  temp_v22 = (romwright_code *)&LAB_001380dc;
  temp_v23 = 0;
  temp_v24 = 0;
  asdProcessCreateSimple(&LAB_001365e8,0xe7,0);
  temp_v22 = titleTimedOverlayDraw;
  temp_v23 = 0;
  temp_v24 = 0;
  asdProcessCreateSimple(&LAB_001365fc,0x162,0);
  temp_v22 = (romwright_code *)&LAB_0013767c;
  temp_v23 = 0;
  temp_v24 = 0;
  asdProcessCreateSimple(&LAB_0013660c,0x8a,0);
  temp_v22 = (romwright_code *)&LAB_00137668;
  temp_v23 = 0;
  temp_v24 = 0;
  asdProcessCreateSimple(&LAB_00136620,0x160,0);
  FUN_0013a48c(6);
  modelStartWorkerProcesses(0x67,0x6a,0xe6,0);
  FUN_0013b3d0(g_handleRegistry,0x67,0x69,0xe6);
  frameTexCreate(1);
  FUN_0013778c(0);
  temp_v16 = 0.25f;
  renderCtxSetupScreenCamera(g_renderCtx);
  gameDataBlocksReleaseHold(0xf);
  gameDataFlagsClearBits(7);
  gameDataBlocksMaskClearBits(1);
  DAT_0057ffd3 = 0;
  clockGetTicksAsMicroseconds(&temp_v22);
  temp_v3 = (unsigned int)(romwright_zext_4_8(temp_v22) * 1000000);
  randSetLcgState(temp_v3,(int)(romwright_zext_4_8(temp_v22) * 1000000 >> 0x20));
  temp_v19 = randSetSeed(temp_v3);
  temp_v18 = 100.0f;
LAB_00136430:
  do {
    do {
      do {
        software_interrupt(0x28);
        uRam0057fff0.whole = temp_v19;
        FUN_00140ba4();
        temp_v2 = engineGetStateFlag();
        g_titleFlags = temp_v2 != 0;
        temp_v2 = nngxIsStereoVisionAllowed();
        if (temp_v2 != 0) {
          DAT_0057ffd1 = '\x01';
          asdProcessSetGroupEnabled(0xcc,1);
          asdProcessSetGroupEnabled(0xda,1);
          asdProcessSetGroupEnabled(0xdd,1);
          asdProcessSetGroupEnabled(0xe1,1);
          asdProcessSetGroupEnabled(0xe2,1);
        }
        else {
          DAT_0057ffd1 = '\0';
          asdProcessSetGroupEnabled(0xcc,0);
          asdProcessSetGroupEnabled(0xda,0);
          asdProcessSetGroupEnabled(0xdd,0);
          asdProcessSetGroupEnabled(0xe1,0);
          asdProcessSetGroupEnabled(0xe2,0);
        }
        asdGxSetChannelFlags(0,temp_v2 == 0);
        temp_v2 = 0;
        if ((DAT_0057ffd1 != '\0') && (temp_v2 = iRam0057ffec + 1, iRam0057ffec + 1 >= 3)) {
          temp_v2 = 2;
        }
        iRam0057ffec = temp_v2;
        faderStepAll();
        if (g_jyoucyuLevel != '\0') {
          resourceRunDeferredDestroys();
          if (g_jyoucyuLevel != '\0') {
            if (iRam0057ffe0 >= 0x1e) {
              iRam0057ffe0 = iRam0057ffe0 - 0x1e;
              FUN_00138aa4(1);
              temp_v2 = FUN_0013bdb8(1);
              if (temp_v2 != 0) {
                dataTable02Sub3GetRecord();
                FUN_0013bb34();
              }
            }
            iRam0057ffe0 = iRam0057ffe0 + 1;
            FUN_00139b6c();
          }
        }
        asdProcessUpdate(0);
        temp_v20 = romwright_piece_4_4(temp_v5,(unsigned int)DAT_0057ffd3);
        temp_v19 = uRam0057fff0.whole;
        if (DAT_0057ffd3 == 0) {
          temp_v4 = (unsigned int)g_mobiclipProcess;
          if (temp_v4 == 0) {
            bgmRequestChannelsUpdate();
            soundFlushEventQueue();
            temp_v4 = voiceRequestUpdate();
          }
          asdPrimSwapBuffers(temp_v4);
          asdGxSubmitFrame(iRam0057ffec >= 2);
          temp_v20 = jyoucyuGetTableEntry(1);
          temp_v4 = (unsigned int)temp_v20;
          temp_v15 = temp_v4 == 0;
          if (temp_v15) {
            temp_v4 = (unsigned int)g_mobiclipProcess;
          }
          temp_v20 = romwright_piece_4_4((int)((unsigned long long)temp_v20 >> 0x20),temp_v4);
          temp_v19 = uRam0057fff0.whole;
          if (temp_v15 && temp_v4 == 0) {
            temp_v20 = FUN_00137e5c();
            temp_v19 = uRam0057fff0.whole;
          }
        }
        uRam0057fff0.s4[1] = (int)(temp_v19 >> 0x20);
        uRam0057fff0.u4[0] = (unsigned int)temp_v19;
        software_interrupt(0x28);
        temp_v12 = (unsigned int)temp_v20 - (unsigned int)uRam0057fff0.whole;
        temp_v4 = (int)((unsigned long long)temp_v20 >> 0x20) -
                (uRam0057fff0.s4[1] + (unsigned int)((unsigned int)temp_v20 < (unsigned int)uRam0057fff0.whole));
        temp_v21 = (unsigned long long)temp_v12 * 3 +
                 (((unsigned long long)
                   (unsigned int)(((int)temp_v4 >> 0x1f) * -0x452cb512 +
                         (int)((unsigned long long)temp_v4 * 0xbad34aee >> 0x20)) << 0x20) |
                 (((unsigned long long)temp_v4 * 0xbad34aee) & 0xffffffff)) +
                 romwright_piece_4_4(temp_v4 * 3,(int)((unsigned long long)temp_v12 * 0xbad34aee >> 0x20));
        temp_v6 = (unsigned int)(temp_v21 >> 0x20);
        temp_v2 = (int)temp_v6 >> 0x1f;
        temp_v1 = (unsigned long long)temp_v6 * 0xe353f7cf +
                romwright_piece_4_4(temp_v2 * -0x1cac0831,(int)((temp_v21 & 0xffffffff) * 0xe353f7cf >> 0x20));
        temp_v0 = (temp_v21 & 0xffffffff) * 0x20c49ba5;
        temp_v14 = (unsigned int)((unsigned long long)temp_v1 >> 0x20);
        temp_v13 = (unsigned int)((unsigned long long)temp_v6 * 0x20c49ba5);
        temp_v4 = (int)((unsigned long long)temp_v0 >> 0x20) + (unsigned int)romwright_carry_4((unsigned int)temp_v1,(unsigned int)temp_v0);
        temp_v12 = temp_v4 + temp_v14;
        uRam0057fff8.whole = temp_v20;
        uRam0057fff0.whole = temp_v19;
        asdGxPresetsGetDepth();
        temp_v17 = (float)VectorSignedToFloat((((temp_v12 + temp_v13) >> 7) |
                                            ((((int)temp_v14 >> 0x1f) + (unsigned int)romwright_carry_4(temp_v4,temp_v14) +
                                              temp_v2 * 0x20c49ba5 +
                                              (int)((unsigned long long)temp_v6 * 0x20c49ba5 >> 0x20) +
                                             (unsigned int)romwright_carry_4(temp_v12,temp_v13)) * 0x2000000)) - temp_v2,
                                            (unsigned char)(in_fpscr >> 0x16) & 3);
        temp_v16 = (float)(int)((temp_v17 * temp_v18) / temp_v16);
        DAT_0057ffe8 = temp_v16;
        if (g_mobiclipProcess == 0) {
          if ((int)temp_v16 < 100) {
            FUN_00139ab0();
          }
          else {
            asdGxResumeAndApplyPreset();
          }
        }
        titleConfigApplyTarget(g_handleRegistry);
        if (DAT_0057ffd3 != 0) {
          temp_v2 = gameDataBlocksFlagGet();
          if (temp_v2 != 0) {
            asdGxWaitForPreviousFrame();
            if (g_mobiclipProcess != 0) {
              titleCloseMoviePlayer(3);
            }
            FUN_0013be20();
            temp_v2 = FUN_00138ca4();
            if (temp_v2 != 0) {
              contentUnmount();
            }
            temp_v2 = FUN_00138cb4();
            if (temp_v2 != 0) {
              FUN_001386b4();
            }
            temp_v2 = FUN_00139828();
            if (temp_v2 != 0) {
              FUN_00138cc4();
            }
            FUN_00139518();
            FUN_00137f94();
            appletCloseApplication();
          }
        }
        temp_v20 = appletProcessSleepQuery();
        temp_v3 = (unsigned int)((unsigned long long)temp_v20 >> 0x20);
        if ((int)temp_v20 == 2) {
          if (g_mobiclipProcess != 0) {
            titleCloseMoviePlayer(2);
          }
          appletReplySleepQueryAllow();
          gameDataSmallBlockFinalize();
          appletUnlockAndRestoreDisplay();
          temp_v3 = temp_v7;
          if (g_mobiclipProcess != 0) {
            titleSelectMovieResource(2);
            temp_v3 = temp_v8;
          }
        }
        temp_v19 = romwright_piece_4_4(temp_v3,(unsigned int)DAT_0057ffd3);
      } while (DAT_0057ffd3 != 0);
      temp_v20 = appletProcessHomeButton();
      temp_v3 = (unsigned int)((unsigned long long)temp_v20 >> 0x20);
      temp_v2 = (int)temp_v20;
      if (!(temp_v2 == 1 || temp_v2 == 2)) {
        if (temp_v2 == 3) {
          if (DAT_0057ffd2 != '\0') {
            appletUnlockAndSleepIfShellClosed();
            temp_v3 = temp_v9;
          }
          else {
            if (g_mobiclipProcess != 0) {
              titleCloseMoviePlayer(0);
            }
            asdGxWaitForPreviousFrame();
            FUN_0013b7e0();
            temp_v20 = appletIsExitRequested();
            temp_v3 = (unsigned int)((unsigned long long)temp_v20 >> 0x20);
            if ((int)temp_v20 == 0) {
              temp_v20 = FUN_0015a410();
              temp_v3 = (unsigned int)((unsigned long long)temp_v20 >> 0x20);
              if ((int)temp_v20 != 0) {
                if (g_mobiclipProcess != 0) {
                  titleCloseMoviePlayer(3);
                  FUN_0015a5c0(0,0,g_appletCloseReason);
                  temp_v3 = temp_v10;
                }
                DAT_0057ffd3 = 1;
              }
            }
            else {
              if (g_mobiclipProcess != 0) {
                titleCloseMoviePlayer(3);
                FUN_0015a5c0(0,0,g_appletCloseReason);
                temp_v3 = temp_v10;
              }
              DAT_0057ffd3 = 1;
            }
            temp_v19 = romwright_piece_4_4(temp_v3,(unsigned int)DAT_0057ffd3);
            if (DAT_0057ffd3 != 0) goto LAB_00136430;
            if (g_mobiclipProcess != 0) {
              titleSelectMovieResource(0);
            }
            gameDataSmallBlockFinalize();
            temp_v3 = temp_v11;
          }
        }
      }
      else {
        if (DAT_0057ffd2 == '\0') {
          DAT_0057ffe4 = 0x58;
        }
        DAT_0057ffd2 = '\x01';
      }
      temp_v19 = romwright_piece_4_4(temp_v3,(unsigned int)DAT_0057ffd3);
    } while (DAT_0057ffd3 != 0);
    temp_v21 = FUN_00139c4c();
    temp_v19 = temp_v21 & 0xffffffff00000000;
  } while ((int)temp_v21 == 0);
  sleepQueryAnswer(1);
  if (g_mobiclipProcess != 0) {
    titleCloseMoviePlayer(1);
  }
  asdGxWaitForPreviousFrame();
  FUN_0013b8f8();
  asdProcessPauseAll();
  temp_v2 = appletIsExitRequested();
  if (temp_v2 == 0) {
    temp_v2 = FUN_0015a410();
    if (temp_v2 != 0) {
      if (g_mobiclipProcess != 0) {
        titleCloseMoviePlayer(3);
        FUN_0015a5c0(0,0,g_appletCloseReason);
      }
      DAT_0057ffd3 = 1;
    }
  }
  else {
    if (g_mobiclipProcess != 0) {
      titleCloseMoviePlayer(3);
      FUN_0015a5c0(0,0,g_appletCloseReason);
    }
    DAT_0057ffd3 = 1;
  }
  if ((DAT_0057ffd3 == 0) && (g_mobiclipProcess != 0)) {
    titleSelectMovieResource(1);
  }
  temp_v19 = sleepAllow(1);
  goto LAB_00136430;
}

} /* extern "C" */
