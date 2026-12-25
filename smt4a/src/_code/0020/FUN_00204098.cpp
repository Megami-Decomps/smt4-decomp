/* NON_MATCHING: romwright 0.5.0 decompilation of `FUN_00204098` (_code @ 0x204098, 0x459c bytes) from smt4a.cxi.
 * build.py compiles it with the retail compiler and objdiff compares it with the retail bytes: remove this marker once it matches. */
#include <stdio.h>
#include "romwright_types.h"
#include "gamedata/GameFlags.h"
#include "shard/W6_W6Match3_UnitStatusRequest.h"
#include "mapnavi/naviMain.h"
#include "event/2dEvent/SmokeFade.h"
#include "AsdSDK/Source/Gfx/AsdTexManager/AsdTMTexTable.h"

extern "C" {

int FUN_0015f490(...);
int dataTable25FindById(...);
int buttonHelpTransitionPresetFlags(...);
int gameSavedFlagSet(...);
int statusCommitSelectedSkills(...);
int FUN_0026cbb8(...);
int compendiumRegisterPartyDemon(...);
void statusReplaceSkills(const u16 *skills, u8 count);
int statusDownOpenList(...);
int statusDownEnterState3(void);
int buttonHelpSetTextVisible(...);
int stateHolderEnterState7(void);
int statusDownEnterState11(...);
int FUN_003b0744(void);
int statusDownSelectListIndex(...);
int engineGetFloatTableValue(...);
int skillRollRandomMutatedSkill(...);
int skillChooseRandomFlaggedSlot(void);
int VectorFloatToUnsigned(double, int);
int VectorUnsignedToFloat(...);

int buttonHelpSetPreset(...);
int buttonHelpSetText(...);
int statusPanelClose(void);
int scrScriptProcessStartEntry(...);
int saveMarkIdListSeen(...);
int statusDownRestartTransition(void);
int FUN_002f5064(...);
int btlTalkBustUpSetDemonTexture(...);
int FUN_0034a968(void);
int entryTableResetAndInit(...);
int btlTalkBustUpSetUnk2F4(...);
int FUN_00371e54(...);
int FUN_00371ef4(void);
int statusDownEnterStateSeven(void);
int FUN_003a62e8(...);
int roundObjFinish(...);
int unitRecomputeDerivedStats(...);
int getUnlockedSlotCount(...);
int partyRecordSetEquippedItemClampRank(...);

int dataTable01GetRecordWithAocOverride(...);
int nkmBaseGetRecord(void);
int asdLoadFileSyncDefault(void);
int gridNavigationConfigure(...);
int unitStatusResetSpriteState(void);
int scrScriptProcessCreate(...);
int statusPanelSetOpen(...);
int gameGlobalsSetOverlayActive(...);
int gameGlobalsSetSceneState(...);
int resultStatAllocationStep(...);
int btlTalkBustUpCreate(void);
int libc_strcpy(...);
int scrSetStringSlot(...);
int FUN_00333dc8(...);
int statusDisplayBindUnitRecord(...);
int gameGlobalsSetMenuOpenFlag(...);
int objBInitBlock19D0(...);
int FUN_0033449c(...);
int gameGlobalsQueueValues(...);
int FUN_00372100(...);
int FUN_0037e12c(...);
int soundChannelStopAll(...);

int qsort(...);
int eventQueueAddUniqueIfValid(...);
int uiSpriteSetKeyframe(...);
int dialogClose(...);
int resultMarkUnitSlot(...);
int scrRunOpcodesStub(...);
int entrySlotStoreRecordValue(...);
int obj04Finish(void);
int FUN_0035ac58(...);
int FUN_0037c6ac(...);
int messageDismissNumericBanner(...);
int statusBustUpPortraitRelease(...);
int FUN_003f2fb0(...);
int FUN_003f3048(...);
int flagValueAdd(...);
int partyAddMoneyClamped(...);
int bitsAt60Test(...);
int unitCollectSkillsLearnedWithin(...);
int FUN_004cd4b8(...);

int uiSpriteSlideFromSide(...);
int eventQueueAddUnique(...);
int uiSpriteSelectAnim(...);
int uiSpriteSetImageKeyframe(...);
int gameGetUnlockedCountLimit(void);
int uiUpdateChainedSpriteRows(...);
int resultExpPayoutStep(...);
int mapDepartAdvanceState(void);
int gameSaveGetPoints(...); // declcheck: local (the shared declaration does not compile here or changes this unit)
int sysMemClear(...);
int panelSetMode3(...);
int FUN_00340a94(...);
int uiStoreTextureEntryCenter(...);
int sysPlayVoice(...);
int soundApplyValueOrStop(...);
int itemResetOverLimitStates(...);
int playerAdvanceLevelsAndRecover(...);
int levelGetExpRequirement(...);
int FUN_004ccc7c(...);
int FUN_004cd238(...);
int __aeabi_memcpy4(...);

int padQueryLogicalKey(...);
int saveSlotFindSelected(void);
int uiSpriteAdvanceAnimation(...);
int gameGetPlayerData(void);
int pairSetFirstResetSecond(...);
int pairSetHalves(...);
int gameGetSlotRecord(...);
int gameGetSlotTable(void);
int resultSetMode(...);
int resultExpGaugesRefresh(...);
int uiQuestClose(void);
int FUN_00358e94(...);
int panelSetTarget(unsigned int, int);
int messageBannerInitCounter(int, int);
int FUN_003982f4(void);
int lmapMainCallIfActive2(void);
int soundChannelRequestIfEnabled(...);
int actorIsActive(void);
int partyGetSlotPreferredFirst(...);
int __aeabi_idivmod(...);

/* stack frame of void: 17 slot(s), 66 byte(s) */
typedef struct {
    unsigned int sp68; /* 0x68: local_68 */
    unsigned int sp70; /* 0x70: local_70 */
    unsigned int sp74; /* 0x74: local_74 */
    unsigned int sp78; /* 0x78: local_78 */
    unsigned int sp7C; /* 0x7c: local_7c */
    unsigned int sp80; /* 0x80: local_80 */
    unsigned int sp84; /* 0x84: local_84 */
    unsigned int sp88; /* 0x88: local_88 */
    unsigned int sp8C; /* 0x8c: local_8c */
    unsigned int sp90; /* 0x90: local_90 */
    unsigned int sp94; /* 0x94: local_94 */
    unsigned int sp98; /* 0x98: local_98 */
    unsigned int sp9C; /* 0x9c: local_9c */
    unsigned short spA0; /* 0xa0: local_a0 */
    unsigned int spA4; /* 0xa4: local_a4 */
    unsigned int spAC; /* 0xac: local_ac */
    unsigned int spB0; /* 0xb0: local_b0 */
} void_stack;

extern int FUN_002f8ba4(...); /* 0x2f8ba4 */
extern signed char g_engineCleanupOwner; /* 0x588c40 */
extern signed char DAT_00588c41; /* 0x588c41 */
extern int DAT_00588c44; /* 0x588c44 */

#ifndef ROMWRIGHT_PIECE_2_2_DEFINED
#define ROMWRIGHT_PIECE_2_2_DEFINED
#define romwright_piece_2_2(upper, lower) ((unsigned int)(((unsigned int)(unsigned short)(upper) << 16) | (unsigned short)(lower)))
#endif
/* Unsupported intrinsic, declaration required: VectorUnsignedToFloat (CALLOTHER). */
/* Unsupported intrinsic, declaration required: VectorFloatToUnsigned (CALLOTHER). */
#ifndef ROMWRIGHT_PIECE_4_4_DEFINED
#define ROMWRIGHT_PIECE_4_4_DEFINED
#define romwright_piece_4_4(upper, lower) ((unsigned long long)(((unsigned long long)(unsigned int)(upper) << 32) | (unsigned int)(lower)))
#endif
/* Supplied declaration required: qsort. */
extern unsigned int demonGetRaceLabel(unsigned short, unsigned int);
/* Supplied declaration required: padQueryLogicalKey. */
/* Supplied declaration required: saveSlotFindSelected. */
/* Supplied declaration required: FUN_0015f490. */
/* Supplied declaration required: uiSpriteAdvanceAnimation. */
/* Supplied declaration required: eventQueueAddUniqueIfValid. */
/* Supplied declaration required: dataTable25FindById. */
/* Supplied declaration required: uiSpriteSlideFromSide. */
/* Supplied declaration required: buttonHelpSetPreset. */
/* Supplied declaration required: buttonHelpTransitionPresetFlags. */
/* Supplied declaration required: eventQueueAddUnique. */
/* Supplied declaration required: dataTable01GetRecordWithAocOverride. */
/* Supplied declaration required: gameGetPlayerData. */
/* Supplied declaration required: asdTMTexTableEntryAt. */
/* Supplied declaration required: nkmBaseGetRecord. */
/* Supplied declaration required: uiSpriteSelectAnim. */
/* Supplied declaration required: uiSpriteSetKeyframe. */
/* Supplied declaration required: pairSetFirstResetSecond. */
/* Supplied declaration required: uiSpriteSetImageKeyframe. */
/* Supplied declaration required: pairSetHalves. */
extern int partySlotIsOccupied(void);
extern unsigned int dataTableGet(unsigned int, unsigned int);
extern int gameFlagIsSet(unsigned int);
extern unsigned int dataTableGetCount(unsigned int);
extern char *dataTableGetEntries(void);
/* Supplied declaration required: buttonHelpSetText. */
/* Supplied declaration required: gameGetSlotRecord. */
/* Supplied declaration required: gameGetSlotTable. */
extern float __aeabi_ul2f(int, unsigned int);
/* Supplied declaration required: asdLoadFileSyncDefault. */
/* Supplied declaration required: gameGetUnlockedCountLimit. */
/* Supplied declaration required: gridNavigationConfigure. */
/* Supplied declaration required: dialogClose. */
/* Supplied declaration required: resultSetMode. */
/* Supplied declaration required: unitStatusResetSpriteState. */
/* Supplied declaration required: uiUpdateChainedSpriteRows. */
/* Supplied declaration required: resultMarkUnitSlot. */
/* Supplied declaration required: scrRunOpcodesStub. */
extern int FUN_0022e750(void);
/* Supplied declaration required: statusPanelClose. */
/* Supplied declaration required: gameSavedFlagSet. */
/* Supplied declaration required: resultExpPayoutStep. */
/* Supplied declaration required: resultExpGaugesRefresh. */
extern int *FUN_0025e684(int);
extern int dialogIsActive(void);
extern int messageMainIsIdle(void);
/* Supplied declaration required: statusCommitSelectedSkills. */
/* Supplied declaration required: FUN_0026cbb8. */
/* Supplied declaration required: scrScriptProcessCreate. */
/* Supplied declaration required: scrScriptProcessStartEntry. */
/* Supplied declaration required: entrySlotStoreRecordValue. */
/* Supplied declaration required: mapDepartAdvanceState. */
extern int messageGetChoiceResult(void);
/* Supplied declaration required: compendiumRegisterPartyDemon. */
/* Supplied declaration required: saveMarkIdListSeen. */
/* Supplied declaration required: statusDownRestartTransition. */
/* Supplied declaration required: statusPanelSetOpen. */
/* Supplied declaration required: gameGlobalsSetOverlayActive. */
/* Supplied declaration required: gameGlobalsSetSceneState. */
extern int FUN_002c8748(void);
/* Supplied declaration required: resultStatAllocationStep. */
/* Supplied declaration required: btlTalkBustUpCreate. */
/* Supplied declaration required: libc_strcpy. */
/* Supplied declaration required: gameSaveGetPoints. */
/* Supplied declaration required: sysMemClear. */
extern int FUN_002effbc(void);
/* Supplied declaration required: statusReplaceSkills. */
/* Supplied declaration required: FUN_002f5064. */
extern long long __aeabi_uldivmod(int, unsigned int, unsigned int, unsigned int);
/* Supplied declaration required: scrSetStringSlot. */
/* Supplied declaration required: panelSetMode3. */
extern int btlTalkBustUpGetValue(void);
/* Supplied declaration required: FUN_00333dc8. */
/* Supplied declaration required: statusDisplayBindUnitRecord. */
/* Supplied declaration required: gameGlobalsSetMenuOpenFlag. */
/* Supplied declaration required: objBInitBlock19D0. */
/* Supplied declaration required: FUN_0033449c. */
/* Supplied declaration required: btlTalkBustUpSetDemonTexture. */
/* Supplied declaration required: FUN_00340a94. */
/* Supplied declaration required: obj04Finish. */
/* Supplied declaration required: FUN_0034a968. */
/* Supplied declaration required: uiQuestClose. */
/* Supplied declaration required: FUN_00358e94. */
extern int asdSoundIsBankHandleLoaded(unsigned int);
/* Supplied declaration required: entryTableResetAndInit. */
/* Supplied declaration required: FUN_0035ac58. */
extern int btlTalkBustupMatchesEntry(unsigned short);
/* Supplied declaration required: btlTalkBustUpSetUnk2F4. */
extern int stateHolderCountMinus1(void);
extern int stateHolderStateIsNot4(void);
extern int statusDownGetState(void);
/* Supplied declaration required: FUN_00371e54. */
/* Supplied declaration required: FUN_00371ef4. */
/* Supplied declaration required: gameGlobalsQueueValues. */
/* Supplied declaration required: FUN_00372100. */
/* Supplied declaration required: FUN_0037c6ac. */
/* Supplied declaration required: panelSetTarget. */
/* Supplied declaration required: messageBannerInitCounter. */
extern unsigned int dataTable0aSub0GetValueById(unsigned short);
extern int stateHolderStateIs8Or10(void);
extern int statusCursorIsAtLast(void);
/* Supplied declaration required: statusDownOpenList. */
/* Supplied declaration required: statusDownEnterState3. */
/* Supplied declaration required: FUN_0037e12c. */
/* Supplied declaration required: uiStoreTextureEntryCenter. */
/* Supplied declaration required: buttonHelpSetTextVisible. */
/* Supplied declaration required: messageDismissNumericBanner. */
/* Supplied declaration required: statusBustUpPortraitRelease. */
extern int aocDataBlockHasEntries(void);
/* Supplied declaration required: FUN_003982f4. */
/* Supplied declaration required: stateHolderEnterState7. */
extern int stateHolderStateIs0x12(void);
extern int stateHolderStateIs0xD(void);
/* Supplied declaration required: statusDownEnterState11. */
/* Supplied declaration required: statusDownEnterStateSeven. */
/* Supplied declaration required: lmapMainCallIfActive2. */
/* Supplied declaration required: FUN_003a62e8. */
extern int FUN_003a7b74(void);
/* Supplied declaration required: FUN_003b0744. */
extern int statusDownGetCursorPosition(void);
/* Supplied declaration required: statusDownSelectListIndex. */
/* Supplied declaration required: sysPlayVoice. */
/* Supplied declaration required: soundApplyValueOrStop. */
/* Supplied declaration required: roundObjFinish. */
/* Supplied declaration required: soundChannelRequestIfEnabled. */
/* Supplied declaration required: soundChannelStopAll. */
/* Supplied declaration required: engineGetFloatTableValue. */
/* Supplied declaration required: actorIsActive. */
extern int partySlotMatchesSelected(unsigned int);
/* Supplied declaration required: partyGetSlotPreferredFirst. */
/* Supplied declaration required: FUN_003f2fb0. */
/* Supplied declaration required: FUN_003f3048. */
extern unsigned int characterPickRandomEntryValue(int);
extern unsigned int btlGetDemonEvolutionStatus(int);
/* Supplied declaration required: skillRollRandomMutatedSkill. */
/* Supplied declaration required: skillChooseRandomFlaggedSlot. */
/* Supplied declaration required: flagValueAdd. */
/* Supplied declaration required: partyAddMoneyClamped. */
extern int scriptProcessCreateWhenReady(int);
/* Supplied declaration required: itemResetOverLimitStates. */
extern int recordContainsPairedId(unsigned int, unsigned int);
/* Supplied declaration required: unitRecomputeDerivedStats. */
/* Supplied declaration required: getUnlockedSlotCount. */
/* Supplied declaration required: bitsAt60Test. */
/* Supplied declaration required: partyRecordSetEquippedItemClampRank. */
/* Supplied declaration required: playerAdvanceLevelsAndRecover. */
extern int FUN_004cc8d8(unsigned short, unsigned short);
extern int FUN_004cc9dc(unsigned short, unsigned short, int);
/* Supplied declaration required: levelGetExpRequirement. */
/* Supplied declaration required: FUN_004ccc7c. */
/* Supplied declaration required: unitCollectSkillsLearnedWithin. */
/* Supplied declaration required: FUN_004cd238. */
/* Supplied declaration required: FUN_004cd4b8. */
/* Supplied declaration required: __aeabi_idivmod. */
/* Supplied declaration required: __aeabi_memcpy4. */


unsigned int FUN_00204098(void)

{
/* irregular: 55 unstructured edge(s); 9 goto(s); irregular input(s): in_fpscr; 131 native warning(s); review required */
  char temp_v0;
  short temp_v1;
  short temp_v2;
  short temp_v3;
  short temp_v4;
  long long temp_v5;
  int temp_v6;
  int temp_v7;
  int temp_v8;
  int temp_v9;
  int temp_v10;
  short *psVar12;
  unsigned int temp_v11;
  float temp_v12;
  char **ppcVar15;
  short *psVar16;
  unsigned int temp_v13;
  unsigned short temp_v14;
  unsigned short temp_v15;
  int temp_v16;
  int temp_v17;
  int temp_v18;
  unsigned int temp_v19;
  unsigned int temp_v20;
  unsigned int temp_v21;
  unsigned int temp_v22;
  short temp_v23;
  short temp_v24;
  unsigned int temp_v25;
  int *piVar25;
  char *pcVar26;
  unsigned int *puVar27;
  unsigned int temp_v26;
  unsigned int *puVar29;
  int temp_v27;
  short *psVar31;
  int temp_v28;
  unsigned int temp_v29;
  unsigned int temp_v30;
  unsigned int temp_v31;
  unsigned short *puVar36;
  unsigned char temp_v32;
  unsigned int in_fpscr;
  float temp_v33;
  float temp_v34;
  unsigned long long temp_v35;
  long long temp_v36;
  unsigned long long temp_v37;
  unsigned int temp_v38;
  short temp_v39 [2];
  int temp_v40;
  unsigned int temp_v41;
  unsigned int temp_v42;
  char *temp_v43;
  int temp_v44;
  int *temp_v45;
  int temp_v46;
  unsigned char *temp_v47;
  int temp_v48;
  char *temp_v49;
  unsigned char *temp_v50;
  unsigned int temp_v51;
  int temp_v52;
  
  temp_v6 = DAT_00588c44;
  if (DAT_00588c44 == 0) {
    return 0;
  }
  temp_v7 = scriptProcessCreateWhenReady(DAT_00588c44);
  if (temp_v7 == 0) {
    return 0;
  }
  temp_v34 = 1.0f;
  uiSpriteAdvanceAnimation(temp_v6 + 0x50c);
  uiSpriteAdvanceAnimation(temp_v6 + 0x598);
  *(unsigned char *)(temp_v6 + 0x7f51) = *(unsigned char *)(temp_v6 + 0x7f50);
  temp_v7 = 9;
  padQueryLogicalKey(9,0);
  temp_v16 = *(int *)(temp_v6 + 0x7f54) - 1;
  *(int *)(temp_v6 + 0x7f54) = temp_v16;
  if ((temp_v16 < 1) && (temp_v7 != 0)) {
    *(unsigned char *)(temp_v6 + 0x7f50) = 1;
  }
  else {
    *(unsigned char *)(temp_v6 + 0x7f50) = 0;
  }
  switch(*(unsigned int *)(temp_v6 + 0x4364)) {
  case 0:
    temp_v7 = FUN_002c8748();
    if (temp_v7 != 0) {
      FUN_003982f4();
      lmapMainCallIfActive2();
      uiQuestClose();
      resultSetMode(temp_v6,1);
    }
    break;
  case 1:
    temp_v7 = gameGetPlayerData();
    temp_v13 = *(unsigned int *)(temp_v7 + 0x30);
    *(unsigned int *)(temp_v6 + 0x7884) = temp_v13 >> 0x14;
    temp_v7 = 0;
    *(unsigned int *)(temp_v6 + 0x7880) = temp_v13 << 0xc;
    do {
      temp_v16 = gameGetSlotTable();
      temp_v16 = (int)*(char *)(temp_v16 + temp_v7 + 0x1c88);
      if (-1 < temp_v16) {
        temp_v27 = gameGetSlotRecord(temp_v16);
        if (temp_v27 != 0) {
          temp_v13 = *(unsigned int *)(temp_v27 + 0x30);
          temp_v16 = temp_v6 + temp_v16 * 0x28;
          *(unsigned int *)(temp_v16 + 0x78ac) = temp_v13 >> 0x14;
          *(unsigned int *)(temp_v16 + 0x78a8) = temp_v13 << 0xc;
        }
        else {
          temp_v16 = temp_v6 + temp_v16 * 0x28;
          *(unsigned int *)(temp_v16 + 0x78a8) = 0;
          *(unsigned int *)(temp_v16 + 0x78ac) = 0;
        }
      }
      temp_v7 = temp_v7 + 1;
    } while (temp_v7 < 0x18);
    temp_v13 = 0;
    do {
      temp_v26 = temp_v13 & 0xffff;
      partyGetSlotPreferredFirst();
      temp_v7 = temp_v13 + 0x19;
      if (temp_v7 >= 0x25) {
        temp_v7 = 0x24;
      }
      temp_v16 = partySlotIsOccupied();
      if (temp_v16 != 0) {
        temp_v29 = *(unsigned int *)(temp_v26 + 0x30) >> 0x14;
        temp_v16 = *(unsigned int *)(temp_v26 + 0x30) << 0xc;
      }
      else {
        temp_v16 = 0;
        temp_v29 = 0;
      }
      temp_v7 = temp_v6 + temp_v7 * 0x28;
      temp_v13 = temp_v13 + 1;
      *(int *)(temp_v7 + 0x7880) = temp_v16;
      *(unsigned int *)(temp_v7 + 0x7884) = temp_v29;
    } while ((int)temp_v13 < 0xc);
    temp_v7 = gameGetPlayerData();
    temp_v16 = 0;
    *(unsigned short *)(temp_v6 + 0x7890) = *(unsigned short *)(temp_v7 + 0x62);
    do {
      temp_v7 = gameGetSlotTable();
      temp_v7 = (int)*(char *)(temp_v7 + temp_v16 + 0x1c88);
      if ((-1 < temp_v7) && (temp_v27 = gameGetSlotRecord(temp_v7), temp_v27 != 0)) {
        *(unsigned short *)(temp_v6 + temp_v7 * 0x28 + 0x78b8) = *(unsigned short *)(temp_v27 + 100);
      }
      temp_v16 = temp_v16 + 1;
    } while (temp_v16 < 0x18);
    temp_v13 = 0;
    do {
      temp_v26 = temp_v13 & 0xffff;
      partyGetSlotPreferredFirst();
      temp_v7 = partySlotIsOccupied();
      if (temp_v7 != 0) {
        temp_v7 = temp_v13 + 0x19;
        if (temp_v7 >= 0x25) {
          temp_v7 = 0x24;
        }
        *(unsigned short *)(temp_v6 + temp_v7 * 0x28 + 0x7890) = *(unsigned short *)(temp_v26 + 100);
      }
      temp_v13 = temp_v13 + 1;
    } while ((int)temp_v13 < 0xc);
    resultExpGaugesRefresh(temp_v6);
    resultSetMode(temp_v6,2);
    messageBannerInitCounter(1,0);
    panelSetTarget(*(unsigned int *)(temp_v6 + 0x4428),1);
    temp_v16 = 0;
    temp_v7 = 0;
LAB_0020448c:
    do {
      temp_v13 = 1000000;
      temp_v9 = 0;
      temp_v8 = *(int *)(temp_v6 + temp_v7 * 0x28 + 0x7870);
      temp_v7 = 1;
      temp_v27 = temp_v8;
      if (temp_v8 >= 1000000) {
        temp_v8 = 999999;
        temp_v27 = 999999;
      }
      do {
        if (temp_v7 <= temp_v27) {
          temp_v9 = temp_v9 + 1;
        }
        temp_v7 = temp_v7 * 10;
      } while (temp_v7 < 1000000);
      temp_v7 = reinterpret_cast<int>(asdTMTexTableEntryAt(0x1d,0x2e));
      temp_v24 = *(short *)(temp_v7 + 8);
      temp_v7 = reinterpret_cast<int>(asdTMTexTableEntryAt(0x1d,0x28));
      temp_v23 = *(short *)(temp_v7 + 8);
      temp_v1 = **(short **)(temp_v7 + 0xc);
      temp_v9 = reinterpret_cast<int>(asdTMTexTableEntryAt(0x1d,temp_v9 + 0x27));
      temp_v10 = 0;
      temp_v46 = -(((((int)temp_v23 + (int)temp_v1) - (int)temp_v24) -
                   (((int)**(short **)(temp_v7 + 0xc) + (int)*(short *)(temp_v7 + 8)) -
                   (int)*(short *)(temp_v9 + 8))) / 2);
      temp_v40 = temp_v16 * 7;
      do {
        if ((int)temp_v13 <= temp_v27) {
          temp_v7 = temp_v40 - temp_v10;
          temp_v9 = __aeabi_idivmod(temp_v8,temp_v13);
          temp_v28 = temp_v6 + (temp_v7 + 0x26) * 0x8c;
          pairSetFirstResetSecond(temp_v28 + 0x20,temp_v9 + 0x80c);
          temp_v8 = temp_v8 - temp_v9 * temp_v13;
          temp_v7 = reinterpret_cast<int>(asdTMTexTableEntryAt(0x1d,temp_v16 + 0x30));
          pairSetHalves(temp_v28 + 0x20,(int)*(short *)(temp_v7 + 8),(int)*(short *)(temp_v7 + 10));
          temp_v7 = reinterpret_cast<int>(asdTMTexTableEntryAt(0x1d,0x2e - temp_v10));
          temp_v9 = __aeabi_idivmod(temp_v8,temp_v13);
          temp_v9 = reinterpret_cast<int>(asdTMTexTableEntryAt(7,temp_v9 + 0x80c));
          FUN_00358e94(temp_v28 + 0x20,
                       (int)(short)((*(short *)(temp_v7 + 8) + (short)temp_v46) -
                                   *(short *)(temp_v9 + 8)),
                       (int)(short)(*(short *)(temp_v7 + 10) - *(short *)(temp_v9 + 10)));
        }
        temp_v10 = temp_v10 + 1;
        temp_v13 = temp_v13 / 10;
      } while (temp_v13 != 0);
      do {
        temp_v16 = temp_v16 + 1;
        if (temp_v16 >= 4) {
          saveSlotFindSelected();
          temp_v7 = actorIsActive();
          if (temp_v7 != 0) {
            temp_v7 = 999999;
            temp_v27 = 0;
            temp_v16 = *(int *)(temp_v6 + 0x7c58);
            if (temp_v16 < 1000000) {
              temp_v8 = 1;
              temp_v7 = temp_v16;
              goto LAB_00204688;
            }
            temp_v8 = 1;
            temp_v16 = temp_v7;
            temp_v27 = temp_v27 + 1;
            while( 1 ) {
              temp_v13 = 1000000;
              temp_v8 = temp_v8 * 10;
              if (temp_v8 >= 1000000) break;
LAB_00204688:
              if (temp_v16 != 0) {
                temp_v27 = temp_v27 + 1;
              }
            }
            temp_v8 = reinterpret_cast<int>(asdTMTexTableEntryAt(0x1d,0x17e));
            temp_v24 = *(short *)(temp_v8 + 8);
            temp_v8 = reinterpret_cast<int>(asdTMTexTableEntryAt(0x1d,0x178));
            temp_v23 = *(short *)(temp_v8 + 8);
            temp_v1 = **(short **)(temp_v8 + 0xc);
            temp_v27 = reinterpret_cast<int>(asdTMTexTableEntryAt(0x1d,temp_v27 + 0x177));
            temp_v2 = *(short *)(temp_v8 + 8);
            temp_v3 = *(short *)(temp_v27 + 8);
            temp_v27 = 0;
            temp_v4 = **(short **)(temp_v8 + 0xc);
            do {
              if ((int)temp_v13 <= temp_v16) {
                temp_v43 = (char *)__aeabi_idivmod(temp_v7,temp_v13);
                temp_v10 = temp_v6 + (0x42 - temp_v27) * 0x8c;
                pairSetFirstResetSecond(temp_v10 + 0x20,(int)temp_v43 + 0x80c);
                temp_v7 = temp_v7 - (int)temp_v43 * temp_v13;
                temp_v8 = reinterpret_cast<int>(asdTMTexTableEntryAt(0x1d,0x17e - temp_v27));
                temp_v9 = __aeabi_idivmod(temp_v7,temp_v13);
                temp_v9 = reinterpret_cast<int>(asdTMTexTableEntryAt(7,temp_v9 + 0x80c));
                pairSetHalves(temp_v10 + 0x20,
                             (int)(short)((*(short *)(temp_v8 + 8) -
                                          (short)(((((int)temp_v23 + (int)temp_v1) - (int)temp_v24) -
                                                  (((int)temp_v4 + (int)temp_v2) - (int)temp_v3)) / 2)) -
                                         *(short *)(temp_v9 + 8)),
                             (int)(short)(*(short *)(temp_v8 + 10) - *(short *)(temp_v9 + 10)));
              }
              temp_v27 = temp_v27 + 1;
              temp_v13 = temp_v13 / 10;
            } while (temp_v13 != 0);
          }
          temp_v0 = *(char *)(temp_v6 + 0x4398);
          if (temp_v0 != '\0') {
            if ((temp_v0 != '\x01') && (temp_v0 == '\x02')) {
              soundChannelRequestIfEnabled(0x1000076,0,0x3c);
            }
          }
          else {
            temp_v11 = 0x1000076;
            soundChannelRequestIfEnabled(temp_v11,0,0x3c);
          }
          *(int *)(temp_v6 + 0x437c) = *(int *)(temp_v6 + 0x437c) + 1;
          return 0;
        }
        temp_v7 = 0;
        if (temp_v16 < 1) goto LAB_0020448c;
        temp_v7 = gameGetSlotTable();
      } while (*(char *)(temp_v7 + temp_v16 + 0x1c9f) < '\0');
      temp_v7 = gameGetSlotTable();
      temp_v7 = *(char *)(temp_v7 + temp_v16 + 0x1c9f) + 1;
    } while( 1 );
  case 2:
    FUN_00340a94(temp_v6 + 0x20,0);
    temp_v7 = 0;
    do {
      if (temp_v7 < *(int *)(temp_v6 + 0x437c)) {
        uiSpriteSlideFromSide(temp_v6 + temp_v7 * 0x8c + 0xac,0);
      }
      temp_v7 = temp_v7 + 1;
    } while (temp_v7 < 8);
    if ((((((*(char *)(temp_v6 + 0xaa) != '\0') && (*(char *)(temp_v6 + 0x136) != '\0')) &&
          (*(char *)(temp_v6 + 0x1c2) != '\0')) &&
         ((*(char *)(temp_v6 + 0x24e) != '\0' && (*(char *)(temp_v6 + 0x2da) != '\0')))) &&
        ((*(char *)(temp_v6 + 0x366) != '\0' &&
         ((*(char *)(temp_v6 + 0x3f2) != '\0' && (*(char *)(temp_v6 + 0x47e) != '\0')))))) &&
       (*(char *)(temp_v6 + 0x50a) != '\0')) {
      resultSetMode(temp_v6,3);
    }
    break;
  case 3:
    uiUpdateChainedSpriteRows(temp_v6);
    temp_v7 = 0;
    do {
      temp_v16 = 0;
      do {
        uiSpriteAdvanceAnimation(temp_v6 + (temp_v7 * 7 + temp_v16 + 0x20) * 0x8c + 0x20);
        temp_v16 = temp_v16 + 1;
      } while (temp_v16 < 7);
      temp_v7 = temp_v7 + 1;
    } while (temp_v7 < 5);
    if ((*(char *)(temp_v6 + 0x122a) != '\0') && (*(int *)(temp_v6 + 0x437c) >= 0x18)) {
      temp_v7 = 0;
      do {
        temp_v16 = 0;
        do {
          uiSpriteSetImageKeyframe(temp_v6 + (temp_v7 * 7 + temp_v16 + 0x20) * 0x8c + 0x20,2,0);
          temp_v16 = temp_v16 + 1;
        } while (temp_v16 < 7);
        temp_v7 = temp_v7 + 1;
      } while (temp_v7 < 5);
      panelSetMode3(*(unsigned int *)(temp_v6 + 0x4428),1);
      resultSetMode(temp_v6,4);
    }
    break;
  case 4:
    uiUpdateChainedSpriteRows(temp_v6);
    temp_v7 = 0;
    do {
      temp_v16 = 0;
      do {
        uiSpriteAdvanceAnimation(temp_v6 + (temp_v7 * 7 + temp_v16 + 0x20) * 0x8c + 0x20);
        temp_v16 = temp_v16 + 1;
      } while (temp_v16 < 7);
      temp_v7 = temp_v7 + 1;
    } while (temp_v7 < 5);
    if (*(char *)(temp_v6 + 0x122a) != '\0') {
      resultSetMode(temp_v6,5);
      *(unsigned int *)(temp_v6 + 0x7e44) = 0;
      *(unsigned char *)(temp_v6 + 0x7e48) = 0;
      *(unsigned char *)(temp_v6 + 0x7e49) = 0;
      if (*(char *)(temp_v6 + 0x4398) == '\0') {
        mapDepartAdvanceState();
      }
    }
    break;
  case 5:
    temp_v38 = uiUpdateChainedSpriteRows(temp_v6);
    temp_v45 = (int *)gameGetPlayerData();
    temp_v43 = (char *)(temp_v6 + 0x788f);
    temp_v46 = temp_v6 + 0x7800;
    *temp_v43 = '\0';
    if (*(char *)(temp_v6 + 0x788e) != '\0') {
      *(short *)(temp_v6 + 0x788c) = *(short *)(temp_v6 + 0x788c) + 1;
      uiSpriteAdvanceAnimation(temp_v6 + 0x24c4);
      temp_v7 = temp_v17;
      if (*(short *)(temp_v6 + 0x788c) >= 0x1f) {
        temp_v7 = 0x7e40;
        *(unsigned char *)(temp_v6 + 0x788e) = 0;
        *(unsigned int *)(temp_v6 + 0x7880) = 0;
        *(unsigned int *)(temp_v6 + 0x7884) = 0;
        *(unsigned short *)(temp_v6 + 0x788c) = 0;
        *(unsigned char *)(temp_v6 + 0x7e40) = 0;
      }
    }
    else {
      puVar29 = (unsigned int *)(temp_v6 + 0x7878);
      temp_v29 = *(unsigned int *)(temp_v6 + 0x7870);
      temp_v13 = *puVar29;
      temp_v26 = *(unsigned int *)(temp_v6 + 0x787c);
      temp_v5 = *(long long *)puVar29;
      temp_v7 = temp_v13 + temp_v29 * -0x1000;
      if (temp_v29 >> 0x14 < temp_v26 || temp_v26 - (temp_v29 >> 0x14) < (unsigned int)(temp_v29 * 0x1000 <= temp_v13))
      {
        *temp_v43 = '\x01';
      }
      else {
        temp_v36 = __aeabi_uldivmod(temp_v29 << 0xc,temp_v29 >> 0x14,0x2d,0);
        temp_v30 = (unsigned int)((unsigned long long)(temp_v36 + temp_v5) >> 0x20);
        if (temp_v29 >> 0x14 < temp_v30 ||
            temp_v30 - (temp_v29 >> 0x14) < (unsigned int)(temp_v29 << 0xc <= (unsigned int)(temp_v36 + temp_v5))) {
          temp_v36 = romwright_piece_4_4((temp_v29 >> 0x14) - (temp_v26 + (temp_v29 * 0x1000 < temp_v13)),
                            temp_v29 * 0x1000 - temp_v13);
        }
        puVar27 = (unsigned int *)(temp_v6 + 0x7880);
        *(long long *)puVar27 = temp_v36 + *(long long *)puVar27;
        *(long long *)puVar29 = temp_v36 + *(long long *)puVar29;
        temp_v16 = levelGetExpRequirement((unsigned int)*(unsigned short *)((int)temp_v45 + 0x62) +
                              (int)*(short *)(temp_v6 + 0x788a));
        temp_v13 = temp_v16 * 0x1000;
        temp_v7 = gameGetUnlockedCountLimit();
        if ((int)((unsigned int)*(unsigned short *)((int)temp_v45 + 0x62) + (int)*(short *)(temp_v6 + 0x788a)) >=
            temp_v7) {
          temp_v7 = 0x788e;
          *(unsigned char *)(temp_v6 + 0x788e) = 0;
          *puVar27 = 0;
          *(unsigned int *)(temp_v6 + 0x7884) = 0;
          *(unsigned short *)(temp_v6 + 0x788c) = 0;
          *temp_v43 = '\x01';
        }
        else {
          temp_v7 = *puVar27 + temp_v16 * -0x1000;
          if (*(unsigned int *)(temp_v6 + 0x7884) != 0 ||
              *(unsigned int *)(temp_v6 + 0x7884) < (unsigned int)(temp_v13 <= *puVar27)) {
            *(unsigned short *)((int)temp_v45 + 0x5e) = 0;
            temp_v26 = *puVar27 + temp_v16 * -0x1000;
            *(unsigned int *)(temp_v6 + 0x787c) =
                 *(int *)(temp_v6 + 0x787c) -
                 ((*(int *)(temp_v6 + 0x7884) - (unsigned int)(*puVar27 < temp_v13)) + (unsigned int)(*puVar29 < temp_v26)
                 );
            *puVar29 = *puVar29 - temp_v26;
            *(unsigned int *)(temp_v6 + 0x7884) = 0;
            *puVar27 = temp_v13;
            *(short *)(temp_v6 + 0x788a) = *(short *)(temp_v6 + 0x788a) + 1;
            *(unsigned char *)(temp_v6 + 0x788e) = 1;
            *(unsigned char *)(temp_v6 + 0x7892) = 1;
            if (*(short *)(temp_v6 + 0x74ea) < 0) {
              *(unsigned short *)(temp_v6 + 0x74ea) = *(unsigned short *)(temp_v6 + 0x7536);
              *(short *)(temp_v6 + 0x7536) = *(short *)(temp_v6 + 0x7536) + 1;
            }
            if (*(char *)(temp_v6 + 0x7e40) == '\0') {
              eventQueueAddUnique(0x100021e);
              *(unsigned char *)(temp_v6 + 0x7e48) = 1;
            }
            *(unsigned char *)(temp_v6 + 0x7e40) = 1;
            temp_v7 = temp_v6 + 0x24c4;
            uiSpriteSelectAnim(temp_v7,2);
            pairSetFirstResetSecond(temp_v7,0x1a);
            uiStoreTextureEntryCenter(temp_v7,0x1d,0x2f);
            temp_v16 = reinterpret_cast<int>(asdTMTexTableEntryAt(0x1d,0x30));
            FUN_00358e94(temp_v7,(int)*(short *)(temp_v16 + 8),(int)*(short *)(temp_v16 + 10));
            temp_v7 = temp_v18;
          }
        }
      }
    }
    resultExpPayoutStep(temp_v6,temp_v7);
    temp_v45 = (int *)0x0;
    temp_v48 = temp_v6 + 0x7500;
    temp_v49 = (char *)(temp_v6 + 0x7e00);
    temp_v50 = (unsigned char *)(temp_v6 + 0x7e48);
    temp_v47 = (unsigned char *)(temp_v6 + 0x7e40);
    temp_v7 = 0x19;
    do {
      temp_v16 = temp_v6 + temp_v7 * 0x28;
      temp_v13 = temp_v7 - 0x19;
      if (*(unsigned int *)(temp_v16 + 0x7870) == 0) {
        *(unsigned char *)(temp_v16 + 0x788f) = 1;
      }
      if ((int)temp_v13 < 0) {
        temp_v13 = 0;
      }
      temp_v13 = temp_v13 & 0xffff;
      partyGetSlotPreferredFirst();
      temp_v51 = temp_v13;
      temp_v35 = actorIsActive();
      temp_v13 = (unsigned int)((unsigned long long)temp_v35 >> 0x20);
      if ((int)temp_v35 != 0) {
        *(unsigned char *)(temp_v16 + 0x788f) = 0;
        if (*(char *)(temp_v16 + 0x788e) != '\0') {
          *(short *)(temp_v16 + 0x788c) = *(short *)(temp_v16 + 0x788c) + 1;
          uiSpriteAdvanceAnimation(temp_v6 + temp_v7 * 0x8c + 0x24c4);
          temp_v13 = temp_v19;
          if (*(short *)(temp_v16 + 0x788c) >= 0x1f) {
            temp_v13 = 0;
            *(unsigned char *)(temp_v16 + 0x788e) = 0;
            *(unsigned int *)(temp_v16 + 0x7880) = 0;
            *(unsigned int *)(temp_v16 + 0x7884) = 0;
            *(unsigned short *)(temp_v16 + 0x788c) = 0;
            *temp_v47 = 0;
          }
        }
        else {
          temp_v26 = *(unsigned int *)(temp_v16 + 0x7870);
          temp_v29 = *(unsigned int *)(temp_v16 + 0x7878);
          temp_v30 = *(unsigned int *)(temp_v16 + 0x787c);
          temp_v5 = *(long long *)(temp_v16 + 0x7878);
          temp_v13 = temp_v29 + temp_v26 * -0x1000;
          if (temp_v26 >> 0x14 < temp_v30 ||
              temp_v30 - (temp_v26 >> 0x14) < (unsigned int)(temp_v26 * 0x1000 <= temp_v29)) {
            *(unsigned char *)(temp_v16 + 0x788f) = 1;
          }
          else {
            temp_v36 = __aeabi_uldivmod(temp_v26 << 0xc,temp_v26 >> 0x14,0x2d,0);
            temp_v5 = temp_v36 + temp_v5;
            temp_v13 = (unsigned int)((unsigned long long)temp_v5 >> 0x20);
            if (temp_v26 >> 0x14 < temp_v13 ||
                temp_v13 - (temp_v26 >> 0x14) < (unsigned int)(temp_v26 << 0xc <= (unsigned int)temp_v5)) {
              temp_v36 = romwright_piece_4_4((temp_v26 >> 0x14) - (temp_v30 + (temp_v26 * 0x1000 < temp_v29)),
                                temp_v26 * 0x1000 - temp_v29);
            }
            *(long long *)(temp_v16 + 0x7880) = temp_v36 + *(long long *)(temp_v16 + 0x7880);
            *(long long *)(temp_v16 + 0x7878) = temp_v36 + *(long long *)(temp_v16 + 0x7878);
            temp_v27 = gameGetUnlockedCountLimit();
            temp_v8 = (unsigned int)*(unsigned short *)(temp_v51 + 100) + (int)*(short *)(temp_v16 + 0x788a);
            if (temp_v8 >= temp_v27) {
              *(unsigned char *)(temp_v16 + 0x788e) = 0;
              temp_v13 = 0;
              *(unsigned char *)(temp_v16 + 0x788f) = 1;
              *(unsigned int *)(temp_v16 + 0x7880) = 0;
              *(unsigned int *)(temp_v16 + 0x7884) = 0;
              *(unsigned short *)(temp_v16 + 0x788c) = 0;
            }
            else {
              temp_v29 = levelGetExpRequirement(temp_v8);
              temp_v13 = temp_v29 >> 0x14;
              temp_v26 = temp_v29 * 0x1000;
              if (temp_v13 < *(unsigned int *)(temp_v16 + 0x7884) ||
                  *(unsigned int *)(temp_v16 + 0x7884) - temp_v13 < (unsigned int)(temp_v26 <= *(unsigned int *)(temp_v16 + 0x7880))
                 ) {
                *(unsigned short *)(temp_v51 + 0x60) = 0;
                temp_v30 = *(unsigned int *)(temp_v16 + 0x7880);
                temp_v27 = *(int *)(temp_v16 + 0x7884);
                temp_v31 = temp_v30 + temp_v29 * -0x1000;
                temp_v29 = *(unsigned int *)(temp_v16 + 0x7878);
                *(unsigned int *)(temp_v16 + 0x7880) = temp_v26;
                *(unsigned int *)(temp_v16 + 0x7884) = temp_v13;
                *(unsigned int *)(temp_v16 + 0x7878) = temp_v29 - temp_v31;
                *(unsigned int *)(temp_v16 + 0x787c) =
                     *(int *)(temp_v16 + 0x787c) -
                     ((temp_v27 - (temp_v13 + (temp_v30 < temp_v26))) + (unsigned int)(temp_v29 < temp_v31));
                *(short *)(temp_v16 + 0x788a) = *(short *)(temp_v16 + 0x788a) + 1;
                *(unsigned char *)(temp_v16 + 0x788e) = 1;
                temp_v27 = temp_v6 + (short)temp_v7 * 2;
                *(unsigned char *)(temp_v16 + 0x7892) = 1;
                if (*(short *)(temp_v27 + 0x74ea) < 0) {
                  *(unsigned short *)(temp_v27 + 0x74ea) = *(unsigned short *)(temp_v48 + 0x36);
                  *(short *)(temp_v48 + 0x36) = *(short *)(temp_v48 + 0x36) + 1;
                }
                if (temp_v49[0x40] == '\0') {
                  eventQueueAddUnique(0x100021e);
                  *temp_v50 = 1;
                }
                *temp_v47 = 1;
                temp_v16 = partySlotMatchesSelected(temp_v51);
                temp_v27 = temp_v6 + temp_v7 * 0x8c;
                if (temp_v16 != 0) {
                  temp_v27 = temp_v27 + 0x24c4;
                  uiSpriteSelectAnim(temp_v27,4);
                  pairSetFirstResetSecond(temp_v27,0x15c);
                  uiStoreTextureEntryCenter(temp_v27,0x1d,0x14e);
                  temp_v16 = reinterpret_cast<int>(asdTMTexTableEntryAt(0x1d,0x14e));
                  temp_v8 = reinterpret_cast<int>(asdTMTexTableEntryAt(0x1d,0x137));
                  FUN_00358e94(temp_v27,(int)(short)(*(short *)(temp_v8 + 8) - *(short *)(temp_v16 + 8)),
                               (int)(short)(*(short *)(temp_v8 + 10) - *(short *)(temp_v16 + 10)));
                  temp_v13 = temp_v20;
                }
                else {
                  temp_v27 = temp_v27 + 0x24c4;
                  uiSpriteSelectAnim(temp_v27,3);
                  pairSetFirstResetSecond(temp_v27,0x62);
                  uiStoreTextureEntryCenter(temp_v27,0x1d,0x67);
                  temp_v16 = reinterpret_cast<int>(asdTMTexTableEntryAt(0x1d,(int)temp_v45 + 0x152));
                  FUN_00358e94(temp_v27,(int)*(short *)(temp_v16 + 8),(int)*(short *)(temp_v16 + 10));
                  temp_v45 = (int *)((int)temp_v45 + 1);
                  temp_v13 = temp_v21;
                }
              }
            }
          }
        }
      }
      else {
        *(unsigned char *)(temp_v16 + 0x788f) = 1;
      }
      temp_v7 = temp_v7 + 1;
    } while (temp_v7 < 0x25);
    resultExpGaugesRefresh(temp_v6,temp_v13);
    temp_v13 = 1;
    temp_v7 = 0x25;
    pcVar26 = temp_v43;
    do {
      temp_v0 = *pcVar26;
      pcVar26 = pcVar26 + 0x28;
      if (temp_v0 == '\0') {
        temp_v13 = 0;
      }
      temp_v7 = temp_v7 - 1;
    } while (temp_v7 != 0);
    temp_v48 = temp_v6 + 0x7e00;
    if (*(char *)(temp_v6 + 0x7e49) == '\0') {
      temp_v11 = sysPlayVoice(0x100021d);
      *(unsigned int *)(temp_v6 + 0x7e44) = temp_v11;
      *(unsigned char *)(temp_v6 + 0x7e49) = 1;
    }
    temp_v7 = 0;
    padQueryLogicalKey(0,1);
    if (temp_v7 == 0) {
      temp_v7 = 1;
      padQueryLogicalKey();
      if ((temp_v7 == 0) && (*(char *)(temp_v6 + 0x7f50) == '\0')) {
        if (temp_v13 != 0) {
LAB_0020524c:
          soundApplyValueOrStop(*(unsigned int *)(temp_v6 + 0x7e44),0);
        }
        if ((temp_v38 & temp_v13) != 0) {
          temp_v7 = gameGetPlayerData();
          temp_v27 = *(int *)(temp_v7 + 0x30) + *(int *)(temp_v6 + 0x7870);
          *(int *)(temp_v7 + 0x30) = temp_v27;
          temp_v13 = FUN_004ccc7c(*(unsigned short *)(temp_v7 + 0x62),temp_v7 + 0x30);
          temp_v16 = playerHasFlagBit(1);
          if ((temp_v16 != 0) || (temp_v16 = playerHasFlagBit(10), temp_v16 != 0)) {
            temp_v13 = 0;
            *(int *)(temp_v7 + 0x30) = temp_v27;
          }
          temp_v42 = (unsigned int)(temp_v6 + 0x442c);
          sysMemClear(temp_v6 + 0x4430,100);
          *(unsigned int *)(temp_v6 + 0x4564) = 0;
          *(unsigned int *)(temp_v6 + 0x4568) = 0;
          *(unsigned int *)(temp_v6 + 0x456c) = 0;
          *(unsigned int *)(temp_v6 + 0x4570) = 0;
          *(unsigned char *)(temp_v6 + 0x4578) = 0;
          *(unsigned char *)(temp_v6 + 0x4579) = 0;
          *(unsigned char *)(temp_v6 + 0x457a) = 0;
          *(unsigned int *)(temp_v6 + 0x4574) = 0;
          *(unsigned char *)(temp_v6 + 0x442c) = 0x7f;
          __aeabi_memcpy4(temp_v6 + 0x4430,temp_v7,100);
          temp_v16 = gameSaveGetPoints();
          *(int *)(temp_v6 + 0x7e38) = temp_v16;
          *(int *)(temp_v6 + 0x7e3c) = temp_v16 << 0xc;
          if (temp_v13 != 0) {
            *(int *)temp_v42 = 0xff;
            temp_v26 = (unsigned int)*(unsigned short *)(temp_v7 + 0x62);
            playerAdvanceLevelsAndRecover(temp_v7,(int)(short)temp_v13,0);
            FUN_004cd238(temp_v26,temp_v13 & 0xffff);
            *(unsigned int *)(temp_v6 + 0x7558) = temp_v26;
            *(unsigned int *)(temp_v6 + 0x755c) = temp_v26;
            *(unsigned int *)(temp_v6 + 0x75c4) = *(unsigned int *)(temp_v6 + 0x7558);
            *(unsigned short *)(temp_v6 + 0x448e) = 0;
            *(unsigned char *)(temp_v6 + 0x7892) = 1;
            itemResetOverLimitStates(temp_v13);
          }
          temp_v13 = gameGetUnlockedCountLimit();
          if (temp_v13 <= *(unsigned short *)(temp_v7 + 0x62)) {
            *(unsigned int *)(temp_v7 + 0x30) = 0;
          }
          if ((*(unsigned short *)(temp_v7 + 0x62) >= 10) && (temp_v7 = gameFlagIsSet(0x4d7), temp_v7 == 0)) {
            gameFlagSetValue(0x4d7, 1, 1);
          }
          temp_v43 = (char *)gameGetSlotTable();
          temp_v50 = (unsigned char *)(temp_v6 + 0x74c4);
          temp_v49 = (char *)(temp_v6 + 0x7f2d);
          temp_v47 = (unsigned char *)(temp_v6 + 0x7f00);
          temp_v7 = 0;
          do {
            temp_v27 = temp_v6 + temp_v7 * 0x150;
            sysMemClear(temp_v27 + 0x4580,100);
            *(unsigned int *)(temp_v27 + 0x46b4) = 0;
            *(unsigned int *)(temp_v27 + 0x46b8) = 0;
            *(unsigned int *)(temp_v27 + 0x46bc) = 0;
            *(unsigned int *)(temp_v27 + 0x46c0) = 0;
            *(unsigned char *)(temp_v27 + 0x46c8) = 0;
            *(unsigned char *)(temp_v27 + 0x46c9) = 0;
            *(unsigned char *)(temp_v27 + 0x46ca) = 0;
            *(unsigned int *)(temp_v27 + 0x46c4) = 0;
            *(unsigned char *)(temp_v27 + 0x457c) = 0x7f;
            temp_v16 = (int)temp_v43 + temp_v7;
            if (-1 < *(char *)(temp_v16 + 0x1c88)) {
              temp_v8 = gameGetSlotRecord((int)*(char *)(temp_v16 + 0x1c88));
              temp_v52 = temp_v6 + *(char *)(temp_v16 + 0x1c88) * 0x28;
              temp_v45 = (int *)(temp_v52 + 0x7898);
              temp_v9 = *(int *)(temp_v8 + 0x30) + *temp_v45;
              *(int *)(temp_v8 + 0x30) = temp_v9;
              temp_v44 = FUN_004cc9dc(*(unsigned short *)(temp_v8 + 0x62),*(unsigned short *)(temp_v8 + 100),
                                      temp_v8 + 0x30);
              temp_v10 = bitsAt60Test(temp_v8,1);
              if ((temp_v10 != 0) || (temp_v10 = bitsAt60Test(temp_v8,10), temp_v10 != 0)) {
                temp_v44 = 0;
                *(int *)(temp_v8 + 0x30) = temp_v9;
                goto LAB_00205528;
              }
              if (temp_v44 == 0) {
LAB_00205528:
                if ((*temp_v49 != '\0') || (*(short *)((int)temp_v47 + 0x2e) != 0)) {
                  *(int *)(temp_v8 + 0x30) = *(int *)(temp_v8 + 0x30) - *temp_v45;
                  temp_v9 = FUN_004cc8d8(*(unsigned short *)(temp_v8 + 0x62),*(unsigned short *)(temp_v8 + 100));
                  *(int *)(temp_v8 + 0x30) = temp_v9 + *(int *)(temp_v8 + 0x30);
                  temp_v44 = FUN_004cc9dc(*(unsigned short *)(temp_v8 + 0x62),*(unsigned short *)(temp_v8 + 100)
                                          ,temp_v8 + 0x30);
                }
              }
              __aeabi_memcpy4(temp_v27 + 0x4580,temp_v8,300);
              temp_v45 = (int *)FUN_0025e684(temp_v8);
              if (temp_v45 != (int *)0x0) {
                resultMarkUnitSlot(temp_v6,temp_v7,*(unsigned short *)(temp_v8 + 0x62),0);
              }
              if (temp_v44 != 0) {
                *(unsigned char *)(temp_v27 + 0x457c) = *(unsigned char *)(temp_v16 + 0x1c88);
                *(unsigned char *)(temp_v52 + 0x78ba) = 1;
                temp_v10 = (int)(short)temp_v44;
                temp_v9 = temp_v8;
                unitCollectSkillsLearnedWithin(temp_v8,temp_v10,temp_v27 + 0x46b4);
                if (temp_v9 != 0) {
                  if (*(char *)(temp_v8 + 0x67) != '\0') {
                    *(unsigned char *)((int)*(char *)(temp_v16 + 0x1c88) + (int)temp_v50) = 1;
                  }
                  else {
                    *(unsigned char *)(temp_v27 + 0x46c8) = 1;
                  }
                }
                FUN_004cd4b8(temp_v8,temp_v10);
                temp_v11 = btlGetDemonEvolutionStatus(temp_v8);
                *(unsigned int *)(temp_v27 + 0x46c4) = temp_v11;
                temp_v14 = (unsigned short)*(unsigned char *)(temp_v27 + 0x46c8);
                temp_v32 = temp_v14 != 1;
                if (!temp_v32) {
                  temp_v14 = *(unsigned short *)(temp_v8 + 0x62);
                }
                if ((temp_v32 || temp_v14 != 0x114) || (temp_v16 = gameFlagIsSet(0x4d7), temp_v16 != 0)) {
                  temp_v16 = FUN_003f3048(temp_v8,temp_v10,0);
                  if ((temp_v16 != 0) && (temp_v16 = FUN_0035ac58(temp_v8), temp_v16 != 0)) {
                    resultMarkUnitSlot(temp_v6,temp_v7,*(unsigned short *)(temp_v8 + 0x62),(unsigned int)temp_v45 ^ 1);
                  }
                }
                else {
                  FUN_0037c6ac(temp_v8,0x41,0x51);
                  resultMarkUnitSlot(temp_v6,temp_v7,*(unsigned short *)(temp_v8 + 0x62),(unsigned int)temp_v45 ^ 1);
                }
                temp_v16 = FUN_003f2fb0(temp_v8,temp_v10,0);
                if ((temp_v16 != 0) && (temp_v16 = entrySlotStoreRecordValue(temp_v8), temp_v16 != 0)) {
                  resultMarkUnitSlot(temp_v6,temp_v7,*(unsigned short *)(temp_v8 + 0x62),(unsigned int)temp_v45 ^ 1);
                }
                temp_v37 = bitsAt60Test(temp_v27 + 0x4580,2);
                temp_v15 = (unsigned short)((unsigned long long)temp_v37 >> 0x20);
                temp_v32 = (int)temp_v37 != 0;
                if (temp_v32) {
                  temp_v15 = 4;
                }
                *(unsigned short *)(temp_v27 + 0x45e0) = 0;
                if (temp_v32) {
                  *(unsigned short *)(temp_v27 + 0x45e0) = temp_v15;
                }
              }
              if ((*temp_v49 != '\0') && (temp_v16 = FUN_003f3048(temp_v8,1), temp_v16 != 0)) {
                resultMarkUnitSlot(temp_v6,temp_v7,*(unsigned short *)(temp_v8 + 0x62),(unsigned int)temp_v45 ^ 1);
                FUN_0035ac58(temp_v8);
              }
              if ((*(short *)((int)temp_v47 + 0x2e) != 0) &&
                 (temp_v16 = FUN_003f2fb0(temp_v8,1), temp_v16 != 0)) {
                resultMarkUnitSlot(temp_v6,temp_v7,*(unsigned short *)(temp_v8 + 0x62),(unsigned int)temp_v45 ^ 1);
                entrySlotStoreRecordValue(temp_v8);
              }
              temp_v13 = gameGetUnlockedCountLimit();
              if (temp_v13 <= *(unsigned short *)(temp_v8 + 100)) {
                *(unsigned int *)(temp_v8 + 0x30) = 0;
              }
            }
            temp_v7 = temp_v7 + 1;
          } while (temp_v7 < 0x18);
          temp_v7 = 0x19;
          do {
            temp_v27 = temp_v6 + temp_v7 * 0x150;
            sysMemClear(temp_v27 + 0x4430,100);
            *(unsigned int *)(temp_v27 + 0x4564) = 0;
            *(unsigned int *)(temp_v27 + 0x4568) = 0;
            *(unsigned int *)(temp_v27 + 0x456c) = 0;
            *(unsigned int *)(temp_v27 + 0x4570) = 0;
            *(unsigned char *)(temp_v27 + 0x4578) = 0;
            *(unsigned char *)(temp_v27 + 0x4579) = 0;
            *(unsigned char *)(temp_v27 + 0x457a) = 0;
            *(unsigned int *)(temp_v27 + 0x4574) = 0;
            *(unsigned char *)(temp_v27 + 0x442c) = 0x7f;
            temp_v16 = temp_v6 + temp_v7 * 0x28;
            temp_v13 = temp_v7 - 0x19;
            if ((int)temp_v13 < 0) {
              temp_v13 = 0;
            }
            temp_v13 = temp_v13 & 0xffff;
            partyGetSlotPreferredFirst();
            temp_v8 = actorIsActive();
            if (temp_v8 != 0) {
              *(int *)(temp_v13 + 0x30) = *(int *)(temp_v16 + 0x7870) + *(int *)(temp_v13 + 0x30);
              temp_v8 = FUN_004ccc7c(*(unsigned short *)(temp_v13 + 100),temp_v13 + 0x30);
              __aeabi_memcpy4(temp_v27 + 0x4430,temp_v13,0x134);
              if (temp_v8 != 0) {
                *(unsigned char *)(temp_v16 + 0x7892) = 1;
                *(char *)(temp_v27 + 0x442c) = (char)temp_v7;
                unitCollectSkillsLearnedWithin(temp_v13,(int)(short)temp_v8,temp_v27 + 0x4564);
                FUN_004cd4b8(temp_v13,(int)(short)temp_v8);
                *(unsigned short *)(temp_v27 + 0x4490) = 0;
              }
              temp_v26 = gameGetUnlockedCountLimit();
              if (temp_v26 <= *(unsigned short *)(temp_v13 + 100)) {
                *(unsigned int *)(temp_v13 + 0x30) = 0;
              }
            }
            temp_v7 = temp_v7 + 1;
          } while (temp_v7 < 0x25);
          partyAddMoneyClamped(*(unsigned int *)(temp_v6 + 0x4428));
          temp_v7 = 1;
          temp_v16 = 1;
          *(unsigned short *)(temp_v46 + 0x8a) = 0;
          do {
            temp_v27 = temp_v7 + 1;
            temp_v16 = temp_v16 + 2;
            *(unsigned short *)(temp_v6 + temp_v7 * 0x28 + 0x788a) = 0;
            temp_v7 = temp_v7 + 2;
            *(unsigned short *)(temp_v6 + temp_v27 * 0x28 + 0x788a) = 0;
          } while (temp_v16 < 0x25);
          temp_v7 = gameGetPlayerData();
          temp_v13 = *(unsigned int *)(temp_v7 + 0x30);
          *(unsigned int *)(temp_v6 + 0x7884) = temp_v13 >> 0x14;
          temp_v7 = 0;
          *(unsigned int *)(temp_v6 + 0x7880) = temp_v13 << 0xc;
          do {
            temp_v16 = gameGetSlotTable();
            temp_v16 = (int)*(char *)(temp_v16 + temp_v7 + 0x1c88);
            if (-1 < temp_v16) {
              temp_v27 = gameGetSlotRecord(temp_v16);
              if (temp_v27 != 0) {
                temp_v13 = *(unsigned int *)(temp_v27 + 0x30);
                temp_v16 = temp_v6 + temp_v16 * 0x28;
                *(unsigned int *)(temp_v16 + 0x78ac) = temp_v13 >> 0x14;
                *(unsigned int *)(temp_v16 + 0x78a8) = temp_v13 << 0xc;
              }
              else {
                temp_v16 = temp_v6 + temp_v16 * 0x28;
                *(unsigned int *)(temp_v16 + 0x78a8) = 0;
                *(unsigned int *)(temp_v16 + 0x78ac) = 0;
              }
            }
            temp_v7 = temp_v7 + 1;
          } while (temp_v7 < 0x18);
          temp_v13 = 0;
          do {
            temp_v26 = temp_v13 & 0xffff;
            partyGetSlotPreferredFirst();
            temp_v7 = temp_v13 + 0x19;
            if (temp_v7 >= 0x25) {
              temp_v7 = 0x24;
            }
            temp_v16 = partySlotIsOccupied();
            if (temp_v16 != 0) {
              temp_v26 = *(unsigned int *)(temp_v26 + 0x30);
              temp_v7 = temp_v6 + temp_v7 * 0x28;
              *(unsigned int *)(temp_v7 + 0x7884) = temp_v26 >> 0x14;
              *(unsigned int *)(temp_v7 + 0x7880) = temp_v26 << 0xc;
            }
            else {
              temp_v7 = temp_v6 + temp_v7 * 0x28;
              *(unsigned int *)(temp_v7 + 0x7880) = 0;
              *(unsigned int *)(temp_v7 + 0x7884) = 0;
            }
            temp_v13 = temp_v13 + 1;
          } while ((int)temp_v13 < 0xc);
          resultExpGaugesRefresh(temp_v6);
          piVar25 = (int *)(temp_v6 + 0x74bc);
          *piVar25 = 0;
          *(unsigned int *)(temp_v6 + 0x74c0) = 0;
          qsort(temp_v42,0x25,0x150,FUN_002f8ba4);
          temp_v7 = 0;
          do {
            if (*(char *)(temp_v6 + temp_v7 * 0x150 + 0x442c) == '\x7f') break;
            temp_v7 = temp_v7 + 1;
            *piVar25 = *piVar25 + 1;
          } while (temp_v7 < 0x25);
          if ((*(char *)(temp_v48 + 0x48) == '\0') && (*piVar25 != 0)) {
            eventQueueAddUnique(0x100021e);
          }
          resultSetMode(temp_v6,7);
        }
        break;
      }
    }
    temp_v13 = 1;
    temp_v7 = 0;
    temp_v16 = 0x25;
    temp_v38 = 1;
    do {
      temp_v16 = temp_v16 - 1;
      temp_v27 = temp_v6 + temp_v7 * 0x28;
      *(unsigned short *)(temp_v27 + 0x788a) = 0;
      *(unsigned char *)(temp_v27 + 0x788e) = 0;
      temp_v7 = temp_v7 + 1;
      *(unsigned short *)(temp_v27 + 0x788c) = 0x1e;
      if (temp_v16 == 0) goto LAB_0020524c;
    } while( 1 );
  case 6:
    uiSpriteAdvanceAnimation();
    uiSpriteAdvanceAnimation(temp_v6 + 0x4134);
    if (*(char *)(temp_v6 + 0x4132) != '\0') {
      temp_v7 = 0;
      do {
        if (temp_v7 * 3 < *(int *)(temp_v6 + 0x43ec)) {
          uiSpriteAdvanceAnimation(temp_v6 + temp_v7 * 0x8c + 0x41c0);
        }
        temp_v7 = temp_v7 + 1;
      } while (temp_v7 < 3);
      *(int *)(temp_v6 + 0x43ec) = *(int *)(temp_v6 + 0x43ec) + 1;
    }
    scrRunOpcodesStub(*(unsigned int *)(temp_v6 + 0x43a0));
    temp_v7 = 9;
    padQueryLogicalKey(9,1);
    if (temp_v7 == 0) {
      temp_v7 = 0;
      padQueryLogicalKey(0,1);
      if (temp_v7 == 0) break;
    }
    obj04Finish();
    resultSetMode(temp_v6,7);
    break;
  case 7:
    uiUpdateChainedSpriteRows(temp_v6);
    uiSpriteAdvanceAnimation();
    uiSpriteAdvanceAnimation(temp_v6 + 0x4134);
    if (*(char *)(temp_v6 + 0x4132) != '\0') {
      temp_v7 = 0;
      do {
        if (temp_v7 * 3 < *(int *)(temp_v6 + 0x43ec)) {
          uiSpriteAdvanceAnimation(temp_v6 + temp_v7 * 0x8c + 0x41c0);
        }
        temp_v7 = temp_v7 + 1;
      } while (temp_v7 < 3);
      *(int *)(temp_v6 + 0x43ec) = *(int *)(temp_v6 + 0x43ec) + 1;
    }
    temp_v7 = 0;
    padQueryLogicalKey(0,1);
    if (((temp_v7 != 0) || ((*(char *)(temp_v6 + 0x7f50) != '\0' && (*(int *)(temp_v6 + 0x4368) == 6))))
       || ((*(char *)(temp_v6 + 0x7f50) != '\0' && (*(int *)(temp_v6 + 0x437c) >= 0x1f)))) {
      temp_v7 = dialogIsActive();
      if (temp_v7 != 0) {
        dialogClose(1);
      }
      temp_v7 = 0;
      do {
        temp_v16 = temp_v6 + temp_v7 * 4;
        temp_v27 = *(int *)(temp_v16 + 0x43f0);
        if (temp_v27 != 0) {
          flagValueAdd(temp_v27,*(unsigned int *)(temp_v16 + 0x4408));
        }
        temp_v7 = temp_v7 + 1;
      } while (temp_v7 < 6);
      resultSetMode(temp_v6,8);
      uiSpriteSetKeyframe(temp_v6 + 0x20,1,0);
      temp_v7 = 0;
      do {
        uiSpriteSetKeyframe(temp_v6 + temp_v7 * 0x8c + 0xac,1,0);
        temp_v7 = temp_v7 + 1;
      } while (temp_v7 < 8);
      messageDismissNumericBanner(1);
      eventQueueAddUniqueIfValid(0x100020e);
    }
    break;
  case 8:
    uiSpriteAdvanceAnimation(temp_v6 + 0x20);
    temp_v7 = 0;
    do {
      uiSpriteAdvanceAnimation(temp_v6 + temp_v7 * 0x8c + 0xac);
      temp_v7 = temp_v7 + 1;
    } while (temp_v7 < 8);
    if (*(char *)(temp_v6 + 0xaa) != '\0') {
      temp_v7 = gameGetSlotTable();
      statusBustUpPortraitRelease(0xffffffff,1);
      temp_v16 = 0;
      do {
        if (-1 < *(char *)(temp_v7 + temp_v16 + 0x1ca0)) {
          temp_v27 = gameGetSlotRecord();
          statusBustUpPortraitRelease((int)*(short *)(temp_v27 + 0x62),1);
        }
        temp_v16 = temp_v16 + 1;
      } while (temp_v16 < 3);
      if (*(int *)(temp_v6 + 0x74bc) != *(int *)(temp_v6 + 0x74c0)) {
        gameGlobalsSetOverlayActive(1);
        unitStatusResetSpriteState();
        resultSetMode(temp_v6,10);
        soundChannelStopAll(0xf);
        temp_v11 = 0x1000078;
        soundChannelRequestIfEnabled(temp_v11,0,0x3c);
        break;
      }
      resultSetMode(temp_v6,0x17);
    }
    break;
  case 10:
    temp_v7 = gameStateIsNotTransitioning();
    if (temp_v7 != 0) {
      piVar25 = (int *)(temp_v6 + 0x74c0);
      temp_v7 = (int)*(char *)(temp_v6 + *piVar25 * 0x150 + 0x442c);
      if (temp_v7 != -1) {
        if (temp_v7 >= 0x19) {
          temp_v13 = temp_v7 - 0x19;
          if ((int)temp_v13 < 0) {
            temp_v13 = 0;
          }
          temp_v13 = temp_v13 & 0xffff;
          partyGetSlotPreferredFirst(temp_v13);
          gameGlobalsSetSceneState(7);
          FUN_0033449c(1);
          statusRequestUnitDetails((const UnitCategoryRecord*)(temp_v6 + *piVar25 * 0x150 + 0x4430),0,0);
          FUN_0037e12c(temp_v13,0);
          statusPanelSetOpen(1);
          resultSetMode(temp_v6,0x14);
        }
        else {
          gameGlobalsSetSceneState(6);
          FUN_0033449c(1);
          statusDisplayBindUnitRecord(temp_v6 + *piVar25 * 0x150 + 0x4430,0,0);
          temp_v11 = gameGetSlotRecord(temp_v7);
          objBInitBlock19D0(temp_v11,0);
          statusPanelSetOpen(1);
          resultSetMode(temp_v6,0xc);
        }
      }
      else {
        gameGlobalsSetSceneState(5);
        FUN_0033449c(1);
        gameGlobalsQueueValues(temp_v6 + *piVar25 * 0x150 + 0x4430,0);
        temp_v11 = gameGetPlayerData();
        FUN_00372100(temp_v11,0);
        statusPanelSetOpen(1);
        resultSetMode(temp_v6,0xb);
        gridNavigationConfigure(temp_v6 + 0x7560,5,5,1,0,1);
      }
    }
    break;
  case 0xb:
    resultStatAllocationStep(temp_v6);
    break;
  case 0xc:
    temp_v16 = temp_v6 + *(int *)(temp_v6 + 0x74c0) * 0x150;
    temp_v7 = gameGetSlotRecord((int)*(char *)(temp_v16 + 0x442c));
    switch(*(unsigned int *)(temp_v6 + 0x436c)) {
    case 0:
      btlTalkBustUpCreate();
      FUN_00333dc8(1);
      gameGlobalsSetMenuOpenFlag(1);
      temp_v13 = (unsigned int)*(unsigned short *)(temp_v7 + 0x62);
      dataTable01GetRecordWithAocOverride(temp_v13);
      libc_strcpy(temp_v39,temp_v13);
      scrSetStringSlot(8,temp_v39);
      temp_v11 = demonGetRaceLabel(*(unsigned short *)(temp_v7 + 0x62),0);
      libc_strcpy(temp_v39,temp_v11);
      scrSetStringSlot(0x10,temp_v39);
      temp_v13 = (unsigned int)*(unsigned short *)(temp_v7 + 0x62);
      nkmBaseGetRecord();
      temp_v0 = *(char *)(temp_v13 + 0x38);
      temp_v11 = dataTableGet(0x25,0);
      pcVar26 = (char *)dataTableGetEntries();
      temp_v13 = dataTableGetCount(temp_v11);
      temp_v26 = 0;
      if (temp_v13 != 0) {
        do {
          if (*pcVar26 == temp_v0) goto LAB_00206230;
          temp_v26 = temp_v26 + 1;
          pcVar26 = pcVar26 + 0x20;
          if (temp_v26 >= temp_v13) break;
        } while( 1 );
      }
      pcVar26 = (char *)0x0;
LAB_00206230:
      sprintf((char *)&temp_v49,"battle/DevilMsg/%s.mbm",pcVar26 + 1);
      ppcVar15 = &temp_v49;
      asdLoadFileSyncDefault();
      *(char ***)(temp_v6 + 0x43b0) = ppcVar15;
      temp_v11 = *(unsigned int *)(temp_v6 + 0x43a8);
      scrScriptProcessCreate(temp_v11,ppcVar15);
      *(unsigned int *)(temp_v6 + 0x43ac) = temp_v11;
      temp_v7 = (unsigned int)*(unsigned short *)(temp_v7 + 100) - (unsigned int)*(unsigned short *)(temp_v16 + 0x4494);
      *(int *)(temp_v6 + 0x7538) = temp_v7;
      entryTableResetAndInit(0x18,temp_v7,0xffffffff,0);
      *(int *)(temp_v6 + 0x436c) = *(int *)(temp_v6 + 0x436c) + 1;
      g_engineCleanupOwner = '\0';
      temp_v24 = *(short *)(temp_v16 + 0x4566);
      temp_v13 = (unsigned int)(*(short *)(temp_v16 + 0x4564) != 0);
      temp_v7 = 0;
      temp_v27 = 3;
      psVar12 = (short *)(temp_v16 + 0x4564);
      do {
        if (temp_v24 != 0) {
          temp_v13 = temp_v13 + 1;
        }
        temp_v24 = psVar12[3];
        if (psVar12[2] != 0) {
          temp_v7 = temp_v7 + 1;
        }
        temp_v27 = temp_v27 - 1;
        psVar12 = psVar12 + 2;
      } while (temp_v27 != 0);
      temp_v7 = temp_v13 + temp_v7;
      if (*(short *)(temp_v16 + 0x4572) != 0) {
        temp_v7 = temp_v7 + 1;
      }
      if (0 < temp_v7) {
        g_engineCleanupOwner = '\x01';
      }
    case 1:
      temp_v7 = FUN_0022e750();
      if ((temp_v7 != 0) && (temp_v7 = scrScriptProcessStartEntry(*(unsigned int *)(temp_v6 + 0x43a0),2), temp_v7 != 0)) {
        if (g_engineCleanupOwner == '\0') {
          temp_v11 = 2;
        }
        else {
          temp_v11 = 0;
        }
        *(unsigned int *)(temp_v6 + 0x7f54) = temp_v11;
        FUN_00333dc8(0);
        *(int *)(temp_v6 + 0x436c) = *(int *)(temp_v6 + 0x436c) + 1;
      }
      break;
    case 2:
      if (*(char *)(temp_v6 + 0x7f50) == '\0') {
        temp_v7 = 0;
        padQueryLogicalKey(0,1);
        if (temp_v7 == 0) break;
      }
      FUN_00333dc8(1);
      gameGlobalsSetMenuOpenFlag(0);
      temp_v13 = 0;
      temp_v7 = 3;
      psVar12 = temp_v39;
      *(int *)(temp_v6 + 0x436c) = *(int *)(temp_v6 + 0x436c) + 1;
      temp_v24 = *(short *)(temp_v16 + 0x4564);
      if (temp_v24 != 0) {
        temp_v39[0] = temp_v24;
      }
      temp_v23 = *(short *)(temp_v16 + 0x4566);
      psVar16 = (short *)(temp_v16 + 0x4564);
      if (temp_v24 != 0) {
        temp_v13 = 1;
      }
      do {
        temp_v24 = psVar16[2];
        if (temp_v23 != 0) {
          psVar31 = psVar12 + temp_v13;
          temp_v13 = (unsigned int)(char)((char)temp_v13 + '\x01');
          *psVar31 = temp_v23;
        }
        temp_v23 = psVar16[3];
        if (temp_v24 != 0) {
          psVar31 = psVar12 + temp_v13;
          temp_v13 = (unsigned int)(char)((char)temp_v13 + '\x01');
          *psVar31 = temp_v24;
        }
        temp_v7 = temp_v7 - 1;
        psVar16 = psVar16 + 2;
      } while (temp_v7 != 0);
      temp_v24 = *(short *)(temp_v16 + 0x4572);
      if (temp_v24 != 0) {
        psVar16 = psVar12 + temp_v13;
        temp_v13 = (unsigned int)(char)((char)temp_v13 + '\x01');
        *psVar16 = temp_v24;
      }
      FUN_00371e54(psVar12,temp_v13);
      break;
    case 3:
      FUN_0033449c(0);
      statusDisplayBindUnitRecord(temp_v7,0,0);
      temp_v8 = 0;
      temp_v24 = *(short *)(temp_v16 + 0x4566);
      temp_v13 = (unsigned int)(*(short *)(temp_v16 + 0x4564) != 0);
      temp_v27 = 3;
      psVar12 = (short *)(temp_v16 + 0x4564);
      do {
        if (temp_v24 != 0) {
          temp_v13 = temp_v13 + 1;
        }
        temp_v24 = psVar12[3];
        if (psVar12[2] != 0) {
          temp_v8 = temp_v8 + 1;
        }
        temp_v27 = temp_v27 - 1;
        psVar12 = psVar12 + 2;
      } while (temp_v27 != 0);
      temp_v8 = temp_v13 + temp_v8;
      if (*(short *)(temp_v16 + 0x4572) != 0) {
        temp_v8 = temp_v8 + 1;
      }
      if (0 < temp_v8) {
        temp_v16 = 0;
        temp_v13 = getUnlockedSlotCount(temp_v7);
        if (0 < (int)(temp_v13 - 1)) {
          psVar12 = (short *)(temp_v7 + 0x32);
          if (((temp_v13 & 1) == 0) && (psVar12 = (short *)(temp_v7 + 0x34), *psVar12 == 0)) {
            temp_v16 = 1;
          }
          temp_v24 = psVar12[1];
          temp_v8 = 0;
          for (temp_v27 = (int)(temp_v13 - 1) >> 1; temp_v27 != 0; temp_v27 = temp_v27 - 1) {
            if (temp_v24 == 0) {
              temp_v16 = temp_v16 + 1;
            }
            temp_v24 = psVar12[3];
            if (psVar12[2] == 0) {
              temp_v8 = temp_v8 + 1;
            }
            psVar12 = psVar12 + 2;
          }
          temp_v16 = temp_v16 + temp_v8;
        }
        if ((-1 < (int)(temp_v13 - 1)) && (*(short *)(temp_v7 + (temp_v13 - 1) * 2 + 0x34) == 0)) {
          temp_v16 = temp_v16 + 1;
        }
        if (temp_v16 >= 1) {
          resultSetMode(temp_v6,0xe);
        }
        else {
          resultSetMode(temp_v6,0xf);
        }
      }
      else {
        buttonHelpSetText(0,0xf4f4f4ff);
        temp_v0 = *(char *)((int)*(char *)(temp_v16 + 0x442c) + temp_v6 + 0x74c4);
        if (temp_v0 != '\0') {
          statusPanelClose();
          *(int *)(temp_v6 + 0x436c) = *(int *)(temp_v6 + 0x436c) + 1;
        }
        else {
          *(unsigned int *)(temp_v6 + 0x436c) = 10;
        }
      }
      break;
    case 4:
      temp_v16 = gameGlobalsIsActiveStateFour();
      if (temp_v16 != 0) {
        temp_v16 = btlTalkBustUpGetValue();
        if (temp_v16 == 0) {
          btlTalkBustUpSetDemonTexture(*(unsigned short *)(temp_v7 + 0x62),1);
          btlTalkBustUpSetUnk2F4(1);
        }
        scrScriptProcessStartEntry(*(unsigned int *)(temp_v6 + 0x43ac),7);
        *(int *)(temp_v6 + 0x436c) = *(int *)(temp_v6 + 0x436c) + 1;
      }
      break;
    case 5:
      temp_v7 = scrRunOpcodesStub(*(unsigned int *)(temp_v6 + 0x43ac));
joined_r0x002080f4:
      if (temp_v7 == 2) {
        temp_v7 = 10;
        *(int *)(temp_v6 + 0x436c) = temp_v7;
      }
      break;
    case 10:
      FUN_00333dc8(0);
      FUN_003a62e8(temp_v7);
      if (*(char *)(temp_v16 + 0x4579) == '\0') {
        if (*(char *)(temp_v16 + 0x4578) == '\0') {
          if (*(int *)(temp_v16 + 0x4574) == 1) {
            temp_v0 = *(char *)(temp_v16 + 0x457a);
joined_r0x002075ac:
            if (temp_v0 != '\0') {
              resultSetMode(temp_v6,0x11);
            }
            else {
              statusDownRestartTransition();
              roundObjFinish(temp_v6);
            }
          }
          else {
            resultSetMode(temp_v6,0xd);
          }
        }
        else {
          resultSetMode(temp_v6,0x12);
        }
      }
      else {
        resultSetMode(temp_v6,0x10);
      }
    }
    break;
  case 0xd:
    FUN_002f5064(temp_v6);
    break;
  case 0xe:
    piVar25 = (int *)(temp_v6 + 0x74c0);
    temp_v16 = temp_v6 + *piVar25 * 0x150;
    pcVar26 = (char *)(temp_v16 + 0x442c);
    temp_v7 = gameGetSlotRecord((int)*pcVar26);
    switch(*(unsigned int *)(temp_v6 + 0x436c)) {
    case 0:
      scrScriptProcessStartEntry(*(unsigned int *)(temp_v6 + 0x43ac),5);
      temp_v16 = btlTalkBustupMatchesEntry(*(unsigned short *)(temp_v7 + 0x62));
      if (temp_v16 == 0) {
        btlTalkBustUpSetDemonTexture(*(unsigned short *)(temp_v7 + 0x62),1);
      }
      btlTalkBustUpSetUnk2F4(0);
      temp_v7 = 2;
      *(int *)(temp_v6 + 0x436c) = temp_v7;
      break;
    case 2:
      scrRunOpcodesStub(*(unsigned int *)(temp_v6 + 0x43ac));
      FUN_00371ef4();
      sysPlayVoice(0x1000219);
      *(int *)(temp_v6 + 0x436c) = *(int *)(temp_v6 + 0x436c) + 1;
      break;
    case 3:
      scrRunOpcodesStub(*(unsigned int *)(temp_v6 + 0x43ac));
      temp_v27 = stateHolderStateIsNot4();
      if (temp_v27 != 0) {
        temp_v27 = 0;
        temp_v13 = getUnlockedSlotCount(temp_v7);
        if (0 < (int)temp_v13) {
          do {
            if (*(short *)(temp_v7 + temp_v27 * 2 + 0x34) == 0) {
              partyRecordSetEquippedItemClampRank(temp_v7,*(unsigned short *)(temp_v16 + 0x4564),temp_v27);
              break;
            }
            temp_v27 = temp_v27 + 1;
          } while (temp_v27 < (int)temp_v13);
        }
        temp_v27 = 0;
        *(unsigned short *)(temp_v16 + 0x4564) = 0;
        do {
          if (0 < 7 - temp_v27) {
            temp_v8 = 0;
            temp_v9 = 7 - temp_v27;
            do {
              temp_v10 = temp_v27 + temp_v8;
              if ((*(short *)(pcVar26 + temp_v10 * 2 + 0x138) == 0) &&
                 (*(short *)(pcVar26 + temp_v10 * 2 + 0x13a) != 0)) {
                *(short *)(pcVar26 + temp_v10 * 2 + 0x138) = *(short *)(pcVar26 + temp_v10 * 2 + 0x13a);
                (pcVar26 + temp_v10 * 2 + 0x13a)[0] = '\0';
                (pcVar26 + temp_v10 * 2 + 0x13a)[1] = '\0';
              }
              temp_v9 = temp_v9 - 1;
              temp_v8 = temp_v8 + 1;
            } while (temp_v9 != 0);
          }
          temp_v27 = temp_v27 + 1;
        } while (temp_v27 < 7);
        temp_v8 = 3;
        temp_v24 = *(short *)(temp_v16 + 0x4566);
        temp_v26 = (unsigned int)(*(short *)(temp_v16 + 0x4564) != 0);
        temp_v27 = 0;
        psVar12 = (short *)(temp_v16 + 0x4564);
        do {
          if (temp_v24 != 0) {
            temp_v26 = temp_v26 + 1;
          }
          temp_v24 = psVar12[3];
          if (psVar12[2] != 0) {
            temp_v27 = temp_v27 + 1;
          }
          temp_v8 = temp_v8 - 1;
          psVar12 = psVar12 + 2;
        } while (temp_v8 != 0);
        temp_v27 = temp_v26 + temp_v27;
        if (*(short *)(temp_v16 + 0x4572) != 0) {
          temp_v27 = temp_v27 + 1;
        }
        unitRecomputeDerivedStats(temp_v7);
        if (temp_v27 >= 1) {
          temp_v16 = 0;
          if (0 < (int)(temp_v13 - 1)) {
            psVar12 = (short *)(temp_v7 + 0x32);
            if (((temp_v13 & 1) == 0) && (psVar12 = (short *)(temp_v7 + 0x34), *psVar12 == 0)) {
              temp_v16 = 1;
            }
            temp_v24 = psVar12[1];
            temp_v8 = 0;
            for (temp_v27 = (int)(temp_v13 - 1) >> 1; temp_v27 != 0; temp_v27 = temp_v27 - 1) {
              if (temp_v24 == 0) {
                temp_v16 = temp_v16 + 1;
              }
              temp_v24 = psVar12[3];
              if (psVar12[2] == 0) {
                temp_v8 = temp_v8 + 1;
              }
              psVar12 = psVar12 + 2;
            }
            temp_v16 = temp_v16 + temp_v8;
          }
          if ((-1 < (int)(temp_v13 - 1)) && (*(short *)(temp_v7 + (temp_v13 - 1) * 2 + 0x34) == 0)) {
            temp_v16 = temp_v16 + 1;
          }
          if (temp_v16 >= 1) {
            *(unsigned int *)(temp_v6 + 0x436c) = 2;
          }
          else {
            resultSetMode(temp_v6,0xf);
          }
        }
        else {
          FUN_0034a968();
          buttonHelpSetPreset(0xe2);
          *(int *)(temp_v6 + 0x436c) = *(int *)(temp_v6 + 0x436c) + 1;
          *(unsigned int *)(temp_v6 + 0x7f54) = 2;
          FUN_00333dc8(0);
        }
        saveMarkIdListSeen(temp_v7);
      }
      break;
    case 4:
      if (*(char *)(temp_v6 + 0x7f50) == '\0') {
        temp_v27 = 0;
        padQueryLogicalKey(0,1);
        if (temp_v27 == 0) break;
      }
      obj04Finish();
      buttonHelpSetText(0,0xf4f4f4ff);
      FUN_003a62e8(temp_v7);
      if (*(char *)(temp_v16 + 0x4579) != '\0') {
        resultSetMode(temp_v6,0x10);
      }
      else if (*(char *)(temp_v16 + 0x4578) != '\0') {
        resultSetMode(temp_v6,0x12);
      }
      else if (*(int *)(temp_v16 + 0x4574) != 1) {
        resultSetMode(temp_v6,0xd);
      }
      else if (*(char *)(temp_v16 + 0x457a) != '\0') {
        resultSetMode(temp_v6,0x11);
      }
      else {
        statusDownRestartTransition();
        temp_v7 = roundObjFinish(temp_v6);
        if (temp_v7 != 0) {
          *(int *)(temp_v6 + 0x436c) = *(int *)(temp_v6 + 0x436c) + 1;
        }
      }
      eventQueueAddUniqueIfValid(0x100020e);
      break;
    case 5:
      temp_v7 = gameStateIsNotTransitioning();
      if (temp_v7 != 0) {
        FUN_0033449c(1);
        statusDisplayBindUnitRecord(temp_v6 + *piVar25 * 0x150 + 0x4430,0,0);
        temp_v11 = gameGetSlotRecord((int)*(char *)(temp_v6 + *piVar25 * 0x150 + 0x442c));
        objBInitBlock19D0(temp_v11,0);
        statusPanelSetOpen(1);
        resultSetMode(temp_v6,0xc);
      }
    }
    break;
  case 0xf:
    piVar25 = (int *)(temp_v6 + 0x74c0);
    temp_v7 = temp_v6 + *piVar25 * 0x150;
    pcVar26 = (char *)(temp_v7 + 0x442c);
    temp_v13 = gameGetSlotRecord((int)*pcVar26);
    switch(*(unsigned int *)(temp_v6 + 0x436c)) {
    case 0:
    case 1:
    case 2:
      temp_v7 = btlTalkBustupMatchesEntry(*(unsigned short *)(temp_v13 + 0x62));
      if (temp_v7 == 0) {
        btlTalkBustUpSetDemonTexture(*(unsigned short *)(temp_v13 + 0x62),1);
      }
      btlTalkBustUpSetUnk2F4(*(int *)(temp_v6 + 0x4368) == 0xd);
      scrScriptProcessStartEntry(*(unsigned int *)(temp_v6 + 0x43ac),6);
      statusDownEnterStateSeven();
      FUN_00333dc8(0);
      buttonHelpSetPreset(0x69);
      temp_v7 = 6;
      *(int *)(temp_v6 + 0x436c) = temp_v7;
      break;
    case 3:
      temp_v16 = stateHolderStateIs0xD();
      if (temp_v16 != 0) {
        temp_v9 = 0;
        temp_v8 = 0;
        temp_v16 = getUnlockedSlotCount(temp_v13);
        temp_v27 = FUN_003a7b74();
        if (temp_v27 < temp_v16) {
          partyRecordSetEquippedItemClampRank(temp_v13,*(unsigned short *)(temp_v7 + 0x4564));
        }
        *(unsigned short *)(temp_v7 + 0x4564) = 0;
        do {
          if (0 < 7 - temp_v9) {
            temp_v16 = 0;
            temp_v27 = 7 - temp_v9;
            do {
              temp_v10 = temp_v9 + temp_v16;
              if ((*(short *)(pcVar26 + temp_v10 * 2 + 0x138) == 0) &&
                 (*(short *)(pcVar26 + temp_v10 * 2 + 0x13a) != 0)) {
                *(short *)(pcVar26 + temp_v10 * 2 + 0x138) = *(short *)(pcVar26 + temp_v10 * 2 + 0x13a);
                (pcVar26 + temp_v10 * 2 + 0x13a)[0] = '\0';
                (pcVar26 + temp_v10 * 2 + 0x13a)[1] = '\0';
              }
              temp_v27 = temp_v27 - 1;
              temp_v16 = temp_v16 + 1;
            } while (temp_v27 != 0);
          }
          temp_v9 = temp_v9 + 1;
        } while (temp_v9 < 7);
        temp_v16 = 0;
        temp_v27 = 3;
        temp_v24 = *(short *)(temp_v7 + 0x4566);
        psVar12 = (short *)(temp_v7 + 0x4564);
        if (*(short *)(temp_v7 + 0x4564) != 0) {
          temp_v8 = 1;
        }
        do {
          if (temp_v24 != 0) {
            temp_v8 = temp_v8 + 1;
          }
          temp_v24 = psVar12[3];
          if (psVar12[2] != 0) {
            temp_v16 = temp_v16 + 1;
          }
          temp_v27 = temp_v27 - 1;
          psVar12 = psVar12 + 2;
        } while (temp_v27 != 0);
        temp_v8 = temp_v8 + temp_v16;
        if (*(short *)(temp_v7 + 0x4572) != 0) {
          temp_v8 = temp_v8 + 1;
        }
        if (temp_v8 >= 1) {
          scrScriptProcessStartEntry(*(unsigned int *)(temp_v6 + 0x43ac),6);
          statusDownEnterStateSeven();
          temp_v7 = 6;
        }
        else {
          statusDownEnterState3();
          temp_v7 = *(int *)(temp_v6 + 0x436c) + 1;
        }
        *(int *)(temp_v6 + 0x436c) = temp_v7;
        FUN_00333dc8(0);
        unitRecomputeDerivedStats(temp_v13);
        saveMarkIdListSeen(temp_v13);
      }
      break;
    case 4:
      temp_v16 = messageMainIsIdle();
      if (temp_v16 != 0) {
        if (*(char *)(temp_v6 + 0x7f2c) != '\0') {
          compendiumRegisterPartyDemon(*(unsigned short *)(temp_v13 + 0x62));
          *(unsigned char *)(temp_v6 + 0x7f2c) = 0;
        }
        buttonHelpSetText(0,0xf4f4f4ff);
        if (*(int *)(temp_v6 + 0x4368) != 0xd) {
          FUN_003a62e8(temp_v13);
          if (*(char *)(temp_v7 + 0x4579) != '\0') {
            resultSetMode(temp_v6,0x10);
            break;
          }
          if (*(char *)(temp_v7 + 0x4578) != '\0') {
            resultSetMode(temp_v6,0x12);
            break;
          }
          if (*(int *)(temp_v7 + 0x4574) != 1) {
            resultSetMode(temp_v6,0xd);
            break;
          }
          if (*(char *)(temp_v7 + 0x457a) != '\0') {
            resultSetMode(temp_v6,0x11);
            break;
          }
          statusDownRestartTransition();
          temp_v7 = roundObjFinish(temp_v6);
        }
        else {
          statusDownRestartTransition();
          temp_v7 = roundObjFinish(temp_v6);
        }
        if (temp_v7 != 0) {
          temp_v7 = *(int *)(temp_v6 + 0x436c) + 1;
          *(int *)(temp_v6 + 0x436c) = temp_v7;
        }
      }
      break;
    case 5:
      temp_v7 = gameStateIsNotTransitioning();
      if (temp_v7 != 0) {
        FUN_0033449c(1);
        statusDisplayBindUnitRecord(temp_v6 + *piVar25 * 0x150 + 0x4430,0,0);
        temp_v11 = gameGetSlotRecord((int)*(char *)(temp_v6 + *piVar25 * 0x150 + 0x442c));
        objBInitBlock19D0(temp_v11,0);
        statusPanelSetOpen(1);
        FUN_003a62e8(temp_v13);
        resultSetMode(temp_v6,0xc);
      }
      break;
    case 6:
      scrRunOpcodesStub(*(unsigned int *)(temp_v6 + 0x43ac));
      temp_v7 = stateHolderStateIs8Or10();
      if (temp_v7 != 0) {
        obj04Finish();
        buttonHelpSetPreset(0x9c);
        temp_v7 = 7;
        *(int *)(temp_v6 + 0x436c) = temp_v7;
      }
      break;
    case 7:
      temp_v7 = messageMainIsIdle();
      if (temp_v7 != 0) {
        temp_v7 = FUN_003a7b74();
        temp_v16 = stateHolderCountMinus1();
        if (temp_v7 == temp_v16) {
          temp_v11 = 10;
        }
        else {
          temp_v11 = 9;
        }
        scrScriptProcessStartEntry(*(unsigned int *)(temp_v6 + 0x43a0),temp_v11);
        temp_v7 = 8;
        *(int *)(temp_v6 + 0x436c) = temp_v7;
      }
      break;
    case 8:
      temp_v7 = scrRunOpcodesStub(*(unsigned int *)(temp_v6 + 0x43a0));
      if (temp_v7 == 2) {
        FUN_00333dc8(0);
        temp_v7 = messageGetChoiceResult();
        if (temp_v7 != 0) {
          *(unsigned int *)(temp_v6 + 0x436c) = 6;
          scrScriptProcessStartEntry(*(unsigned int *)(temp_v6 + 0x43ac),6);
          stateHolderEnterState7();
          buttonHelpSetPreset(0x69);
        }
        else {
          FUN_003b0744();
          *(unsigned int *)(temp_v6 + 0x436c) = 3;
          temp_v11 = 0x69;
          buttonHelpSetPreset(temp_v11);
        }
      }
    }
    break;
  case 0x10:
    temp_v27 = temp_v6 + *(int *)(temp_v6 + 0x74c0) * 0x150;
    temp_v7 = gameGetSlotRecord((int)*(char *)(temp_v27 + 0x442c));
    temp_v16 = *(int *)(temp_v6 + 0x436c);
    if (temp_v16 == 10) {
      temp_v7 = asdSoundIsBankHandleLoaded(*(unsigned int *)(temp_v6 + 0x75d8));
      goto joined_r0x002073c8;
    }
    if (9 >= temp_v16) {
      switch(temp_v16) {
      case 0:
        temp_v16 = temp_v7 + 0x34;
        skillChooseRandomFlaggedSlot();
        *(int *)(temp_v6 + 0x75c8) = temp_v16;
        temp_v27 = temp_v7 + 0x34;
        skillRollRandomMutatedSkill(temp_v27,temp_v16,*(unsigned short *)(temp_v7 + 0x62));
        *(int *)(temp_v6 + 0x75cc) = temp_v27;
        if (temp_v27 == 0) {
          temp_v7 = 100;
          *(int *)(temp_v6 + 0x436c) = temp_v7;
          break;
        }
        gameSavedFlagSet((int)(short)temp_v27);
        statusPanelClose();
        temp_v7 = *(int *)(temp_v6 + 0x436c) + 1;
        *(int *)(temp_v6 + 0x436c) = temp_v7;
        break;
      case 1:
        temp_v16 = gameGlobalsIsActiveStateFour();
        if (temp_v16 != 0) {
          temp_v16 = btlTalkBustUpGetValue();
          if (temp_v16 == 0) {
            btlTalkBustUpSetDemonTexture(*(unsigned short *)(temp_v7 + 0x62),1);
            btlTalkBustUpSetUnk2F4(1);
          }
          scrScriptProcessStartEntry(*(unsigned int *)(temp_v6 + 0x43ac),8);
          statusDownOpenList(*(unsigned int *)(temp_v6 + 0x75c8),*(unsigned int *)(temp_v6 + 0x75cc));
          *(int *)(temp_v6 + 0x436c) = *(int *)(temp_v6 + 0x436c) + 1;
          *(unsigned int *)(temp_v6 + 0x437c) = 0;
        }
        break;
      case 2:
        scrRunOpcodesStub(*(unsigned int *)(temp_v6 + 0x43ac));
        if (*(int *)(temp_v6 + 0x437c) >= 0x21) {
          temp_v7 = 0;
          padQueryLogicalKey(0,1);
          if ((temp_v7 != 0) || (temp_v7 = statusDownGetState(), temp_v7 != 0)) {
            temp_v7 = statusDownGetCursorPosition();
            if ((temp_v7 != *(int *)(temp_v6 + 0x75c8)) && (temp_v7 = statusCursorIsAtLast(), temp_v7 == 0)) {
              temp_v11 = 0x100020f;
              eventQueueAddUniqueIfValid(temp_v11);
            }
            else {
              FUN_00333dc8(1);
              obj04Finish();
              buttonHelpSetPreset(0x9c);
              scrScriptProcessStartEntry(*(unsigned int *)(temp_v6 + 0x43a0),7);
              temp_v11 = sysPlayVoice(0x100020e);
              *(unsigned int *)(temp_v6 + 0x75d8) = temp_v11;
              *(unsigned int *)(temp_v6 + 0x436c) = 0x14;
            }
          }
          else {
            temp_v7 = 10;
            padQueryLogicalKey(10,1);
            if (temp_v7 != 0) {
              FUN_00333dc8(1);
              obj04Finish();
              buttonHelpSetPreset(0x9c);
              scrScriptProcessStartEntry(*(unsigned int *)(temp_v6 + 0x43a0),8);
              temp_v11 = sysPlayVoice(0x100020f);
              *(unsigned int *)(temp_v6 + 0x75d8) = temp_v11;
              *(unsigned int *)(temp_v6 + 0x436c) = 0x15;
            }
          }
        }
        break;
      case 3:
        temp_v7 = asdSoundIsBankHandleLoaded(*(unsigned int *)(temp_v6 + 0x75d8));
joined_r0x002073c8:
        if (temp_v7 == 0) {
          temp_v7 = *(int *)(temp_v6 + 0x436c) + 1;
          *(int *)(temp_v6 + 0x436c) = temp_v7;
        }
        break;
      case 4:
        temp_v16 = messageMainIsIdle();
        if (temp_v16 != 0) {
          FUN_00333dc8(1);
          scrScriptProcessStartEntry(*(unsigned int *)(temp_v6 + 0x43ac),10);
          FUN_0015f490(*(unsigned short *)(temp_v7 + 0x62),9,1,0);
          temp_v7 = *(int *)(temp_v6 + 0x436c) + 1;
          *(int *)(temp_v6 + 0x436c) = temp_v7;
        }
        break;
      case 5:
        temp_v7 = scrRunOpcodesStub(*(unsigned int *)(temp_v6 + 0x43ac));
        if (temp_v7 == 2) {
          statusDownEnterState11(1);
          eventQueueAddUnique(0x100021a);
          temp_v7 = *(int *)(temp_v6 + 0x436c) + 1;
          *(int *)(temp_v6 + 0x436c) = temp_v7;
        }
        break;
      case 6:
        temp_v16 = stateHolderStateIs0x12();
        if (temp_v16 != 0) {
          FUN_00333dc8(0);
          *(short *)(temp_v7 + *(int *)(temp_v6 + 0x75c8) * 2 + 0x34) =
               (short)*(unsigned int *)(temp_v6 + 0x75cc);
          statusCommitSelectedSkills(temp_v7 + 0x34);
          temp_v7 = 99;
          *(int *)(temp_v6 + 0x436c) = temp_v7;
        }
      }
    }
    else if (temp_v16 != 0x15) {
      if (temp_v16 < 0x15) {
        if (temp_v16 != 0xb) {
          if (temp_v16 != 0xc) {
            if ((temp_v16 == 0x14) &&
               (temp_v7 = scrRunOpcodesStub(*(unsigned int *)(temp_v6 + 0x43a0)), temp_v7 == 2)) {
              FUN_00333dc8(0);
              temp_v7 = messageGetChoiceResult();
              if (temp_v7 == 0) {
                *(unsigned int *)(temp_v6 + 0x436c) = 3;
                temp_v11 = 0x67;
              }
              else {
                *(unsigned int *)(temp_v6 + 0x436c) = 10;
                temp_v11 = 0x67;
              }
              buttonHelpSetPreset(temp_v11);
            }
          }
          else {
            temp_v7 = scrRunOpcodesStub(*(unsigned int *)(temp_v6 + 0x43ac));
            if ((temp_v7 == 2) && (temp_v7 = stateHolderStateIs0x12(), temp_v7 != 0)) {
              FUN_00333dc8(0);
              temp_v7 = 100;
              *(int *)(temp_v6 + 0x436c) = temp_v7;
            }
          }
        }
        else {
          temp_v16 = messageMainIsIdle();
          if (temp_v16 != 0) {
            FUN_00333dc8(1);
            scrScriptProcessStartEntry(*(unsigned int *)(temp_v6 + 0x43ac),0xb);
            FUN_0015f490(*(unsigned short *)(temp_v7 + 0x62),1,1,0);
            statusDownEnterState11(0);
            temp_v7 = *(int *)(temp_v6 + 0x436c) + 1;
            *(int *)(temp_v6 + 0x436c) = temp_v7;
          }
        }
      }
      else if (temp_v16 != 0x16) {
        if (temp_v16 == 99) {
          temp_v7 = 100;
          *(int *)(temp_v6 + 0x436c) = temp_v7;
          break;
        }
        if (temp_v16 == 100) {
          FUN_00333dc8(0);
          unitRecomputeDerivedStats(temp_v7);
          if (*(char *)(temp_v27 + 0x4578) != '\0') {
            resultSetMode(temp_v6,0x12);
            break;
          }
          if (*(int *)(temp_v27 + 0x4574) == 1) {
            temp_v0 = *(char *)(temp_v27 + 0x457a);
            goto joined_r0x002075ac;
          }
          buttonHelpSetTextVisible(0);
          resultSetMode(temp_v6,0xd);
        }
      }
    }
    else {
      temp_v7 = scrRunOpcodesStub(*(unsigned int *)(temp_v6 + 0x43a0));
      if (temp_v7 == 2) {
        FUN_00333dc8(0);
        temp_v7 = messageGetChoiceResult();
        if (temp_v7 != 0) {
          *(unsigned int *)(temp_v6 + 0x436c) = 2;
          scrScriptProcessStartEntry(*(unsigned int *)(temp_v6 + 0x43ac),8);
          temp_v11 = 0x6a;
          buttonHelpSetPreset(temp_v11);
          break;
        }
        *(unsigned int *)(temp_v6 + 0x436c) = 10;
        temp_v11 = 0x67;
        buttonHelpSetPreset(temp_v11);
      }
    }
    break;
  case 0x11:
    temp_v7 = gameGetSlotRecord((int)*(char *)(temp_v6 + *(int *)(temp_v6 + 0x74c0) * 0x150 + 0x442c));
    temp_v16 = *(int *)(temp_v6 + 0x436c);
    if (temp_v16 == 0) {
      temp_v11 = characterPickRandomEntryValue(temp_v7);
      *(unsigned int *)(temp_v6 + 0x75d0) = temp_v11;
      statusPanelClose();
      statusDownRestartTransition();
      temp_v7 = *(int *)(temp_v6 + 0x436c) + 1;
      *(int *)(temp_v6 + 0x436c) = temp_v7;
      break;
    }
    if (temp_v16 != 1) {
      if ((temp_v16 == 2) && (temp_v7 = scrRunOpcodesStub(*(unsigned int *)(temp_v6 + 0x43ac)), temp_v7 == 2)) {
        statusDownRestartTransition();
        roundObjFinish(temp_v6);
      }
    }
    else {
      temp_v16 = gameGlobalsIsActiveStateFour();
      if ((temp_v16 != 0) && (temp_v16 = FUN_002effbc(), temp_v16 != 0)) {
        temp_v16 = btlTalkBustUpGetValue();
        if (temp_v16 == 0) {
          btlTalkBustUpSetDemonTexture(*(unsigned short *)(temp_v7 + 0x62),1);
          btlTalkBustUpSetUnk2F4(1);
        }
        temp_v11 = *(unsigned int *)(temp_v6 + 0x43ac);
        temp_v22 = 0xd;
        scrScriptProcessStartEntry(temp_v11,temp_v22);
        temp_v7 = *(int *)(temp_v6 + 0x436c) + 1;
        *(int *)(temp_v6 + 0x436c) = temp_v7;
      }
    }
    break;
  case 0x12:
    FUN_0026cbb8(temp_v6);
    break;
  case 0x13:
    switch(*(unsigned int *)(temp_v6 + 0x436c)) {
    case 0:
      temp_v7 = gameFlagIsSet(0x408);
      if (temp_v7 == 0) {
        temp_v7 = 4;
      }
      else {
        temp_v7 = gameGetPlayerData();
        entryTableResetAndInit(0x18,((unsigned int)*(unsigned short *)(temp_v7 + 0x62) -
                          (unsigned int)*(unsigned short *)(temp_v6 + *(int *)(temp_v6 + 0x74c0) * 0x150 + 0x4492)) * 10
                     ,0xffffffff,0);
        uiSpriteSetKeyframe(temp_v6 + 0x6b0,0);
        temp_v7 = *(int *)(temp_v6 + 0x436c) + 1;
      }
      *(int *)(temp_v6 + 0x436c) = temp_v7;
    case 1:
      if (*(char *)(temp_v6 + 0x7f50) != '\0') {
        engineGetFloatTableValue(temp_v6 + 0x7f40,0);
      }
      uiSpriteAdvanceAnimation(temp_v6 + 0x6b0);
      if (*(char *)(temp_v6 + 0x73a) != '\0') {
        *(int *)(temp_v6 + 0x436c) = *(int *)(temp_v6 + 0x436c) + 1;
        temp_v11 = sysPlayVoice(0x100021d);
        *(unsigned int *)(temp_v6 + 0x7e44) = temp_v11;
        *(unsigned char *)(temp_v6 + 0x7e49) = 1;
      }
      break;
    case 2:
      temp_v7 = gameSaveGetPoints();
      temp_v13 = temp_v7 - *(int *)(temp_v6 + 0x7e38);
      temp_v12 = (float)__aeabi_ul2f(temp_v13 * 0x1000,temp_v13 >> 0x14);
      if (*(char *)(temp_v6 + 0x7f50) == '\0') {
        temp_v34 = 1.0f;
      }
      else {
        engineGetFloatTableValue(temp_v6 + 0x7f40,0);
      }
      puVar29 = (unsigned int *)(temp_v6 + 0x7e3c);
      temp_v33 = (float)VectorUnsignedToFloat(*puVar29,(unsigned char)(in_fpscr >> 0x16) & 3);
      temp_v13 = VectorFloatToUnsigned(temp_v12 / (20.0f / temp_v34) + temp_v33,3);
      *puVar29 = temp_v13;
      temp_v13 = gameSaveGetPoints();
      temp_v26 = *puVar29;
      temp_v32 = temp_v13 * 0x1000 <= temp_v26;
      if (-(temp_v13 >> 0x14) < (unsigned int)temp_v32) {
        temp_v7 = gameSaveGetPoints(-((temp_v13 >> 0x14) + (unsigned int)!temp_v32),temp_v26 + temp_v13 * -0x1000);
        *puVar29 = temp_v7 << 0xc;
        if (*(char *)(temp_v6 + 0x7e49) != '\0') {
          soundApplyValueOrStop(*(unsigned int *)(temp_v6 + 0x7e44),0);
          *(unsigned char *)(temp_v6 + 0x7e49) = 0;
        }
      }
      if (*(char *)(temp_v6 + 0x7f50) != '\0') {
        *(unsigned int *)(temp_v6 + 0x436c) = 5;
        soundApplyValueOrStop(*(unsigned int *)(temp_v6 + 0x7e44),0);
        temp_v7 = gameSaveGetPoints();
        *puVar29 = temp_v7 << 0xc;
      }
      else {
        temp_v7 = 0;
        padQueryLogicalKey(0,1);
        if (temp_v7 != 0) {
          if (*(char *)(temp_v6 + 0x7e49) != '\0') {
            soundApplyValueOrStop(*(unsigned int *)(temp_v6 + 0x7e44),0);
            *(unsigned char *)(temp_v6 + 0x7e49) = 0;
          }
          temp_v7 = gameSaveGetPoints();
          *puVar29 = temp_v7 << 0xc;
          uiSpriteSetKeyframe(temp_v6 + 0x6b0,1,0);
          temp_v7 = *(int *)(temp_v6 + 0x436c) + 1;
          *(int *)(temp_v6 + 0x436c) = temp_v7;
        }
      }
      break;
    case 3:
      if (*(char *)(temp_v6 + 0x7f50) != '\0') {
        engineGetFloatTableValue(temp_v6 + 0x7f40,0);
      }
      temp_v7 = uiSpriteAdvanceAnimation(temp_v6 + 0x6b0);
      if (temp_v7 != 0) {
        temp_v7 = *(int *)(temp_v6 + 0x436c) + 1;
        *(int *)(temp_v6 + 0x436c) = temp_v7;
      }
      break;
    case 4:
      temp_v7 = messageMainIsIdle();
      if (temp_v7 != 0) {
        piVar25 = (int *)(temp_v6 + 0x74c0);
        temp_v7 = *piVar25;
        *piVar25 = temp_v7 + 1;
        if (*(int *)(temp_v6 + 0x74bc) == temp_v7 + 1) {
          resultSetMode(temp_v6,0x17);
          break;
        }
        temp_v7 = gameGetSlotTable();
        temp_v27 = 0;
        temp_v16 = 0x19;
        pcVar26 = (char *)(temp_v7 + 0x1c88);
        do {
          if ((-1 < *pcVar26) && (*(char *)(temp_v6 + *pcVar26 * 0x28 + 0x78ba) != '\0')) {
            temp_v27 = temp_v27 + 1;
          }
          temp_v16 = temp_v16 - 1;
          pcVar26 = pcVar26 + 1;
        } while (temp_v16 != 0);
        if (temp_v27 >= 1) {
          gameGlobalsSetSceneState(6);
          FUN_0033449c(1);
          statusDisplayBindUnitRecord(temp_v6 + *piVar25 * 0x150 + 0x4430,0,0);
          temp_v11 = gameGetSlotRecord((int)*(char *)(temp_v6 + *piVar25 * 0x150 + 0x442c));
          objBInitBlock19D0(temp_v11,0);
          statusPanelSetOpen(1);
          resultSetMode(temp_v6,0xc);
        }
        else {
          temp_v13 = (int)*(char *)(temp_v6 + *piVar25 * 0x150 + 0x442c) - 0x19;
          if ((int)temp_v13 < 0) {
            temp_v13 = 0;
          }
          temp_v13 = temp_v13 & 0xffff;
          partyGetSlotPreferredFirst(temp_v13);
          gameGlobalsSetSceneState(7);
          FUN_0033449c(1);
          statusRequestUnitDetails((const UnitCategoryRecord*)(temp_v6 + *piVar25 * 0x150 + 0x4430),0,0);
          FUN_0037e12c(temp_v13,0);
          statusPanelSetOpen(1);
          resultSetMode(temp_v6,0x14);
        }
      }
      break;
    case 5:
      temp_v7 = 0;
      padQueryLogicalKey(0,1);
      if ((temp_v7 != 0) || (*(int *)(temp_v6 + 0x437c) >= 0xb)) {
        temp_v7 = 3;
        *(int *)(temp_v6 + 0x436c) = temp_v7;
      }
    }
    break;
  case 0x14:
    temp_v7 = temp_v6 + *(int *)(temp_v6 + 0x74c0) * 0x150;
    temp_v13 = (int)*(char *)(temp_v7 + 0x442c) - 0x19;
    if ((int)temp_v13 < 0) {
      temp_v13 = 0;
    }
    temp_v13 = temp_v13 & 0xffff;
    partyGetSlotPreferredFirst();
    switch(*(unsigned int *)(temp_v6 + 0x436c)) {
    case 0:
      btlTalkBustUpCreate();
      FUN_00333dc8(1);
      gameGlobalsSetMenuOpenFlag(1);
      temp_v26 = (unsigned int)*(unsigned short *)(temp_v13 + 300);
      dataTable25FindById(temp_v26);
      libc_strcpy(&temp_v41,temp_v26);
      scrSetStringSlot(8,&temp_v41);
      temp_v11 = demonGetRaceLabel(*(unsigned short *)(temp_v13 + 0x62),0);
      libc_strcpy(&temp_v41,temp_v11);
      scrSetStringSlot(0x10,&temp_v41);
      temp_v26 = (unsigned int)*(unsigned short *)(temp_v13 + 0x62);
      nkmBaseGetRecord();
      temp_v0 = *(char *)(temp_v26 + 0x38);
      temp_v11 = dataTableGet(0x25,0);
      pcVar26 = (char *)dataTableGetEntries();
      temp_v26 = dataTableGetCount(temp_v11);
      temp_v29 = 0;
      if (temp_v26 != 0) {
        do {
          if (*pcVar26 == temp_v0) goto LAB_00207d0c;
          temp_v29 = temp_v29 + 1;
          pcVar26 = pcVar26 + 0x20;
          if (temp_v29 >= temp_v26) break;
        } while( 1 );
      }
      pcVar26 = (char *)0x0;
LAB_00207d0c:
      sprintf((char *)&temp_v49,"battle/DevilMsg/%s.mbm",pcVar26 + 1);
      ppcVar15 = &temp_v49;
      asdLoadFileSyncDefault();
      *(char ***)(temp_v6 + 0x43b0) = ppcVar15;
      temp_v11 = *(unsigned int *)(temp_v6 + 0x43a8);
      scrScriptProcessCreate(temp_v11,ppcVar15);
      *(unsigned int *)(temp_v6 + 0x43ac) = temp_v11;
      temp_v16 = (unsigned int)*(unsigned short *)(temp_v13 + 100) - (unsigned int)*(unsigned short *)(temp_v7 + 0x4494);
      *(int *)(temp_v6 + 0x7538) = temp_v16;
      entryTableResetAndInit(0x18,temp_v16,0xffffffff,0);
      temp_v16 = 0;
      temp_v27 = 0;
      *(int *)(temp_v6 + 0x436c) = *(int *)(temp_v6 + 0x436c) + 1;
      temp_v8 = 3;
      DAT_00588c41 = '\0';
      temp_v24 = *(short *)(temp_v7 + 0x4566);
      psVar12 = (short *)(temp_v7 + 0x4564);
      if (*(short *)(temp_v7 + 0x4564) != 0) {
        temp_v16 = 1;
      }
      do {
        if (temp_v24 != 0) {
          temp_v16 = temp_v16 + 1;
        }
        temp_v24 = psVar12[3];
        if (psVar12[2] != 0) {
          temp_v27 = temp_v27 + 1;
        }
        temp_v8 = temp_v8 - 1;
        psVar12 = psVar12 + 2;
      } while (temp_v8 != 0);
      temp_v16 = temp_v16 + temp_v27;
      if (*(short *)(temp_v7 + 0x4572) != 0) {
        temp_v16 = temp_v16 + 1;
      }
      if (0 < temp_v16) {
        DAT_00588c41 = '\x01';
      }
    case 1:
      temp_v7 = FUN_0022e750();
      if ((temp_v7 != 0) && (temp_v7 = scrScriptProcessStartEntry(*(unsigned int *)(temp_v6 + 0x43a0),2), temp_v7 != 0)) {
        if (DAT_00588c41 == '\0') {
          *(unsigned int *)(temp_v6 + 0x7f54) = 2;
        }
        else {
          *(unsigned int *)(temp_v6 + 0x7f54) = 0;
        }
        FUN_00333dc8(0);
        temp_v7 = *(int *)(temp_v6 + 0x436c) + 1;
        *(int *)(temp_v6 + 0x436c) = temp_v7;
      }
      break;
    case 2:
      if (*(char *)(temp_v6 + 0x7f50) == '\0') {
        temp_v16 = 0;
        padQueryLogicalKey(0,1);
        if (temp_v16 == 0) break;
      }
      FUN_00333dc8(1);
      gameGlobalsSetMenuOpenFlag(0);
      temp_v16 = 3;
      psVar12 = (short *)&temp_v41;
      *(int *)(temp_v6 + 0x436c) = *(int *)(temp_v6 + 0x436c) + 1;
      temp_v24 = *(short *)(temp_v7 + 0x4564);
      if (temp_v24 != 0) {
        temp_v41 = romwright_piece_2_2((*(unsigned short *)((unsigned char *)&temp_v41 + 2)),temp_v24);
      }
      temp_v23 = *(short *)(temp_v7 + 0x4566);
      temp_v13 = (unsigned int)(temp_v24 != 0);
      psVar16 = (short *)(temp_v7 + 0x4564);
      do {
        temp_v24 = psVar16[2];
        if (temp_v23 != 0) {
          psVar31 = psVar12 + temp_v13;
          temp_v13 = (unsigned int)(char)((char)temp_v13 + '\x01');
          *psVar31 = temp_v23;
        }
        temp_v23 = psVar16[3];
        if (temp_v24 != 0) {
          psVar31 = psVar12 + temp_v13;
          temp_v13 = (unsigned int)(char)((char)temp_v13 + '\x01');
          *psVar31 = temp_v24;
        }
        temp_v16 = temp_v16 - 1;
        psVar16 = psVar16 + 2;
      } while (temp_v16 != 0);
      temp_v24 = *(short *)(temp_v7 + 0x4572);
      if (temp_v24 != 0) {
        psVar16 = psVar12 + temp_v13;
        temp_v13 = (unsigned int)(char)((char)temp_v13 + '\x01');
        *psVar16 = temp_v24;
      }
      FUN_00371e54(psVar12,temp_v13);
      break;
    case 3:
      FUN_0033449c(0);
      statusRequestUnitDetails((const UnitCategoryRecord*)temp_v13,0,0);
      temp_v16 = 0;
      temp_v24 = *(short *)(temp_v7 + 0x4566);
      temp_v26 = (unsigned int)(*(short *)(temp_v7 + 0x4564) != 0);
      temp_v27 = 3;
      psVar12 = (short *)(temp_v7 + 0x4564);
      do {
        if (temp_v24 != 0) {
          temp_v26 = temp_v26 + 1;
        }
        temp_v24 = psVar12[3];
        if (psVar12[2] != 0) {
          temp_v16 = temp_v16 + 1;
        }
        temp_v27 = temp_v27 - 1;
        psVar12 = psVar12 + 2;
      } while (temp_v27 != 0);
      temp_v16 = temp_v26 + temp_v16;
      if (*(short *)(temp_v7 + 0x4572) != 0) {
        temp_v16 = temp_v16 + 1;
      }
      if (0 >= temp_v16) {
        buttonHelpSetText(0,0xf4f4f4ff);
        temp_v0 = *(char *)((int)*(char *)(temp_v7 + 0x442c) + temp_v6 + 0x74c4);
        if (temp_v0 != '\0') {
          statusPanelClose();
          *(int *)(temp_v6 + 0x436c) = *(int *)(temp_v6 + 0x436c) + 1;
        }
        else {
          *(unsigned int *)(temp_v6 + 0x436c) = 10;
        }
        break;
      }
      temp_v26 = (unsigned int)(*(short *)(temp_v13 + 0x34) == 0);
      temp_v7 = 3;
      temp_v24 = *(short *)(temp_v13 + 0x36);
      temp_v16 = 0;
      psVar12 = (short *)(temp_v13 + 0x34);
      do {
        if (temp_v24 == 0) {
          temp_v26 = temp_v26 + 1;
        }
        temp_v24 = psVar12[3];
        if (psVar12[2] == 0) {
          temp_v16 = temp_v16 + 1;
        }
        temp_v7 = temp_v7 - 1;
        psVar12 = psVar12 + 2;
      } while (temp_v7 != 0);
      temp_v16 = temp_v26 + temp_v16;
      if (*(short *)(temp_v13 + 0x42) == 0) {
        temp_v16 = temp_v16 + 1;
      }
      if (0 < temp_v16) {
        resultSetMode(temp_v6,0x15);
      }
      break;
    case 4:
      temp_v7 = gameGlobalsIsActiveStateFour();
      if (temp_v7 != 0) {
        temp_v7 = btlTalkBustUpGetValue();
        if (temp_v7 == 0) {
          btlTalkBustUpSetDemonTexture(*(unsigned short *)(temp_v13 + 0x62),1);
          btlTalkBustUpSetUnk2F4(1);
        }
        temp_v22 = 7;
        temp_v11 = *(unsigned int *)(temp_v6 + 0x43ac);
        scrScriptProcessStartEntry(temp_v11,temp_v22);
        temp_v7 = *(int *)(temp_v6 + 0x436c) + 1;
        *(int *)(temp_v6 + 0x436c) = temp_v7;
      }
      break;
    case 5:
      temp_v7 = scrRunOpcodesStub(*(unsigned int *)(temp_v6 + 0x43ac));
      goto joined_r0x002080f4;
    case 10:
      FUN_00333dc8(0);
      statusDownRestartTransition();
      roundObjFinish(temp_v6);
    }
    break;
  case 0x15:
    temp_v7 = temp_v6 + *(int *)(temp_v6 + 0x74c0) * 0x150;
    pcVar26 = (char *)(temp_v7 + 0x442c);
    temp_v13 = (int)*pcVar26 - 0x19;
    if ((int)temp_v13 < 0) {
      temp_v13 = 0;
    }
    temp_v13 = temp_v13 & 0xffff;
    partyGetSlotPreferredFirst();
    switch(*(unsigned int *)(temp_v6 + 0x436c)) {
    case 0:
      scrScriptProcessStartEntry(*(unsigned int *)(temp_v6 + 0x43ac),5);
      temp_v7 = 2;
      *(int *)(temp_v6 + 0x436c) = temp_v7;
      break;
    case 2:
      scrRunOpcodesStub(*(unsigned int *)(temp_v6 + 0x43ac));
      FUN_00371ef4();
      sysPlayVoice(0x1000219);
      temp_v7 = *(int *)(temp_v6 + 0x436c) + 1;
      *(int *)(temp_v6 + 0x436c) = temp_v7;
      break;
    case 3:
      scrRunOpcodesStub(*(unsigned int *)(temp_v6 + 0x43ac));
      temp_v16 = stateHolderStateIsNot4();
      if (temp_v16 != 0) {
        temp_v16 = 0;
        temp_v27 = 0;
        do {
          if (*(short *)(temp_v13 + temp_v16 * 2 + 0x34) == 0) {
            *(unsigned short *)(temp_v13 + temp_v16 * 2 + 0x34) = *(unsigned short *)(temp_v7 + 0x4564);
            break;
          }
          temp_v16 = temp_v16 + 1;
        } while (temp_v16 < 8);
        temp_v16 = 0;
        *(unsigned short *)(temp_v7 + 0x4564) = 0;
        do {
          if (0 < 7 - temp_v16) {
            temp_v8 = 0;
            temp_v9 = 7 - temp_v16;
            do {
              temp_v10 = temp_v16 + temp_v8;
              if ((*(short *)(pcVar26 + temp_v10 * 2 + 0x138) == 0) &&
                 (*(short *)(pcVar26 + temp_v10 * 2 + 0x13a) != 0)) {
                *(short *)(pcVar26 + temp_v10 * 2 + 0x138) = *(short *)(pcVar26 + temp_v10 * 2 + 0x13a);
                (pcVar26 + temp_v10 * 2 + 0x13a)[0] = '\0';
                (pcVar26 + temp_v10 * 2 + 0x13a)[1] = '\0';
              }
              temp_v9 = temp_v9 - 1;
              temp_v8 = temp_v8 + 1;
            } while (temp_v9 != 0);
          }
          temp_v16 = temp_v16 + 1;
        } while (temp_v16 < 7);
        temp_v16 = 0;
        temp_v8 = 3;
        temp_v24 = *(short *)(temp_v7 + 0x4566);
        psVar12 = (short *)(temp_v7 + 0x4564);
        if (*(short *)(temp_v7 + 0x4564) != 0) {
          temp_v27 = 1;
        }
        do {
          if (temp_v24 != 0) {
            temp_v27 = temp_v27 + 1;
          }
          temp_v24 = psVar12[3];
          if (psVar12[2] != 0) {
            temp_v16 = temp_v16 + 1;
          }
          temp_v8 = temp_v8 - 1;
          psVar12 = psVar12 + 2;
        } while (temp_v8 != 0);
        temp_v27 = temp_v27 + temp_v16;
        if (*(short *)(temp_v7 + 0x4572) != 0) {
          temp_v27 = temp_v27 + 1;
        }
        unitRecomputeDerivedStats(temp_v13);
        if (temp_v27 >= 1) {
          temp_v26 = (unsigned int)(*(short *)(temp_v13 + 0x34) == 0);
          temp_v24 = *(short *)(temp_v13 + 0x36);
          temp_v7 = 3;
          temp_v16 = 0;
          psVar12 = (short *)(temp_v13 + 0x34);
          do {
            if (temp_v24 == 0) {
              temp_v26 = temp_v26 + 1;
            }
            temp_v24 = psVar12[3];
            if (psVar12[2] == 0) {
              temp_v16 = temp_v16 + 1;
            }
            temp_v7 = temp_v7 - 1;
            psVar12 = psVar12 + 2;
          } while (temp_v7 != 0);
          temp_v16 = temp_v26 + temp_v16;
          if (*(short *)(temp_v13 + 0x42) == 0) {
            temp_v16 = temp_v16 + 1;
          }
          if (0 >= temp_v16) {
            saveMarkIdListSeen(temp_v13);
            break;
          }
          *(unsigned int *)(temp_v6 + 0x436c) = 2;
          saveMarkIdListSeen(temp_v13);
          break;
        }
        FUN_0034a968();
        buttonHelpSetPreset(0xe2);
        *(int *)(temp_v6 + 0x436c) = *(int *)(temp_v6 + 0x436c) + 1;
        *(unsigned int *)(temp_v6 + 0x7f54) = 2;
        temp_v26 = dataTable0aSub0GetValueById(*(unsigned short *)(temp_v13 + 300));
        if ((temp_v26 != 0) && (temp_v16 = recordContainsPairedId(temp_v13,temp_v26), temp_v16 != 0)) {
          temp_v44 = *(int *)(temp_v13 + 0x40);
          temp_v30 = *(unsigned int *)(temp_v13 + 0x34);
          temp_v16 = temp_v44;
          temp_v42 = (unsigned int)*(unsigned char **)(temp_v13 + 0x38);
          temp_v43 = (char *)*(int *)(temp_v13 + 0x3c);
          *(unsigned int *)(temp_v13 + 0x34) = 0;
          *(unsigned int *)(temp_v13 + 0x38) = 0;
          *(unsigned int *)(temp_v13 + 0x3c) = 0;
          *(unsigned int *)(temp_v13 + 0x40) = 0;
          (*(unsigned short *)((unsigned char *)&temp_v41 + 0)) = (unsigned short)temp_v30;
          temp_v29 = temp_v30 & 0xffff;
          if (temp_v29 != temp_v26 && temp_v29 != 0) {
            *(unsigned short *)(temp_v13 + 0x34) = (unsigned short)temp_v41;
          }
          (*(unsigned short *)((unsigned char *)&temp_v41 + 2)) = (unsigned short)(temp_v30 >> 0x10);
          temp_v29 = (unsigned int)(temp_v29 != temp_v26 && temp_v29 != 0);
          temp_v27 = 3;
          puVar36 = (unsigned short *)&temp_v41;
          do {
            temp_v14 = puVar36[2];
            if (temp_v26 != (*(unsigned short *)((unsigned char *)&temp_v41 + 2)) && (*(unsigned short *)((unsigned char *)&temp_v41 + 2)) != 0) {
              temp_v8 = temp_v29 * 2;
              temp_v29 = temp_v29 + 1;
              *(unsigned short *)(temp_v13 + temp_v8 + 0x34) = (*(unsigned short *)((unsigned char *)&temp_v41 + 2));
            }
            (*(unsigned short *)((unsigned char *)&temp_v41 + 2)) = puVar36[3];
            if (temp_v26 != temp_v14 && temp_v14 != 0) {
              temp_v8 = temp_v29 * 2;
              temp_v29 = temp_v29 + 1;
              *(unsigned short *)(temp_v13 + temp_v8 + 0x34) = temp_v14;
            }
            temp_v27 = temp_v27 - 1;
            puVar36 = puVar36 + 2;
          } while (temp_v27 != 0);
          (*(unsigned short *)((unsigned char *)&temp_v44 + 2)) = (unsigned short)((unsigned int)temp_v44 >> 0x10);
          if (((*(unsigned short *)((unsigned char *)&temp_v44 + 2)) != temp_v26) && ((*(unsigned short *)((unsigned char *)&temp_v44 + 2)) != 0)) {
            temp_v27 = temp_v29 * 2;
            temp_v29 = temp_v29 + 1;
            *(unsigned short *)(temp_v13 + temp_v27 + 0x34) = (*(unsigned short *)((unsigned char *)&temp_v44 + 2));
          }
          *(short *)(temp_v13 + temp_v29 * 2 + 0x34) = (short)temp_v26;
          temp_v41 = temp_v30;
          temp_v44 = temp_v16;
          temp_v16 = statusDownGetCursorPosition();
          statusReplaceSkills(reinterpret_cast<const u16 *>(temp_v13 + 0x34),8);
          statusDownSelectListIndex(temp_v16 - 1);
        }
        temp_v11 = *(unsigned int *)(temp_v13 + 0x38);
        temp_v22 = *(unsigned int *)(temp_v13 + 0x3c);
        temp_v25 = *(unsigned int *)(temp_v13 + 0x40);
        *(unsigned int *)(temp_v7 + 0x4564) = *(unsigned int *)(temp_v13 + 0x34);
        *(unsigned int *)(temp_v7 + 0x4568) = temp_v11;
        *(unsigned int *)(temp_v7 + 0x456c) = temp_v22;
        *(unsigned int *)(temp_v7 + 0x4570) = temp_v25;
        FUN_00333dc8(0);
        saveMarkIdListSeen(temp_v13);
      }
      break;
    case 4:
      if (*(char *)(temp_v6 + 0x7f50) == '\0') {
        temp_v7 = 0;
        padQueryLogicalKey(0,1);
        if (temp_v7 == 0) break;
      }
      obj04Finish();
      buttonHelpSetText(0,0xf4f4f4ff);
      statusDownRestartTransition();
      temp_v7 = roundObjFinish(temp_v6);
      if (temp_v7 != 0) {
        *(int *)(temp_v6 + 0x436c) = *(int *)(temp_v6 + 0x436c) + 1;
      }
      temp_v11 = 0x100020e;
      eventQueueAddUniqueIfValid(temp_v11);
      break;
    case 5:
      temp_v7 = gameStateIsNotTransitioning();
      if (temp_v7 != 0) {
        FUN_0033449c(1);
        statusRequestUnitDetails((const UnitCategoryRecord*)(temp_v6 + *(int *)(temp_v6 + 0x74c0) * 0x150 + 0x4430),0,0);
        FUN_0037e12c(temp_v13,0);
        statusPanelSetOpen(1);
        resultSetMode(temp_v6,0x14);
      }
    }
    break;
  case 0x16:
    temp_v7 = scrRunOpcodesStub(*(unsigned int *)(temp_v6 + 0x43a0));
    if (temp_v7 == 2) {
      buttonHelpSetTextVisible(0);
      buttonHelpTransitionPresetFlags(3);
      *(unsigned int *)(temp_v6 + 0x4364) = 0x17;
    }
    break;
  case 0x18:
    temp_v7 = aocDataBlockHasEntries();
    if (temp_v7 != 0) {
      resultSetMode(temp_v6,0x17);
    }
  }
  *(int *)(temp_v6 + 0x437c) = *(int *)(temp_v6 + 0x437c) + 1;
  return 0;
}

} /* extern "C" */
