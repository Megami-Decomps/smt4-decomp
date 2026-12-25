/* NON_MATCHING: romwright 0.5.0 decompilation of `FUN_004cbd70` (_code @ 0x4cbd70, 0x5d4 bytes) from smt4a.cxi.
 * build.py compiles it with the retail compiler and objdiff compares it with the retail bytes: remove this marker once it matches. */
#include "romwright_types.h"
#include "gamedata/GameFlags.h"

extern "C" {

int FUN_0015f490(...);
int eventQueueAddUnique(...);
int statusCommitSelectedSkills(...);
int statusDownEnterState11(...);
int partyRecordSetEquippedItemClampRank(...);

int padQueryLogicalKey(...);
int eventQueueAddUniqueIfValid(...);
int buttonHelpSetPreset(...);
int buttonHelpSetText(int, unsigned int);
int scrRunOpcodesStub(...);
int gameSavedFlagSet(int);
int scrScriptProcessStartEntry(...);
int statusDownRestartTransition(void);
int FUN_00333dc8(...);
int btlTalkBustUpSetDemonTexture(int, int);
int obj04Finish(void);
int btlTalkBustUpSetUnk2F4(int);
int statusDownOpenList(int, int);
int countersAddSaturating(int, int);
int unitRecomputeDerivedStats(int);

/* stack frame of param_1: 1 slot(s), 4 byte(s) */
typedef struct {
    unsigned int sp20; /* 0x20: local_20 */
} param_1_stack;

/* Supplied declaration required: padQueryLogicalKey. */
/* Supplied declaration required: FUN_0015f490. */
/* Supplied declaration required: eventQueueAddUniqueIfValid. */
/* Supplied declaration required: buttonHelpSetPreset. */
/* Supplied declaration required: eventQueueAddUnique. */
extern int gameFlagIsSet(unsigned int);
/* Supplied declaration required: buttonHelpSetText. */
extern int gameGetSlotRecord(unsigned int);
/* Supplied declaration required: scrRunOpcodesStub. */
/* Supplied declaration required: gameSavedFlagSet. */
extern int saveGetSelectedRecordSlot(unsigned int);
extern int messageMainIsIdle(void);
extern int gameGlobalsIsActiveStateFour(void);
/* Supplied declaration required: statusCommitSelectedSkills. */
/* Supplied declaration required: scrScriptProcessStartEntry. */
extern int messageGetChoiceResult(void);
/* Supplied declaration required: statusDownRestartTransition. */
extern int FUN_002c7cb4(void);
extern int FUN_002effbc(void);
extern int btlTalkBustUpGetValue(void);
/* Supplied declaration required: FUN_00333dc8. */
/* Supplied declaration required: btlTalkBustUpSetDemonTexture. */
/* Supplied declaration required: obj04Finish. */
extern int asdSoundIsBankHandleLoaded(unsigned int);
/* Supplied declaration required: btlTalkBustUpSetUnk2F4. */
extern int statusDownGetState(void);
extern int statusCursorIsAtLast(void);
/* Supplied declaration required: statusDownOpenList. */
extern int stateHolderStateIs0x12(void);
/* Supplied declaration required: statusDownEnterState11. */
extern int statusDownGetCursorPosition(void);
extern unsigned int sysPlayVoice(unsigned int);
/* Supplied declaration required: countersAddSaturating. */
/* Supplied declaration required: unitRecomputeDerivedStats. */
/* Supplied declaration required: partyRecordSetEquippedItemClampRank. */


void FUN_004cbd70(int param_1)

{
/* irregular: 3 unstructured edge(s); 2 goto(s); 21 native warning(s); review required */
  int temp_v0;
  int temp_v1;
  unsigned int temp_v2;
  int temp_v3;
  int temp_v4;
  
  temp_v0 = saveGetSelectedRecordSlot(*(unsigned int *)(param_1 + 0x2c));
  temp_v1 = gameGetSlotRecord(*(unsigned int *)(param_1 + 0x30));
  temp_v4 = 0;
LAB_004cbda0:
  temp_v3 = temp_v1 + temp_v4 * 2;
  if (*(short *)(temp_v3 + 0x34) != *(short *)(temp_v0 + 2)) {
    if (*(short *)(temp_v3 + 0x36) != *(short *)(temp_v0 + 2)) {
      temp_v4 = temp_v4 + 2;
      if (temp_v4 < 8) goto LAB_004cbda0;
      temp_v4 = -1;
      goto LAB_004cbdc8;
    }
    temp_v4 = temp_v4 + 1;
  }
  if (-1 >= temp_v4) {
LAB_004cbdc8:
    *(unsigned int *)(param_1 + 8) = 100;
  }
  temp_v3 = *(int *)(param_1 + 8);
  if (temp_v3 != 0xb) {
    if (temp_v3 >= 11) {
      if (temp_v3 == 0x16) {
        return;
      }
      if (temp_v3 >= 0x17) {
        if (temp_v3 == 0x62 || temp_v3 == 99) {
          *(int *)(param_1 + 8) = temp_v3 + 1;
          return;
        }
        if (temp_v3 != 100) {
          return;
        }
        FUN_00333dc8(0);
        unitRecomputeDerivedStats(temp_v1);
        buttonHelpSetText(0,0xf4f4f4ff);
        if ((*(short *)(temp_v1 + 0x62) == 0x114) && (temp_v1 = gameFlagIsSet(0x4d7), temp_v1 == 0)) {
          gameFlagSetValue(0x4d7, 1, 1);
        }
        if (*(short *)(temp_v0 + 6) != 0) {
          buttonHelpSetPreset(0x6c);
          *(unsigned int *)(param_1 + 8) = 0;
          *(unsigned char *)(param_1 + 4) = 6;
          return;
        }
        statusDownRestartTransition();
        *(unsigned int *)(param_1 + 8) = 0;
        *(unsigned char *)(param_1 + 4) = 7;
        return;
      }
      if (temp_v3 != 0xc) {
        if (temp_v3 != 0x14) {
          if (temp_v3 != 0x15) {
            return;
          }
          temp_v0 = scrRunOpcodesStub(*(unsigned int *)(param_1 + 0x14));
          if (temp_v0 != 2) {
            return;
          }
          FUN_00333dc8(0);
          temp_v0 = messageGetChoiceResult();
          if (temp_v0 != 0) {
            *(unsigned int *)(param_1 + 8) = 2;
            scrScriptProcessStartEntry(*(unsigned int *)(param_1 + 0x20),8);
            buttonHelpSetPreset(0x6a);
            return;
          }
        }
        else {
          temp_v0 = scrRunOpcodesStub(*(unsigned int *)(param_1 + 0x14));
          if (temp_v0 != 2) {
            return;
          }
          FUN_00333dc8(0);
          temp_v0 = messageGetChoiceResult();
          if (temp_v0 == 0) {
            *(unsigned int *)(param_1 + 8) = 3;
            buttonHelpSetPreset(0x67);
            return;
          }
        }
        *(unsigned int *)(param_1 + 8) = 10;
        buttonHelpSetPreset(0x67);
        return;
      }
      temp_v0 = scrRunOpcodesStub(*(unsigned int *)(param_1 + 0x20));
      if (temp_v0 != 2) {
        return;
      }
      temp_v0 = stateHolderStateIs0x12();
      if (temp_v0 == 0) {
        return;
      }
      FUN_00333dc8(0);
      *(unsigned int *)(param_1 + 8) = 100;
      return;
    }
    switch(temp_v3) {
    case 0:
      temp_v1 = FUN_002effbc();
      if (temp_v1 == 0) {
        return;
      }
      if (*(short *)(temp_v0 + 2) == 0) {
        *(unsigned int *)(param_1 + 8) = 100;
        return;
      }
      gameSavedFlagSet((int)*(short *)(temp_v0 + 4));
      countersAddSaturating(6,1);
      break;
    case 1:
      temp_v3 = gameGlobalsIsActiveStateFour();
      if (temp_v3 == 0) {
        return;
      }
      temp_v3 = FUN_002c7cb4();
      if (temp_v3 != 0) {
        temp_v3 = btlTalkBustUpGetValue();
        if (temp_v3 == 0) {
          btlTalkBustUpSetDemonTexture(*(unsigned short *)(temp_v1 + 0x62),1);
          btlTalkBustUpSetUnk2F4(1);
        }
        scrScriptProcessStartEntry(*(unsigned int *)(param_1 + 0x20),8);
        statusDownOpenList(temp_v4,*(unsigned short *)(temp_v0 + 4));
        *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + 1;
        *(unsigned int *)(param_1 + 0xc) = 0;
        return;
      }
      return;
    case 2:
      scrRunOpcodesStub(*(unsigned int *)(param_1 + 0x20));
      if (*(int *)(param_1 + 0xc) < 0x21) {
        return;
      }
      temp_v0 = 0;
      padQueryLogicalKey(0,1);
      if ((temp_v0 == 0) && (temp_v0 = statusDownGetState(), temp_v0 == 0)) {
        temp_v0 = 1;
        padQueryLogicalKey();
        if (temp_v0 != 0) {
          FUN_00333dc8(1);
          obj04Finish();
          buttonHelpSetPreset(0x9c);
          scrScriptProcessStartEntry(*(unsigned int *)(param_1 + 0x14),8);
          temp_v2 = sysPlayVoice(0x100020f);
          *(unsigned int *)(param_1 + 8) = 0x15;
          *(unsigned int *)(param_1 + 0x28) = temp_v2;
          return;
        }
        return;
      }
      temp_v0 = statusDownGetCursorPosition();
      if ((temp_v0 != temp_v4) && (temp_v0 = statusCursorIsAtLast(), temp_v0 == 0)) {
        eventQueueAddUniqueIfValid(0x100020f);
        return;
      }
      FUN_00333dc8(1);
      obj04Finish();
      buttonHelpSetPreset(0x9c);
      scrScriptProcessStartEntry(*(unsigned int *)(param_1 + 0x14),7);
      temp_v2 = sysPlayVoice(0x100020e);
      *(unsigned int *)(param_1 + 8) = 0x14;
      *(unsigned int *)(param_1 + 0x28) = temp_v2;
      return;
    case 3:
      temp_v0 = asdSoundIsBankHandleLoaded(*(unsigned int *)(param_1 + 0x28));
      if (temp_v0 != 0) {
        return;
      }
      break;
    case 4:
      temp_v0 = messageMainIsIdle();
      if (temp_v0 == 0) {
        return;
      }
      FUN_00333dc8(1);
      scrScriptProcessStartEntry(*(unsigned int *)(param_1 + 0x20),10);
      FUN_0015f490(*(unsigned short *)(temp_v1 + 0x62),9,1,0);
      break;
    case 5:
      temp_v0 = scrRunOpcodesStub(*(unsigned int *)(param_1 + 0x20));
      if (temp_v0 != 2) {
        return;
      }
      statusDownEnterState11(1);
      eventQueueAddUnique(0x100021a);
      break;
    case 6:
      temp_v3 = stateHolderStateIs0x12();
      if (temp_v3 != 0) {
        FUN_00333dc8(0);
        partyRecordSetEquippedItemClampRank(temp_v1,*(unsigned short *)(temp_v0 + 4),temp_v4);
        statusCommitSelectedSkills(temp_v1 + 0x34);
        *(unsigned int *)(param_1 + 8) = 100;
        return;
      }
    default:
      return;
    case 10:
      temp_v0 = asdSoundIsBankHandleLoaded(*(unsigned int *)(param_1 + 0x28));
      if (temp_v0 != 0) {
        return;
      }
    }
  }
  else {
    temp_v0 = messageMainIsIdle();
    if (temp_v0 == 0) {
      return;
    }
    FUN_00333dc8(1);
    scrScriptProcessStartEntry(*(unsigned int *)(param_1 + 0x20),0xb);
    FUN_0015f490(*(unsigned short *)(temp_v1 + 0x62),1,1,0);
    statusDownEnterState11(0);
  }
  *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + 1;
  return;
}

} /* extern "C" */
