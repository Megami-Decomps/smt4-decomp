/* NON_MATCHING: action-scale payload contract recovered; the battle-state dispatcher still has decompiler-shaped 64-bit masks, call contracts and control flow. */
#include "romwright_types.h"
#include "battle/BattleActionScale.h"
struct BtlMainStateA;

extern "C" {

int scrScriptProcessDestroy(void);
int slotSetRequest(...);
int asdLoadFileAsyncSimple(...);
int btlEditorCreate(...);

int jobStop(...);
int buttonHelpSetPreset(...);
int dataTable01GetRecordWithAocOverride(...);
int nkmBaseGetRecord(void);
int asdMemFree(void);
int dialogClose(...);
int messageForwardDefaultMode(...);
int FUN_002854d8(...);
int btlResultTaskStart(...);
int mapDepartPrepare(void);
int libc_strcpy(...);
int scrSetStringSlot(...);
int FUN_0031cd00(...);
int FUN_0031f138(...);
int btlTurnEnd(...); // declcheck: local (kept as drafted until this unit is rewritten)
int soundChannelStopAll(...);
int btlMainEnterFixedParty(...);
int btlMainLeaveFixedParty(...);
int FUN_003f135c(...);
int FUN_0041817c(...);
int FUN_004aa854(...);
int unitRecordResetCurrentValues(void);
int btlHelpFreeEntries(void);
int btlCameraReleaseTransientResources(...);
int state339CFinish(void);
int btlQueueHelpMessage(...); // declcheck: local (kept as drafted until this unit is rewritten)
int FUN_004fed5c(...);

int lcgRandomGetNormalizedFloat(void);
int btlEventTaskCreate(...);
void btlActionRingStartCalc(BtlMainStateA *, unsigned int mode, int combatantIndex, BattleActionScale scale, unsigned int option);
int btlEncountInitialize(...);
int FUN_00363990(...);
int btlTurnStart(...); // declcheck: local (kept as drafted until this unit is rewritten)
int FUN_003e49e8(void);
int battleInitializeEnemyFormation(...);
int btlTurnOrderAdvance(...); // declcheck: local (kept as drafted until this unit is rewritten)
int btlFindFirstEntryMatchingCategoryAndRequiredMask(void); // declcheck: local (kept as drafted until this unit is rewritten)
int btlHasFilteredCommand(void);
int btlAiBuildTurnOrder(...); // declcheck: local (kept as drafted until this unit is rewritten)
int btlPopFilteredCommand(...);
int gameCounterAddSaturating(...);
int FUN_004aa2e0(...);
int FUN_004abba8(...);
int btlUiIdsRefresh(...);
int FUN_004c8e30(...);
int FUN_004d7a70(...);
int FUN_004d7fe4(...);
int FUN_004d88fc(...);
int state4DStop(...);
int state4DStart(...);
int btlStageResetAndClearCameraFlag(...);
int btlQueueDuplicateSuppressedAction(...);
int FUN_004fdb18(...);
int FUN_004feecc(...);
int VectorSignedToFloat(...);

int saveSlotFindSelected(void);
int messageSetScriptDisplayMode(void);
int FUN_0021c118(...);
int btlCreateUiDrawJobs(...);
int btlAutoStartCalculation(...);
int FUN_0027249c(...);
int FUN_002726b8(...);
int FUN_002919b4(...);
int btlStageCreate(...);
int btlCameraCreate(...);
int btlEffectCreateTasks(...);
int btlTalkBustUpCreate(void);
int sysMemClear(...);
int FUN_00301ad0(...);
int FUN_0037693c(...);
int btlPartnerAttackInitialize(...);
int soundChannelRequestIfEnabled(...);
void bgmRequestSelectedChannelFade(unsigned int frames);
int btlInitializeDemonUnitState(int, unsigned char [688], unsigned int, int);
int btlActionPrepareFromSource(int, int, int);
int FUN_003ea69c(int, unsigned char [688], unsigned int);
int btlMainBuffersFree(int, int);
int btlUnitStateInitFromRecord(...);
int btlDecideEnemyFlee(int, int);
int FUN_003f1d74(int);
int countersAddSaturating(...);
int FUN_004a8edc(...);
int slotStreakUpdate(void);
int btlSelectFirstPartyAssistParticipant(void);
int FUN_004ca63c(...);

/* stack frame of param_1: 7 slot(s), 28 byte(s) */
typedef struct {
    unsigned int sp24; /* 0x24: local_24 */
    unsigned int sp42C; /* 0x42c: local_42c */
    unsigned int sp430; /* 0x430: local_430 */
    unsigned int sp434; /* 0x434: local_434 */
    unsigned int sp438; /* 0x438: local_438 */
    unsigned int sp43C; /* 0x43c: local_43c */
    unsigned int sp440; /* 0x440: local_440 */
} param_1_stack;

extern unsigned int g_btlScriptUnit; /* 0x57113c */
extern int g_btlCamera; /* 0x571508 */
extern int g_btlAux; /* 0x573808 */ // declcheck: local (kept as drafted until this unit is rewritten)
extern int g_btlEvent; /* 0x573898 */
extern int g_btlMain; /* 0x573920 */
extern int DAT_00573940; /* 0x573940 */
extern unsigned int DAT_00573978; /* 0x573978 */
extern unsigned int DAT_0057397c; /* 0x57397c */
extern unsigned int DAT_00573990; /* 0x573990 */
extern unsigned int DAT_00573994; /* 0x573994 */
extern unsigned int DAT_005739a0; /* 0x5739a0 */
extern unsigned int DAT_005739a4; /* 0x5739a4 */
extern unsigned int DAT_005739c8; /* 0x5739c8 */
extern unsigned int DAT_005739cc; /* 0x5739cc */
extern unsigned int DAT_005739e0; /* 0x5739e0 */
extern unsigned int DAT_005739e4; /* 0x5739e4 */
extern unsigned int DAT_005739e8; /* 0x5739e8 */
extern unsigned int DAT_005739ec; /* 0x5739ec */
extern unsigned int DAT_005739f0; /* 0x5739f0 */
extern unsigned int DAT_005739f4; /* 0x5739f4 */
extern unsigned int DAT_005739f8; /* 0x5739f8 */
extern unsigned int DAT_005739fc; /* 0x5739fc */
extern unsigned int DAT_00573a08; /* 0x573a08 */
extern unsigned int DAT_00573a0c; /* 0x573a0c */
extern unsigned int DAT_00573a18; /* 0x573a18 */
extern unsigned int DAT_00573a1c; /* 0x573a1c */
extern unsigned int DAT_00573a20; /* 0x573a20 */
extern unsigned int DAT_00573a24; /* 0x573a24 */
extern unsigned int DAT_00573a48; /* 0x573a48 */
extern unsigned int DAT_00573a4c; /* 0x573a4c */
extern unsigned int DAT_00573a50; /* 0x573a50 */
extern unsigned int DAT_00573a54; /* 0x573a54 */
extern unsigned int DAT_00573a58; /* 0x573a58 */
extern unsigned int DAT_00573a5c; /* 0x573a5c */
extern unsigned int DAT_00573a70; /* 0x573a70 */
extern unsigned int DAT_00573a74; /* 0x573a74 */
extern unsigned int DAT_00573ab0; /* 0x573ab0 */
extern unsigned int DAT_00573ab4; /* 0x573ab4 */
extern unsigned int DAT_00573ac8; /* 0x573ac8 */
extern unsigned int DAT_00573acc; /* 0x573acc */
extern unsigned int DAT_00573ae8; /* 0x573ae8 */
extern unsigned int DAT_00573aec; /* 0x573aec */
extern unsigned int DAT_00573af0; /* 0x573af0 */
extern unsigned int DAT_00573af4; /* 0x573af4 */
extern unsigned int DAT_00573af8; /* 0x573af8 */
extern unsigned int DAT_00573afc; /* 0x573afc */
extern unsigned int DAT_00573b50; /* 0x573b50 */
extern unsigned int DAT_00573b54; /* 0x573b54 */
extern unsigned int DAT_00573b58; /* 0x573b58 */
extern unsigned int DAT_00573b5c; /* 0x573b5c */
extern unsigned int DAT_00573b60; /* 0x573b60 */
extern unsigned int DAT_00573b64; /* 0x573b64 */
extern unsigned int DAT_00573b68; /* 0x573b68 */
extern unsigned int DAT_00573b6c; /* 0x573b6c */
extern int g_btlPartnerAttack; /* 0x573c50 */
extern unsigned int g_btlStageModel; /* 0x57a4f8 */
extern unsigned int g_btlUiBlock; /* 0x57a9c8 */

/* Unsupported intrinsic, declaration required: VectorSignedToFloat (CALLOTHER). */
/* Supplied declaration required: saveSlotFindSelected. */
/* Supplied declaration required: jobStop. */
extern int lcgRandomRange(unsigned int);
extern int jobIsValid(unsigned int);
/* Supplied declaration required: buttonHelpSetPreset. */
/* Supplied declaration required: messageSetScriptDisplayMode. */
extern unsigned int recordGetScaledMaximum(void);
/* Supplied declaration required: dataTable01GetRecordWithAocOverride. */
extern unsigned int gameGetPlayerData(void);
/* Supplied declaration required: nkmBaseGetRecord. */
/* Supplied declaration required: asdMemFree. */
extern int gameGetOptions(void);
extern unsigned int unitMapIdToCategory(unsigned short, unsigned int);
/* Supplied declaration required: scrScriptProcessDestroy. */
extern int gameGetSlotTable(void);
/* Supplied declaration required: slotSetRequest. */
/* Supplied declaration required: dialogClose. */
extern int gameDataBlocksGetTableFlag(void);
/* Supplied declaration required: FUN_0021c118. */
extern unsigned int gameGetSaveSlotData(unsigned int);
/* Supplied declaration required: btlCreateUiDrawJobs. */
/* Supplied declaration required: messageForwardDefaultMode. */
extern int dialogIsActive(void);
/* Supplied declaration required: lcgRandomGetNormalizedFloat. */
/* Supplied declaration required: btlAutoStartCalculation. */
/* Supplied declaration required: FUN_0027249c. */
/* Supplied declaration required: FUN_002726b8. */
/* Supplied declaration required: asdLoadFileAsyncSimple. */
/* Supplied declaration required: FUN_002854d8. */
/* Supplied declaration required: FUN_002919b4. */
/* Supplied declaration required: btlEventTaskCreate. */
/* Supplied declaration required: btlStageCreate. */
/* Supplied declaration required: btlActionRingStartCalc. */
/* Supplied declaration required: btlCameraCreate. */
/* Supplied declaration required: btlEditorCreate. */
/* Supplied declaration required: btlEffectCreateTasks. */
/* Supplied declaration required: btlResultTaskStart. */
/* Supplied declaration required: btlTalkBustUpCreate. */
/* Supplied declaration required: btlEncountInitialize. */
/* Supplied declaration required: mapDepartPrepare. */
/* Supplied declaration required: libc_strcpy. */
/* Supplied declaration required: sysMemClear. */
/* Supplied declaration required: FUN_00301ad0. */
/* Supplied declaration required: scrSetStringSlot. */
/* Supplied declaration required: FUN_0031cd00. */
extern int gameDataGetEntryFlags(short);
/* Supplied declaration required: FUN_0031f138. */
/* Supplied declaration required: FUN_00363990. */
/* Supplied declaration required: FUN_0037693c. */
/* Supplied declaration required: btlPartnerAttackInitialize. */
/* Supplied declaration required: btlTurnStart. */
/* Supplied declaration required: btlTurnEnd. */
/* Supplied declaration required: soundChannelRequestIfEnabled. */
/* Supplied declaration required: soundChannelStopAll. */
extern int gameDataFlagTestBit(unsigned int);
/* Supplied declaration required: FUN_003e49e8. */
/* Supplied declaration required: battleInitializeEnemyFormation. */
/* Supplied declaration required: btlTurnOrderAdvance. */
/* Supplied declaration required: btlInitializeDemonUnitState. */
/* Supplied declaration required: btlActionPrepareFromSource. */
/* Supplied declaration required: FUN_003ea69c. */
/* Supplied declaration required: btlFindFirstEntryMatchingCategoryAndRequiredMask. */
/* Supplied declaration required: btlHasFilteredCommand. */
/* Supplied declaration required: btlMainBuffersFree. */
/* Supplied declaration required: btlUnitStateInitFromRecord. */
/* Supplied declaration required: btlMainEnterFixedParty. */
/* Supplied declaration required: btlMainLeaveFixedParty. */
/* Supplied declaration required: btlDecideEnemyFlee. */
/* Supplied declaration required: FUN_003f135c. */
/* Supplied declaration required: FUN_003f1d74. */
/* Supplied declaration required: btlAiBuildTurnOrder. */
/* Supplied declaration required: btlPopFilteredCommand. */
/* Supplied declaration required: gameCounterAddSaturating. */
/* Supplied declaration required: countersAddSaturating. */
/* Supplied declaration required: FUN_0041817c. */
/* Supplied declaration required: FUN_004a8edc. */
/* Supplied declaration required: FUN_004aa2e0. */
/* Supplied declaration required: FUN_004aa854. */
/* Supplied declaration required: FUN_004abba8. */
/* Supplied declaration required: btlUiIdsRefresh. */
/* Supplied declaration required: unitRecordResetCurrentValues. */
/* Supplied declaration required: slotStreakUpdate. */
/* Supplied declaration required: btlSelectFirstPartyAssistParticipant. */
/* Supplied declaration required: btlHelpFreeEntries. */
/* Supplied declaration required: FUN_004c8e30. */
/* Supplied declaration required: FUN_004ca63c. */
/* Supplied declaration required: FUN_004d7a70. */
/* Supplied declaration required: FUN_004d7fe4. */
extern int isEntryUsable(int);
/* Supplied declaration required: FUN_004d88fc. */
/* Supplied declaration required: state4DStop. */
/* Supplied declaration required: state4DStart. */
extern unsigned int *btlUnitGet(unsigned int);
/* Supplied declaration required: btlCameraReleaseTransientResources. */
/* Supplied declaration required: state339CFinish. */
/* Supplied declaration required: btlStageResetAndClearCameraFlag. */
/* Supplied declaration required: btlQueueDuplicateSuppressedAction. */
/* Supplied declaration required: btlQueueHelpMessage. */
/* Supplied declaration required: FUN_004fdb18. */
/* Supplied declaration required: FUN_004fed5c. */
/* Supplied declaration required: FUN_004feecc. */
extern int NaviMain_GetPosX(void);


/* WARNING: Type propagation algorithm not settling */

void FUN_002ba998(unsigned int param_1)

{
/* irregular: 24 goto(s); irregular input(s): in_fpscr; 90 native warning(s); review required */
  short temp_v0;
  unsigned int temp_v1;
  unsigned int temp_v2;
  unsigned int temp_v3;
  unsigned int temp_v4;
  short temp_v5;
  int temp_v6;
  unsigned int *puVar8;
  int temp_v7;
  int temp_v8;
  unsigned int temp_v9;
  int *piVar12;
  unsigned int temp_v10;
  unsigned int temp_v11;
  int temp_v12;
  unsigned int temp_v13;
  int *piVar17;
  unsigned int *puVar18;
  unsigned int temp_v14;
  unsigned int *puVar20;
  int temp_v15;
  short *psVar22;
  int temp_v16;
  int unaff_r10;
  unsigned char temp_v17;
  unsigned char temp_v18;
  unsigned int in_fpscr;
  float temp_v19;
  float temp_v20;
  float temp_v21;
  unsigned int temp_v22 [89];
  unsigned char temp_v23 [688];
  
  temp_v7 = g_btlMain;
  if (g_btlMain == 0) {
    return;
  }
  temp_v11 = *(unsigned int *)(g_btlMain + 0x88);
  *(unsigned int *)(g_btlMain + 0x88) = param_1;
  *(unsigned int *)(temp_v7 + 0x94) = 0;
  *(unsigned int *)(temp_v7 + 0x90) = temp_v11;
  *(unsigned int *)(temp_v7 + 0x8c) = 0xffffffff;
  *(unsigned int *)(temp_v7 + 0x9c) = 0;
  temp_v10 = DAT_005739cc;
  temp_v9 = DAT_005739c8;
  switch(*(unsigned int *)(temp_v7 + 0x88)) {
  case 1:
    FUN_002919b4(temp_v7,0);
    return;
  case 2:
    btlMainBuffersFree(temp_v7,*(int *)(temp_v7 + 0xf0) != 0x16a && *(int *)(temp_v7 + 0xf0) != 0x16c);
    if (*(int *)(temp_v7 + 0xf0) >= 1) {
      temp_v10 = DAT_005739e4 | *(unsigned int *)(temp_v7 + 0x45a4);
      temp_v9 = *(unsigned int *)(temp_v7 + 0x45a0) | DAT_005739e0;
    }
    else {
      temp_v9 = *(unsigned int *)(temp_v7 + 0x45a0) & ~DAT_005739e0;
      temp_v10 = *(unsigned int *)(temp_v7 + 0x45a4) & ~DAT_005739e4;
    }
    *(unsigned int *)(temp_v7 + 0x45a0) = temp_v9;
    *(unsigned int *)(temp_v7 + 0x45a4) = temp_v10;
    sysMemClear((unsigned int *)(temp_v7 + 0xf4),0x84);
    *(unsigned int *)(temp_v7 + 0xf4) = 0;
    *(unsigned int *)(temp_v7 + 0xf8) = 0;
    *(unsigned int *)(temp_v7 + 0xfc) = 0;
    *(unsigned int *)(temp_v7 + 0x100) = 0;
    *(unsigned int *)(temp_v7 + 0x104) = 0;
    *(unsigned int *)(temp_v7 + 0x108) = 0;
    *(unsigned int *)(temp_v7 + 0x124) = 0x3f800000;
    *(unsigned int *)(temp_v7 + 0x128) = 0x3f800000;
    btlActionPrepareFromSource(temp_v7,temp_v7 + 0xf4,0);
    slotStreakUpdate();
    btlSelectFirstPartyAssistParticipant();
    btlDecideEnemyFlee(temp_v7,0);
    if (*(short *)(temp_v7 + 0x11c) != 0) {
      FUN_003f1d74(temp_v7);
    }
    temp_v6 = gameGetSlotTable();
    temp_v11 = gameGetPlayerData();
    FUN_003ea69c(temp_v7,temp_v23,temp_v11);
    FUN_004ca63c(temp_v7,temp_v23,0,0,0);
    temp_v9 = 0;
    do {
      if (-1 < *(char *)(temp_v6 + temp_v9 + 0x1ca0)) {
        temp_v11 = gameGetSaveSlotData(temp_v9);
        btlInitializeDemonUnitState(temp_v7,temp_v23,temp_v11,0);
        FUN_004ca63c(temp_v7,temp_v23,0,temp_v9 + 1,0);
      }
      temp_v9 = (temp_v9 + 1) & 0xffff;
    } while (temp_v9 < 3);
    temp_v6 = saveSlotFindSelected();
    if (temp_v6 != 0) {
      btlUnitStateInitFromRecord(temp_v7,temp_v23,temp_v6,0);
      FUN_004ca63c(temp_v7,temp_v23,2,0x36,0);
    }
    temp_v6 = saveSlotFindSelected();
    if (temp_v6 != 0) {
      temp_v11 = unitMapIdToCategory(*(unsigned short *)(temp_v6 + 300),0);
      switch(temp_v11) {
      default:
        break;
      case 1:
        temp_v11 = 0x10;
        countersAddSaturating(temp_v11,1);
        break;
      case 2:
        temp_v11 = 0x11;
        countersAddSaturating(temp_v11,1);
        break;
      case 3:
        temp_v11 = 0x12;
        countersAddSaturating(temp_v11,1);
        break;
      case 4:
        temp_v11 = 0x14;
        countersAddSaturating(temp_v11,1);
        break;
      case 5:
        temp_v11 = 0x13;
        countersAddSaturating(temp_v11,1);
        break;
      case 6:
        temp_v11 = 0x15;
        countersAddSaturating(temp_v11,1);
        break;
      case 7:
        countersAddSaturating(0x16,1);
        break;
      }
    }
    FUN_0037693c(temp_v7);
    btlCameraCreate(temp_v7);
    btlAutoStartCalculation(temp_v7);
    temp_v6 = jobIsValid(*(unsigned int *)(temp_v7 + 0x78));
    if (temp_v6 == 0) {
      btlCreateUiDrawJobs(temp_v7);
    }
    FUN_004a8edc(g_btlUiBlock,0);
    FUN_002726b8(temp_v7);
    btlStageCreate(temp_v7);
    btlEffectCreateTasks(temp_v7);
    FUN_00301ad0(temp_v7);
    FUN_0027249c(temp_v7);
    btlPartnerAttackInitialize(temp_v7);
    btlTalkBustUpCreate();
    messageSetScriptDisplayMode();
    if (DAT_00573940 >= 0) {
      DAT_00573940 = -1;
    }
    else {
      bgmRequestSelectedChannelFade(0x1e);
    }
    temp_v6 = *(int *)(temp_v7 + 0x118);
    *(int *)(temp_v7 + 0x4ce8) = temp_v6;
    if (!((*(unsigned int *)(temp_v7 + 0x45a4) & DAT_005739e4) == 0 &&
         (*(unsigned int *)(temp_v7 + 0x45a0) & DAT_005739e0) == 0)) {
      if ((*(unsigned int *)(temp_v7 + 0x10c) & 0x40000000) != 0) {
        temp_v15 = *(int *)(temp_v7 + 0x4ce4);
        if (temp_v15 == 0x100002b) {
          return;
        }
        temp_v6 = 0x100002b;
      }
      else {
        if (temp_v6 < 0) {
          return;
        }
        temp_v15 = *(int *)(temp_v7 + 0x4ce4);
        if (temp_v15 == temp_v6) {
          return;
        }
      }
    }
    else if (((*(unsigned int *)(temp_v7 + 0x45a4) & DAT_005739ec) == 0 &&
              (*(unsigned int *)(temp_v7 + 0x45a0) & DAT_005739e8) == 0) &&
            ((*(unsigned int *)(temp_v7 + 0x10c) & 0x40000000) != 0)) {
      temp_v15 = *(int *)(temp_v7 + 0x4ce4);
      if (temp_v15 == 0x100002b) {
        return;
      }
      temp_v6 = 0x100002b;
    }
    else {
      if (temp_v6 < 0) {
        return;
      }
      temp_v15 = *(int *)(temp_v7 + 0x4ce4);
      if (temp_v15 == temp_v6) {
        return;
      }
    }
    if (temp_v15 != -1) {
      FUN_0021c118(temp_v15,0);
    }
    soundChannelRequestIfEnabled(temp_v6,0,10);
    *(int *)(temp_v7 + 0x4ce4) = temp_v6;
    break;
  case 3:
    *(unsigned int *)(temp_v7 + 0x178) = 0xffffffff;
    *(unsigned int *)(temp_v7 + 0x17c) = 0xffffffff;
    state4DStop(g_btlStageModel,temp_v7);
    FUN_004d88fc(g_btlStageModel,temp_v7);
    state4DStart(g_btlStageModel);
    break;
  case 4:
    *(unsigned char *)(temp_v7 + 0x45b8) = 0;
    *(unsigned char *)(temp_v7 + 0x45b9) = 0;
    *(unsigned int *)(temp_v7 + 0x2414) = 0;
    battleInitializeEnemyFormation(temp_v7);
    temp_v6 = jobIsValid(*(unsigned int *)(temp_v7 + 0x74));
    if (temp_v6 == 0) {
      btlEventTaskCreate(temp_v7);
    }
    btlEncountInitialize(temp_v7);
    if ((*(unsigned int *)(temp_v7 + 0x45a8) & DAT_00573b58) != 0 ||
        (*(unsigned int *)(temp_v7 + 0x45ac) & DAT_00573b5c) != 0) {
      *(unsigned int *)(g_btlCamera + 0x64c) = *(unsigned int *)(g_btlCamera + 0x64c) | 0x10000000;
    }
    break;
  case 5:
    if ((*(unsigned int *)(temp_v7 + 0x45a4) & DAT_00573a24) != 0 ||
        (DAT_00573a20 & *(unsigned int *)(temp_v7 + 0x45a0)) != 0) {
      return;
    }
    temp_v6 = lcgRandomRange(99);
    temp_v15 = gameDataFlagTestBit(0x88);
    if (temp_v15 != 0) {
      temp_v5 = *(short *)(temp_v7 + 0x2000);
      if (temp_v5 != 1) {
        if (temp_v5 != 2) {
          if (temp_v5 != 3) {
            if (temp_v5 == 4) {
              if (temp_v6 < 5) {
                temp_v6 = 4;
                goto LAB_002bb220;
              }
              if (temp_v6 < 0xf) goto LAB_002bb16c;
              if (temp_v6 < 0x28) goto LAB_002bb20c;
joined_r0x002bb180:
              if (temp_v6 < 100) goto LAB_002bb21c;
            }
          }
          else if (temp_v6 >= 7) {
            if (temp_v6 < 0x1e) goto LAB_002bb20c;
            if (temp_v6 < 0x5f) goto LAB_002bb21c;
          }
          else {
LAB_002bb16c:
            temp_v6 = 3;
LAB_002bb220:
            temp_v12 = 0;
            temp_v19 = (float)VectorSignedToFloat(temp_v6,(unsigned char)(in_fpscr >> 0x16) & 3);
            temp_v15 = 0;
            temp_v8 = 0;
            temp_v20 = (float)VectorSignedToFloat((int)*(short *)(temp_v7 + 0x2000),
                                                (unsigned char)(in_fpscr >> 0x16) & 3);
            temp_v21 = (float)VectorSignedToFloat((int)*(short *)(temp_v7 + 0x2000),
                                                (unsigned char)(in_fpscr >> 0x16) & 3);
            temp_v22[0] = 0;
            temp_v22[1] = 0;
            temp_v22[2] = 0;
            temp_v22[3] = 0;
            temp_v19 = temp_v19 / temp_v20;
            temp_v21 = 1.0f / temp_v21;
            temp_v20 = temp_v21 + 0.001f;
            do {
              puVar20 = (unsigned int *)(*(int *)(temp_v7 + 0x1ffc) + temp_v8 * 0x408);
              temp_v9 = *puVar20;
              temp_v10 = puVar20[1];
              if ((((((DAT_00573978 & temp_v9) != 0 || (DAT_0057397c & temp_v10) != 0) &&
                    ((DAT_005739a0 & temp_v9) == 0 && (DAT_005739a4 & temp_v10) == 0)) &&
                   ((temp_v9 & DAT_00573990) == 0 && (temp_v10 & DAT_00573994) == 0)) &&
                  (((short)puVar20[0x9d] == 0 || ((short)puVar20[0x9d] == 4)))) && (temp_v12 < temp_v6))
              {
                lcgRandomGetNormalizedFloat();
                if (temp_v19 < temp_v21) {
                  temp_v19 = temp_v19 + temp_v20;
                }
                else {
                  temp_v12 = temp_v12 + 1;
                  temp_v22[temp_v8] = 1;
                }
              }
              temp_v8 = temp_v8 + 1;
            } while (temp_v8 < 4);
            do {
              puVar20 = (unsigned int *)(*(int *)(temp_v7 + 0x1ffc) + temp_v15 * 0x408);
              temp_v9 = *puVar20;
              temp_v10 = puVar20[1];
              if ((((DAT_00573978 & temp_v9) != 0 || (DAT_0057397c & temp_v10) != 0) &&
                  ((DAT_005739a0 & temp_v9) == 0 && (DAT_005739a4 & temp_v10) == 0)) &&
                 (((temp_v9 & DAT_00573990) == 0 && (temp_v10 & DAT_00573994) == 0 &&
                  ((((short)puVar20[0x9d] == 0 || ((short)puVar20[0x9d] == 4)) &&
                   (0 < (int)temp_v22[temp_v15])))))) {
                FUN_004fdb18(0,0,*(int *)(temp_v7 + 0x1ed4) + temp_v15 * 0x1d0,0x10,0);
              }
              temp_v15 = temp_v15 + 1;
            } while (temp_v15 < 4);
            if (temp_v6 != 0) {
              FUN_004c8e30(8,0,1);
            }
          }
        }
        else {
          if (temp_v6 < 0xf) goto LAB_002bb20c;
          if (temp_v6 < 0x55) goto LAB_002bb21c;
        }
      }
      else {
joined_r0x002bb1e8:
        if (temp_v6 < 0x4b) goto LAB_002bb21c;
      }
    }
    else {
      temp_v15 = gameDataFlagTestBit(0x87);
      temp_v5 = *(short *)(temp_v7 + 0x2000);
      if (temp_v15 != 0) {
        if (temp_v5 != 1) {
          if (temp_v5 != 2) {
            if (temp_v5 != 3) {
              if (temp_v5 == 4) {
                if (temp_v6 < 10) {
                  temp_v6 = 3;
                }
                else {
                  if (temp_v6 >= 0x1e) goto joined_r0x002bb180;
LAB_002bb20c:
                  temp_v6 = 2;
                }
                goto LAB_002bb220;
              }
            }
            else {
              if (temp_v6 < 0xd) goto LAB_002bb20c;
              if (temp_v6 < 0x50) goto LAB_002bb21c;
            }
          }
          else {
            if (temp_v6 < 7) goto LAB_002bb20c;
            if (temp_v6 < 0x46) goto LAB_002bb21c;
          }
        }
        else if (temp_v6 < 0x3c) {
LAB_002bb21c:
          temp_v6 = 1;
          goto LAB_002bb220;
        }
      }
      else if (temp_v5 != 1) {
        if (temp_v5 != 2) {
          if (temp_v5 != 3) {
            if (temp_v5 == 4) {
              if (temp_v6 >= 10) goto joined_r0x002bb1e8;
              goto LAB_002bb20c;
            }
          }
          else {
            if (temp_v6 < 6) goto LAB_002bb20c;
            if (temp_v6 < 0x48) goto LAB_002bb21c;
          }
        }
        else {
          if (temp_v6 < 2) goto LAB_002bb20c;
          if (temp_v6 < 0x39) goto LAB_002bb21c;
        }
      }
      else if (temp_v6 < 0x32) goto LAB_002bb21c;
    }
    if ((DAT_005739f8 & *(unsigned int *)(temp_v7 + 0x45a0)) != 0 ||
        (*(unsigned int *)(temp_v7 + 0x45a4) & DAT_005739fc) != 0) {
      gameCounterAddSaturating(3,1);
    }
    break;
  case 6:
    FUN_004aa2e0(g_btlUiBlock,0);
    temp_v6 = 4;
    do {
      puVar20 = (unsigned int *)(*(int *)(temp_v7 + 0x1ffc) + temp_v6 * 0x408);
      temp_v9 = *puVar20;
      temp_v10 = puVar20[1];
      if ((((DAT_00573978 & temp_v9) != 0 || (DAT_0057397c & temp_v10) != 0) &&
          ((temp_v10 & DAT_005739a4) == 0 && (temp_v9 & DAT_005739a0) == 0)) &&
         ((temp_v10 & DAT_00573994) != 0 || (DAT_00573990 & temp_v9) != 0)) {
        FUN_004fdb18(0,0,*(int *)(temp_v7 + 0x1ed4) + temp_v6 * 0x1d0,0x10,0);
      }
      temp_v6 = temp_v6 + 1;
    } while (temp_v6 < 0x36);
    break;
  case 10:
    btlTurnStart(temp_v7);
    break;
  case 0xb:
    temp_v6 = isEntryUsable(g_btlEvent);
    if (temp_v6 != 0) {
      return;
    }
    temp_v6 = g_btlEvent;
    if (!((DAT_005739f0 & *(unsigned int *)(temp_v7 + 0x45a0)) == 0 &&
         (*(unsigned int *)(temp_v7 + 0x45a4) & DAT_005739f4) == 0)) {
      FUN_004d7a70(g_btlEvent,2,0xffffffff,0);
    }
    else {
      FUN_004d7a70(g_btlEvent,1,0xffffffff,0);
    }
    if (temp_v6 == 0) {
      return;
    }
    FUN_004d7fe4(g_btlEvent);
    break;
  case 0xc:
    *(unsigned int *)(temp_v7 + 0x4ccc) = 0xff;
    temp_v9 = DAT_00573a48;
    puVar20 = (unsigned int *)(temp_v7 + 0x45a0);
    temp_v10 = ~DAT_00573a70;
    *(unsigned int *)(temp_v7 + 0x45a4) = *(unsigned int *)(temp_v7 + 0x45a4) & ~DAT_00573a74 & ~DAT_00573a4c;
    *puVar20 = *puVar20 & temp_v10 & ~temp_v9;
    temp_v6 = temp_v7;
    btlHasFilteredCommand();
    temp_v4 = DAT_005739cc;
    temp_v3 = DAT_005739c8;
    temp_v2 = DAT_005739a4;
    temp_v1 = DAT_005739a0;
    temp_v10 = DAT_0057397c;
    temp_v9 = DAT_00573978;
    if (temp_v6 == 0) {
      temp_v22[1] = temp_v7 + 0x3000;
      if ((*(short *)(temp_v7 + 0x301e) < 0) ||
         (*(short *)(temp_v7 + *(short *)(temp_v7 + 0x301e) * 2 + 0x3006) < 0)) {
        temp_v22[0] = DAT_005739a0;
        temp_v6 = 0;
        temp_v15 = 0xc;
        do {
          temp_v8 = temp_v7 + temp_v6 * 2;
          temp_v12 = (int)*(short *)(temp_v8 + 0x3006);
          if (-1 < temp_v12) {
            puVar18 = (unsigned int *)(*(int *)(temp_v7 + 0x1ffc) + temp_v12 * 0x408);
            temp_v13 = *puVar18;
            temp_v14 = puVar18[1];
            if ((((temp_v14 & temp_v10) == 0 && (temp_v13 & temp_v9) == 0) ||
                ((temp_v14 & temp_v2) != 0 || (temp_v13 & temp_v1) != 0)) ||
               ((temp_v13 & temp_v3) != 0 || (temp_v4 & temp_v14) != 0)) {
              *(unsigned short *)(temp_v8 + 0x3006) = 0xffff;
            }
          }
          temp_v15 = temp_v15 - 1;
          temp_v6 = temp_v6 + 1;
        } while (temp_v15 != 0);
        btlTurnOrderAdvance(temp_v7);
        btlUiIdsRefresh(g_btlUiBlock);
      }
      piVar12 = (int *)(temp_v7 + 0x2410);
      temp_v5 = *(short *)(temp_v7 + *(short *)(temp_v22[1] + 0x1e) * 2 + 0x3006);
      piVar17 = (int *)(temp_v7 + 0x2414);
      *(unsigned int *)(*piVar12 + *piVar17 * 0x10) = 0;
      *(int *)(*piVar12 + *piVar17 * 0x10 + 4) = (int)temp_v5;
      *(unsigned int *)(*piVar12 + *piVar17 * 0x10 + 8) = 0;
      *(unsigned int *)(*piVar12 + *piVar17 * 0x10 + 0xc) = 0;
      *piVar17 = *piVar17 + 1;
    }
    temp_v6 = 0;
    do {
      puVar18 = (unsigned int *)(*(int *)(temp_v7 + 0x1ffc) + temp_v6 * 0x408);
      if ((((puVar18[1] & DAT_0057397c) != 0 || (*puVar18 & DAT_00573978) != 0) &&
          ((puVar18[1] & DAT_005739a4) == 0 && (*puVar18 & DAT_005739a0) == 0)) &&
         ((short)puVar18[0xcd] != 0)) {
        return;
      }
      temp_v6 = temp_v6 + 1;
    } while (temp_v6 < 0x6d);
    temp_v9 = ~DAT_00573ac8;
    *(unsigned int *)(temp_v7 + 0x45a4) = *(unsigned int *)(temp_v7 + 0x45a4) & ~DAT_00573acc;
    *puVar20 = *puVar20 & temp_v9;
    break;
  case 0xd:
    temp_v6 = temp_v7;
    btlPopFilteredCommand(temp_v7,temp_v22);
    if (temp_v6 != 0) {
      BattleActionScale scale = { (s32)temp_v22[2] };
      btlActionRingStartCalc(reinterpret_cast<BtlMainStateA *>(temp_v7),temp_v22[0],temp_v22[1],scale,temp_v22[3]);
      temp_v6 = jobIsValid(*(unsigned int *)(temp_v7 + 0x3c));
      if (temp_v6 != 0) {
        return;
      }
      FUN_00363990(temp_v7);
      return;
    }
    temp_v11 = 0x16;
    if (g_btlMain != 0) {
      *(unsigned int *)(g_btlMain + 0x8c) = temp_v11;
    }
    break;
  case 0xe:
    *(unsigned int *)(temp_v7 + 0xa8) = 0;
    btlAiBuildTurnOrder(temp_v7);
    temp_v11 = 0xc;
    if (g_btlMain != 0) {
      *(unsigned int *)(g_btlMain + 0x8c) = temp_v11;
    }
    break;
  case 0xf:
    if (!((*(unsigned int *)(temp_v7 + 0x45a4) & DAT_00573ab4) == 0 &&
         (DAT_00573ab0 & *(unsigned int *)(temp_v7 + 0x45a0)) == 0)) {
      *(unsigned int *)(g_btlPartnerAttack + 8) = 4;
    }
    else {
      btlAiBuildTurnOrder(temp_v7);
      *(unsigned int *)(g_btlPartnerAttack + 8) = 1;
      btlQueueDuplicateSuppressedAction(0,0);
      FUN_004feecc(1,0);
      temp_v6 = 0;
      do {
        temp_v15 = *(int *)(temp_v7 + 0x1ffc) + temp_v6 * 0x408;
        if (temp_v15 != -0x164) {
          *(unsigned short *)(temp_v15 + 0x332) = 0;
          *(unsigned short *)(temp_v15 + 0x334) = 0;
          *(unsigned short *)(temp_v15 + 0x336) = 0;
          *(unsigned short *)(temp_v15 + 0x338) = 0;
        }
        temp_v6 = temp_v6 + 1;
      } while (temp_v6 < 0x6d);
      countersAddSaturating(0xf,1);
    }
    break;
  case 0x10:
    *(unsigned int *)(temp_v7 + 0xa8) = 0;
    temp_v9 = DAT_00573ab4 | *(unsigned int *)(temp_v7 + 0x45a4);
    *(unsigned int *)(temp_v7 + 0x45a0) = DAT_00573ab0 | *(unsigned int *)(temp_v7 + 0x45a0);
    *(unsigned int *)(temp_v7 + 0x45a4) = temp_v9;
    *(unsigned int *)(temp_v7 + 0x8c) = 0xc;
    FUN_004abba8(g_btlUiBlock,0);
    break;
  case 0x11:
    btlStageResetAndClearCameraFlag(g_btlAux);
    temp_v6 = temp_v7;
    btlFindFirstEntryMatchingCategoryAndRequiredMask();
    temp_v11 = saveSlotFindSelected();
    btlUnitStateInitFromRecord(temp_v7,temp_v6 + 0x164,temp_v11,0);
    *(unsigned int *)(temp_v6 + 0x400) = temp_v11;
    break;
  case 0x13:
    temp_v9 = (*(unsigned int *)(temp_v7 + 0x45a4) & ~DAT_00573ab4) | DAT_005739f4;
    *(unsigned int *)(temp_v7 + 0x45a0) = (*(unsigned int *)(temp_v7 + 0x45a0) & ~DAT_00573ab0) | DAT_005739f0;
    *(unsigned int *)(temp_v7 + 0x45a4) = temp_v9;
    FUN_003e49e8();
    if (g_btlAux != 0) {
      state339CFinish();
    }
    *(unsigned int *)(g_btlCamera + 0x64c) = *(unsigned int *)(g_btlCamera + 0x64c) & 0xffffbfff;
    btlStageResetAndClearCameraFlag(g_btlAux);
    *(unsigned int *)(g_btlPartnerAttack + 8) = 8;
    *(unsigned char *)(temp_v7 + 0x4e4c) = 1;
    *(unsigned int *)(temp_v7 + 0x4d60) = 0;
    break;
  case 0x14:
    if (*(int *)(temp_v7 + 0xa8) == 8) {
      return;
    }
    puVar20 = (unsigned int *)btlUnitGet(g_btlScriptUnit);
    if ((*puVar20 & 0x10000) != 0) {
      if (*(short *)(temp_v7 + 0x2000) < 1) {
        return;
      }
    }
    else {
      temp_v10 = *(unsigned int *)puVar20[8];
      temp_v9 = ((unsigned int *)puVar20[8])[1];
      if ((temp_v9 & DAT_0057397c) == 0 && (temp_v10 & DAT_00573978) == 0) {
        return;
      }
      if ((temp_v9 & DAT_005739a4) != 0 || (temp_v10 & DAT_005739a0) != 0) {
        return;
      }
    }
    temp_v7 = isEntryUsable(g_btlEvent);
    if (temp_v7 != 0) {
      return;
    }
    temp_v7 = g_btlEvent;
    FUN_004d7a70(g_btlEvent,4,(int)*(short *)(puVar20[8] + 0x6e),0);
    if (temp_v7 == 0) {
      temp_v6 = g_btlEvent;
      FUN_004d7a70(g_btlEvent,10,(int)*(short *)(puVar20[8] + 0x6e),0);
      if (temp_v6 == 0) {
        return;
      }
    }
    FUN_004d7fe4(g_btlEvent);
    break;
  case 0x15:
    btlQueueHelpMessage(0,0,0,0x3a,0);
    saveSlotFindSelected();
    unitRecordResetCurrentValues();
    temp_v6 = saveSlotFindSelected();
    if (temp_v6 != 0) {
      btlUnitStateInitFromRecord(temp_v7,temp_v23,temp_v6,0);
      FUN_004ca63c(temp_v7,temp_v23,2,0x36,0);
    }
    temp_v9 = DAT_00573af4 | *(unsigned int *)(temp_v7 + 0x45a4);
    *(unsigned int *)(temp_v7 + 0x45a0) = DAT_00573af0 | *(unsigned int *)(temp_v7 + 0x45a0);
    *(unsigned int *)(temp_v7 + 0x45a4) = temp_v9;
    break;
  case 0x16:
    piVar17 = (int *)(temp_v7 + 0x1ffc);
    temp_v6 = 0;
    do {
      temp_v15 = temp_v6 + 1;
      puVar20 = (unsigned int *)(*piVar17 + temp_v6 * 0x408);
      *puVar20 = *puVar20 & ~temp_v9;
      puVar20[1] = puVar20[1] & ~temp_v10;
      temp_v6 = temp_v15;
    } while (temp_v15 < 0x6d);
    if ((*(int *)(temp_v7 + 0xa8) == 0) && (*(short *)(temp_v7 + 0x2002) == 0)) {
      if ((*(unsigned int *)(temp_v7 + 0x45a0) & DAT_00573a48) == 0 &&
          (*(unsigned int *)(temp_v7 + 0x45a4) & DAT_00573a4c) == 0) {
        temp_v11 = 1;
      }
      else {
        temp_v11 = 5;
      }
      *(unsigned int *)(temp_v7 + 0xa8) = temp_v11;
    }
    puVar20 = (unsigned int *)*piVar17;
    temp_v18 = 1;
    if ((((puVar20[1] & DAT_0057397c) == 0 && (*puVar20 & DAT_00573978) == 0) ||
        ((DAT_005739a0 & *puVar20) != 0 || (DAT_005739a4 & puVar20[1]) != 0)) ||
       ((int)puVar20[0x96] < 1)) {
      if ((((((puVar20[0x103] & DAT_0057397c) != 0 || (puVar20[0x102] & DAT_00573978) != 0) &&
            ((puVar20[0x103] & DAT_005739a4) == 0 && (puVar20[0x102] & DAT_005739a0) == 0)) &&
           (0 < (int)puVar20[0x198])) ||
          ((((puVar20[0x205] & DAT_0057397c) != 0 || (puVar20[0x204] & DAT_00573978) != 0 &&
            ((puVar20[0x205] & DAT_005739a4) == 0 && (puVar20[0x204] & DAT_005739a0) == 0)) &&
           (0 < (int)puVar20[0x29a])))) ||
         ((((DAT_00573978 & puVar20[0x306]) != 0 || (DAT_0057397c & puVar20[0x307]) != 0 &&
           ((puVar20[0x307] & DAT_005739a4) == 0 && (puVar20[0x306] & DAT_005739a0) == 0)) &&
          (0 < (int)puVar20[0x39c])))) {
        temp_v18 = 0;
      }
    }
    else {
      temp_v18 = 0;
    }
    temp_v6 = gameDataBlocksGetTableFlag();
    if (((temp_v6 == 4) || (temp_v6 = gameDataFlagTestBit(0x80), temp_v6 != 0)) &&
       ((*(unsigned int *)(temp_v7 + 0x45a0) & DAT_00573ae8) == 0 &&
        (DAT_00573aec & *(unsigned int *)(temp_v7 + 0x45a4)) == 0)) {
      temp_v10 = *(unsigned int *)*piVar17;
      temp_v9 = ((unsigned int *)*piVar17)[1];
      if ((DAT_00573978 & temp_v10) == 0 && (DAT_0057397c & temp_v9) == 0) {
        temp_v18 = 1;
      }
      if ((temp_v9 & DAT_005739a4) == 0 && (temp_v10 & DAT_005739a0) == 0) goto LAB_002bbdec;
      *(unsigned int *)(temp_v7 + 0xa8) = 2;
    }
    else {
LAB_002bbdec:
      if (temp_v18) {
        *(unsigned int *)(temp_v7 + 0xa8) = 2;
      }
    }
    temp_v6 = temp_v7;
    btlHasFilteredCommand();
    if (temp_v6 == 0) {
      if (0 < *(int *)(temp_v7 + 0xe8)) {
        temp_v9 = temp_v7 + 0x4c00;
        temp_v18 = *(short *)(temp_v7 + 0x4c74) == 0;
        if (temp_v18) {
          temp_v9 = (unsigned int)*(unsigned short *)(temp_v7 + 0x4c76);
        }
        temp_v17 = temp_v18 && temp_v9 == 0;
        if (temp_v18 && temp_v9 == 0) {
          temp_v17 = *(int *)(temp_v7 + 0xe4) == 0;
        }
        if (((temp_v17) && (0 < *(short *)(temp_v7 + 0x2002))) &&
           (*(int *)(temp_v7 + 0xe8) - 1 <= (int)(unsigned int)*(unsigned char *)(temp_v7 + 0x45b9))) {
          *(unsigned int *)(temp_v7 + 0xa8) = 0xd;
        }
      }
      temp_v6 = *(int *)(temp_v7 + 0xa8);
      if (((temp_v6 == 1 || temp_v6 == 5) || temp_v6 == 10) && (*(char *)(temp_v7 + 0x45bc) != '\0')) {
        *(char *)(temp_v7 + 0x45bb) = *(char *)(temp_v7 + 0x45bb) + '\x01';
        *(unsigned int *)(temp_v7 + 0xa8) = 6;
      }
      temp_v9 = *(unsigned int *)(temp_v7 + 0x45a0);
      temp_v18 = (temp_v9 & DAT_00573ab0) == 0;
      temp_v17 = (*(unsigned int *)(temp_v7 + 0x45a4) & DAT_00573ab4) == 0;
      temp_v6 = 0;
      if (!temp_v18 || !temp_v17) {
        temp_v6 = *(int *)(temp_v7 + 0xa8);
      }
      if (!((temp_v18 && temp_v17) || temp_v6 == 0)) {
        temp_v10 = ~DAT_00573ab4;
        *(unsigned int *)(temp_v7 + 0x45a0) = temp_v9 & ~DAT_00573ab0;
        *(unsigned int *)(temp_v7 + 0x45a4) = *(unsigned int *)(temp_v7 + 0x45a4) & temp_v10;
        FUN_003e49e8();
        if (g_btlAux != 0) {
          state339CFinish();
        }
        *(unsigned int *)(g_btlCamera + 0x64c) = *(unsigned int *)(g_btlCamera + 0x64c) & 0xffffbfff;
        btlStageResetAndClearCameraFlag(g_btlAux);
        temp_v7 = NaviMain_GetPosX();
        if (temp_v7 < 0) {
          dialogClose(1);
        }
      }
      else if ((*(int *)(temp_v7 + 0x4d60) != 0) &&
              ((-1 < *(int *)(temp_v7 + 0xec) ||
               ((-1 < *(int *)(temp_v7 + 0xf0) && (*(int *)(temp_v7 + 0xa8) == 0)))))) {
        FUN_004fed5c(0);
        *(int *)(temp_v7 + 0x4d60) = 0;
      }
    }
    break;
  case 0x17:
    btlTurnEnd(temp_v7);
    break;
  case 0x19:
    puVar20 = (unsigned int *)(temp_v7 + 0x45a0);
    temp_v18 = (*(unsigned int *)(temp_v7 + 0x45a4) & DAT_00573aec) == 0 && (*puVar20 & DAT_00573ae8) == 0;
    if (!temp_v18) {
      btlMainLeaveFixedParty();
      temp_v9 = ~DAT_00573afc;
      *puVar20 = *puVar20 & ~DAT_00573af8;
      *(unsigned int *)(temp_v7 + 0x45a4) = *(unsigned int *)(temp_v7 + 0x45a4) & temp_v9;
    }
    else {
      btlMainEnterFixedParty(temp_v7);
    }
    FUN_004aa854(g_btlUiBlock,temp_v18);
    break;
  case 0x1b:
    switch(*(unsigned int *)(temp_v7 + 0xa8)) {
    case 0:
    case 2:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
      break;
    default:
      temp_v7 = isEntryUsable(g_btlEvent);
      if ((temp_v7 == 0) &&
         (temp_v7 = g_btlEvent, FUN_004d7a70(g_btlEvent,8,0xffffffff,0), temp_v7 != 0)) {
        FUN_004d7fe4(g_btlEvent);
      }
      break;
    case 3:
      temp_v6 = gameGetOptions();
      temp_v9 = (unsigned int)*(unsigned short *)(temp_v6 + 0x62);
      if ((temp_v9 != 0) && (temp_v10 = temp_v9, nkmBaseGetRecord(), temp_v10 != 0)) {
        sysMemClear(temp_v22,0x68);
        dataTable01GetRecordWithAocOverride(temp_v9);
        libc_strcpy(temp_v22,temp_v9);
        scrSetStringSlot(0xd,temp_v22);
        messageSetScriptDisplayMode();
        messageForwardDefaultMode(*(unsigned int *)(temp_v7 + 0x2268),0,0,6,0);
        temp_v9 = DAT_00573a5c | *(unsigned int *)(temp_v7 + 0x45a4);
        *(unsigned int *)(temp_v7 + 0x45a0) = *(unsigned int *)(temp_v7 + 0x45a0) | DAT_00573a58;
        *(unsigned int *)(temp_v7 + 0x45a4) = temp_v9;
        buttonHelpSetPreset(0x92);
      }
    }
    break;
  case 0x1c:
    if ((*(unsigned int *)(temp_v7 + 0x110) & 2) == 0) {
      soundChannelStopAll(0xf);
    }
    btlCameraReleaseTransientResources(g_btlAux,temp_v7);
    temp_v9 = ~DAT_00573a08;
    temp_v10 = ~DAT_00573a18;
    *(unsigned int *)(temp_v7 + 0x45a4) = *(unsigned int *)(temp_v7 + 0x45a4) & ~DAT_00573a0c & ~DAT_00573a1c;
    *(unsigned int *)(temp_v7 + 0x45a0) = *(unsigned int *)(temp_v7 + 0x45a0) & temp_v9 & temp_v10;
    btlHelpFreeEntries();
    temp_v6 = dialogIsActive();
    if (temp_v6 != 0) {
      dialogClose(1);
    }
    temp_v6 = jobIsValid(*(unsigned int *)(temp_v7 + 0x44));
    if (temp_v6 != 0) {
      jobStop(*(unsigned int *)(temp_v7 + 0x44),0);
    }
    FUN_0031cd00(temp_v7);
    break;
  case 0x1d:
    temp_v6 = 0;
    do {
      puVar20 = (unsigned int *)(*(int *)(temp_v7 + 0x1ffc) + temp_v6 * 0x408);
      if (((DAT_00573978 & *puVar20) != 0 || (DAT_0057397c & puVar20[1]) != 0) &&
         ((puVar20[1] & DAT_005739a4) == 0 && (*puVar20 & DAT_005739a0) == 0)) {
        if (puVar20[0xfe] != 0) {
          temp_v5 = *(short *)(puVar20[0xfe] + 0x1c);
          puVar20[0x97] = (int)temp_v5;
          temp_v0 = *(short *)(puVar20[0xfe] + 0x2a);
          if ((int)temp_v0 <= (int)temp_v5) {
            temp_v5 = temp_v0;
          }
          *(short *)(puVar20[0xfe] + 0x2a) = temp_v5;
        }
        else if (puVar20[0xff] != 0) {
          temp_v9 = recordGetScaledMaximum();
          puVar20[0x97] = temp_v9;
          temp_v10 = (unsigned int)*(short *)(puVar20[0xff] + 0x2a);
          if ((int)temp_v10 <= (int)temp_v9) {
            temp_v9 = temp_v10;
          }
          *(short *)(puVar20[0xff] + 0x2a) = (short)temp_v9;
        }
      }
      temp_v6 = temp_v6 + 1;
    } while (temp_v6 < 0x6d);
    puVar20 = (unsigned int *)(temp_v7 + 0x45a0);
    if ((DAT_00573a54 & *(unsigned int *)(temp_v7 + 0x45a4)) == 0 && (*puVar20 & DAT_00573a50) == 0) {
      FUN_003f135c(temp_v7);
    }
    if ((DAT_00573ae8 & *puVar20) != 0 || (*(unsigned int *)(temp_v7 + 0x45a4) & DAT_00573aec) != 0) {
      btlMainLeaveFixedParty(temp_v7);
    }
    temp_v6 = 0;
    do {
      temp_v15 = temp_v7 + temp_v6 * 4;
      psVar22 = (short *)(temp_v15 + 0x455c);
      if ((0 < *psVar22) && (*(short *)(temp_v15 + 0x455e) != 0)) {
        temp_v8 = gameDataGetEntryFlags(*psVar22);
        FUN_0031f138(*psVar22,(unsigned int)*(unsigned short *)(temp_v15 + 0x455e) + temp_v8);
        FUN_0041817c(*psVar22,*(unsigned short *)(temp_v15 + 0x455e));
        FUN_002854d8(*psVar22,1);
      }
      temp_v6 = temp_v6 + 1;
    } while (temp_v6 < 0x10);
    temp_v9 = *(unsigned int *)(temp_v7 + 0x45a8);
    temp_v10 = *(unsigned int *)(temp_v7 + 0x45ac);
    if ((DAT_00573b50 & temp_v9) != 0 || (DAT_00573b54 & temp_v10) != 0) {
      *(unsigned int *)(temp_v7 + 0x1e4) = 0;
      *(unsigned int *)(temp_v7 + 0x1e8) = 0;
      *(unsigned int *)(temp_v7 + 0x1f0) = 0;
      *(unsigned int *)(temp_v7 + 500) = 0;
    }
    if ((DAT_00573b60 & temp_v9) != 0 || (DAT_00573b64 & temp_v10) != 0) {
      *(unsigned char *)(temp_v7 + 0x1ec) = 1;
    }
    if ((temp_v10 & DAT_00573b6c) != 0 || (DAT_00573b68 & temp_v9) != 0) {
      *(unsigned short *)(temp_v7 + 0x1ee) = 1;
    }
    *(unsigned int *)(temp_v7 + 500) = *(unsigned int *)(temp_v7 + 0x2368);
    *(int *)(temp_v7 + 0x1e0) = *(int *)(temp_v7 + 0x1e0) + *(int *)(temp_v7 + 0x23a0);
    temp_v6 = *(int *)(temp_v7 + 0x239c);
    do {
      temp_v15 = temp_v7 + temp_v6 * 4;
      if (*(int *)(temp_v15 + 0x236c) != 0) {
        temp_v18 = 1;
        temp_v8 = 0;
        do {
          temp_v12 = temp_v7 + temp_v8 * 4;
          temp_v16 = *(int *)(temp_v12 + 0x1b0);
          if (temp_v16 != 0) {
            unaff_r10 = *(int *)(temp_v15 + 0x236c);
          }
          if (temp_v16 == 0 || temp_v16 == unaff_r10) {
            *(unsigned int *)(temp_v12 + 0x1b0) = *(unsigned int *)(temp_v15 + 0x236c);
            unaff_r10 = *(int *)(temp_v15 + 0x2384);
            temp_v18 = 0;
            *(int *)(temp_v12 + 0x1c8) = *(int *)(temp_v12 + 0x1c8) + unaff_r10;
            *(unsigned int *)(temp_v15 + 0x236c) = 0;
            *(unsigned int *)(temp_v15 + 0x2384) = 0;
          }
          temp_v8 = temp_v8 + 1;
        } while (temp_v8 < 6);
        if (temp_v18) break;
      }
      temp_v6 = temp_v6 - 1;
      if (temp_v6 < 0) {
        temp_v6 = 5;
      }
    } while (*(int *)(temp_v7 + 0x239c) != temp_v6);
    temp_v9 = ~DAT_00573a08;
    temp_v10 = ~DAT_00573a18;
    *(unsigned int *)(temp_v7 + 0x45a4) = *(unsigned int *)(temp_v7 + 0x45a4) & ~DAT_00573a0c & ~DAT_00573a1c;
    *puVar20 = *puVar20 & temp_v9 & temp_v10;
    btlHelpFreeEntries();
    if ((*(unsigned int *)(temp_v7 + 0x45a4) & DAT_00573a54) == 0 && (*puVar20 & DAT_00573a50) == 0) {
      switch(*(unsigned int *)(temp_v7 + 0xa8)) {
      case 1:
      case 3:
      case 4:
      case 5:
      case 10:
      case 0xb:
        if ((*(unsigned int *)(temp_v7 + 0x10c) & 0x800000) == 0) {
          btlHelpFreeEntries();
          btlResultTaskStart(temp_v7);
          mapDepartPrepare();
        }
      }
    }
    break;
  case 0x1e:
    switch(*(unsigned char *)(temp_v7 + 0x123)) {
    case 1:
      if (*(int *)(temp_v7 + 0xa8) == 1) {
        piVar17 = (int *)(temp_v7 + 0x4d50);
        if (*piVar17 != 0) {
          asdMemFree();
          *piVar17 = 0;
        }
        if (*(int *)(temp_v7 + 0x4d54) != 0) {
          scrScriptProcessDestroy();
          *(int *)(temp_v7 + 0x4d54) = 0;
        }
        piVar12 = (int *)(temp_v7 + 0x4d58);
        *piVar12 = 0;
        asdLoadFileAsyncSimple("battle/Common/btlfade.bf",piVar17,0);
        *piVar12 = *piVar12 + 1;
        return;
      }
      break;
    case 2:
      slotSetRequest(0,10,0xffffffff);
      slotSetRequest(1,10,0xffffffff);
      return;
    case 3:
      return;
    case 4:
      if (*(int *)(temp_v7 + 0xa8) != 2) {
        return;
      }
    }
    slotSetRequest(0,10,0xff);
    slotSetRequest(1,10,0xff);
    break;
  case 0x1f:
    temp_v6 = jobIsValid(*(unsigned int *)(temp_v7 + *(int *)(temp_v7 + 0xa4) * 4 + 0xc));
    if (temp_v6 != 0) {
      jobStop(*(unsigned int *)(temp_v7 + *(int *)(temp_v7 + 0xa4) * 4 + 0xc),0);
    }
    *(unsigned int *)(temp_v7 + 0xa4) = 0;
    puVar8 = (unsigned int *)btlUnitGet(g_btlScriptUnit);
    *puVar8 = 0;
    FUN_002919b4(temp_v7,1);
    break;
  case 0x20:
    temp_v6 = jobIsValid(*(unsigned int *)(temp_v7 + *(int *)(temp_v7 + 0xa4) * 4 + 0xc));
    if (temp_v6 != 0) {
      jobStop(*(unsigned int *)(temp_v7 + *(int *)(temp_v7 + 0xa4) * 4 + 0xc),0);
    }
    *(unsigned int *)(temp_v7 + 0xa4) = 0;
    puVar8 = (unsigned int *)btlUnitGet(g_btlScriptUnit);
    *puVar8 = 0;
    btlEditorCreate(temp_v7);
  }
  return;
}

} /* extern "C" */
