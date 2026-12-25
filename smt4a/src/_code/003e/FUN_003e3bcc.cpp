/* NON_MATCHING: romwright 0.5.0 decompilation of `FUN_003e3bcc` (_code @ 0x3e3bcc, 0x4a0 bytes) from smt4a.cxi.
 * build.py compiles it with the retail compiler and objdiff compares it with the retail bytes: remove this marker once it matches. */
#include "romwright_types.h"
#include "gamedata/SaveSlotTable.h"
#include "code/Code0029.h"

extern "C" {

int buttonHelpSetPreset(...);
int dataTable01GetRecordWithAocOverride(unsigned int);
int buttonHelpSetText(...);
int statusPanelClose(void);
int FUN_0023b45c(...);
int scrScriptProcessStartEntry(...);
int compendiumRegisterPartyDemon(int);
int statusDownRestartTransition(void);
int gameGlobalsSetOverlayActive(...);
int scrSetStringSlot(int, unsigned int);
int panelSetMode3(int, int);
int FUN_00333dc8(...);
int gameGlobalsSetMenuOpenFlag(...);
int entryTableResetAndInit(int, unsigned int, unsigned int, int);
int panelSetTarget(int, int);
int messageBannerInitCounter(int, int);
int messageDismissNumericBanner(...);
int messageMainRequestBanner(void); // declcheck: local (romwright prototype; the shared declaration in code/Code003c_Smt4a.h does not compile here: cannot overload functions distinguished by return type alone)
int messageMainClearBannerRequest(void); // declcheck: local (romwright prototype; the shared declaration in code/Code003c_Smt4a.h does not compile here: cannot overload functions distinguished by return type alone)
int messageMainSetTargetFlags(...);
int partyAddMoneyClamped(int);
int unitRecomputeDerivedStats(int);
int partyRecordSetEquippedItemClampRank(int, int, int);
int FUN_004cd4b8(int, int);

typedef struct fn_003e3bcc_arg0 fn_003e3bcc_arg0;
struct fn_003e3bcc_arg0 {
    unsigned char pad_0x0[0x4];
    undefined4 field_0x4; /* +0x4 */
    int field_0x8; /* +0x8 */
    undefined4 field_0xc; /* +0xc */
    unsigned char pad_0x10[0x4];
    unsigned char field_0x14; /* +0x14 */
    unsigned char pad_0x15[0x3];
    undefined4 field_0x18; /* +0x18 */
};

/* stack frame of param_1: 7 slot(s), 20 byte(s) */
typedef struct {
    unsigned int sp1C; /* 0x1c: local_1c */
    unsigned int sp20; /* 0x20: local_20 */
    unsigned short sp22; /* 0x22: local_22 */
    unsigned short sp24; /* 0x24: local_24 */
    unsigned short sp26; /* 0x26: local_26 */
    unsigned short sp28; /* 0x28: local_28 */
    unsigned int sp40; /* 0x40: local_40 */
} param_1_stack;

extern unsigned char LAB_003e3fd0; /* 0x3e3fd0 */
extern unsigned char LAB_003e3fe4; /* 0x3e3fe4 */
extern unsigned char LAB_003e3ff8; /* 0x3e3ff8 */
extern unsigned char LAB_003e400c; /* 0x3e400c */

/* Supplied declaration required: buttonHelpSetPreset. */
/* Supplied declaration required: dataTable01GetRecordWithAocOverride. */
/* Supplied declaration required: buttonHelpSetText. */
extern int slotRecordFindById(unsigned short);
extern int scrRunOpcodesStub(unsigned int);
/* Supplied declaration required: statusPanelClose. */
/* Supplied declaration required: FUN_0023b45c. */
extern int gameGlobalsIsActiveStateFour(void);
/* Supplied declaration required: scrScriptProcessStartEntry. */
extern int compendiumEntryIsRegistered(void);
extern int messageGetChoiceResult(void);
/* Supplied declaration required: compendiumRegisterPartyDemon. */
/* Supplied declaration required: statusDownRestartTransition. */
/* Supplied declaration required: gameGlobalsSetOverlayActive. */
/* Supplied declaration required: scrSetStringSlot. */
/* Supplied declaration required: panelSetMode3. */
/* Supplied declaration required: FUN_00333dc8. */
/* Supplied declaration required: gameGlobalsSetMenuOpenFlag. */
extern int tableGroupFindEntryIndex(unsigned int, unsigned char *);
/* Supplied declaration required: entryTableResetAndInit. */
extern int panelStateIs0(void);
/* Supplied declaration required: panelSetTarget. */
/* Supplied declaration required: messageBannerInitCounter. */
/* Supplied declaration required: messageDismissNumericBanner. */
/* Supplied declaration required: messageMainRequestBanner. */
/* Supplied declaration required: messageMainClearBannerRequest. */
/* Supplied declaration required: messageMainSetTargetFlags. */
/* Supplied declaration required: partyAddMoneyClamped. */
/* Supplied declaration required: unitRecomputeDerivedStats. */
extern int getUnlockedSlotCount(unsigned int);
/* Supplied declaration required: dispatchIfFound. */
/* Supplied declaration required: partyRecordSetEquippedItemClampRank. */
extern int FUN_004cc8d8(unsigned short, unsigned short);
/* Supplied declaration required: FUN_004cd4b8. */
extern int gameStockContainsEntry(unsigned int);
extern unsigned int partyFindFirstUnusedEntry(void);
extern int FUN_004d0eec(void);


void FUN_003e3bcc(fn_003e3bcc_arg0 *param_1)

{
/* irregular: 25 native warning(s); review required */
  int temp_v0;
  unsigned int *puVar2;
  int temp_v1;
  int temp_v2;
  unsigned int temp_v3;
  unsigned int temp_v4;
  unsigned int temp_v5;
  int temp_v6;
  unsigned short uStack_3e;
  int uStack_38;
  unsigned int uStack_34;
  unsigned int uStack_30;
  unsigned int uStack_2c;
  unsigned int temp_v7;
  unsigned int temp_v8;
  unsigned int temp_v9;
  
  temp_v0 = param_1->field_0x8;
  if (temp_v0 == 4) {
    temp_v0 = panelStateIs0();
    if (temp_v0 != 1) {
      return;
    }
    temp_v0 = *(int *)&param_1[5].field_0x14;
    temp_v3 = *(unsigned int *)((int)param_1 + temp_v0 * 0x24 + 0x20);
    uStack_38 = *(unsigned int *)((int)param_1 + temp_v0 * 0x24 + 0x28);
    uStack_34 = *(unsigned int *)((int)param_1 + temp_v0 * 0x24 + 0x2c);
    uStack_30 = *(unsigned int *)((int)param_1 + temp_v0 * 0x24 + 0x30);
    uStack_2c = *(unsigned int *)((int)param_1 + temp_v0 * 0x24 + 0x34);
    temp_v7 = *(unsigned int *)((int)param_1 + temp_v0 * 0x24 + 0x38);
    temp_v8 = *(unsigned int *)((int)param_1 + temp_v0 * 0x24 + 0x3c);
    temp_v9 = *(unsigned int *)((int)param_1 + temp_v0 * 0x24 + 0x40);
    partyAddMoneyClamped(-*(int *)((int)param_1 + temp_v0 * 0x24 + 0x24));
    temp_v4 = partyFindFirstUnusedEntry();
    uStack_3e = (unsigned short)((unsigned int)temp_v3 >> 0x10);
    temp_v0 = compendiumEntryIsRegistered();
    dispatchIfFound(temp_v4,uStack_3e,0);
    temp_v1 = slotRecordFindById(uStack_3e);
    FUN_004cd4b8(temp_v1,(int)(short)((short)temp_v7 - *(short *)(temp_v1 + 100)));
    *(unsigned short *)(temp_v1 + 4) = (*(unsigned short *)((unsigned char *)&temp_v7 + 2));
    *(unsigned short *)(temp_v1 + 6) = (unsigned short)temp_v8;
    *(unsigned short *)(temp_v1 + 8) = (*(unsigned short *)((unsigned char *)&temp_v8 + 2));
    *(unsigned short *)(temp_v1 + 10) = (unsigned short)temp_v9;
    *(unsigned short *)(temp_v1 + 0xc) = (*(unsigned short *)((unsigned char *)&temp_v9 + 2));
    unitRecomputeDerivedStats(temp_v1);
    temp_v2 = FUN_004cc8d8(*(unsigned short *)(temp_v1 + 0x62),*(unsigned short *)(temp_v1 + 100));
    temp_v6 = 0;
    *(int *)(temp_v1 + 0x30) = temp_v2 - 1;
    do {
      partyRecordSetEquippedItemClampRank(temp_v1,0,temp_v6);
      temp_v6 = temp_v6 + 1;
    } while (temp_v6 < 8);
    temp_v2 = getUnlockedSlotCount(0);
    temp_v6 = 0;
    do {
      if (temp_v2 <= temp_v6) break;
      partyRecordSetEquippedItemClampRank(temp_v1,*(unsigned short *)((int)&uStack_38 + temp_v6 * 2),temp_v6);
      temp_v6 = temp_v6 + 1;
    } while (temp_v6 < 8);
    if (temp_v0 == 0) {
      compendiumRegisterPartyDemon(*(unsigned short *)(temp_v1 + 0x62));
    }
    param_1->field_0x8 = 10;
    return;
  }
  if (temp_v0 < 4) {
    if (temp_v0 != 0) {
      if (temp_v0 == 1) {
        temp_v0 = scrRunOpcodesStub(param_1->field_0x18);
        if (temp_v0 != 2) {
          return;
        }
        temp_v0 = messageGetChoiceResult();
        if ((temp_v0 != -1) && (temp_v0 != 1)) {
          param_1->field_0x8 = 2;
        }
        else {
          param_1->field_0x8 = 10;
        }
        messageMainClearBannerRequest();
        messageMainSetTargetFlags(0);
        return;
      }
      if (temp_v0 == 2) {
        temp_v5 = *(unsigned int *)((int)param_1 + *(int *)&param_1[5].field_0x14 * 0x24 + 0x24);
        temp_v0 = gameStockContainsEntry(*(unsigned int *)((int)param_1 + *(int *)&param_1[5].field_0x14 * 0x24 + 0x20)
                             >> 0x10);
        if (temp_v0 != 0) {
          temp_v0 = tableGroupFindEntryIndex(*(unsigned int *)&param_1->field_0x14,&LAB_003e3fe4);
        }
        else {
          temp_v0 = FUN_004d0eec();
          if (temp_v0 != 0) {
            puVar2 = (unsigned int *)gameGetSlotTable();
            if (temp_v5 <= *puVar2) {
              panelSetMode3(-*(int *)((int)param_1 + *(int *)&param_1[5].field_0x14 * 0x24 + 0x24),0)
              ;
              temp_v0 = 4;
              param_1->field_0x8 = temp_v0;
              return;
            }
            temp_v0 = tableGroupFindEntryIndex(*(unsigned int *)&param_1->field_0x14,&LAB_003e3ff8);
          }
          else {
            temp_v0 = tableGroupFindEntryIndex(*(unsigned int *)&param_1->field_0x14,&LAB_003e400c);
          }
        }
        if (-1 < temp_v0) {
          scrScriptProcessStartEntry(param_1->field_0x18,temp_v0);
        }
        param_1->field_0x8 = 3;
        return;
      }
      if (temp_v0 != 3) {
        return;
      }
      temp_v0 = scrRunOpcodesStub(param_1->field_0x18);
      if (temp_v0 != 2) {
        return;
      }
      param_1->field_0x8 = 10;
      return;
    }
    messageBannerInitCounter(1,0);
    panelSetTarget(-*(int *)((int)param_1 + *(int *)&param_1[5].field_0x14 * 0x24 + 0x24),0);
    temp_v5 = (unsigned int)*(unsigned short *)((int)param_1 + *(int *)&param_1[5].field_0x14 * 0x24 + 0x22);
    dataTable01GetRecordWithAocOverride(temp_v5);
    scrSetStringSlot(0,temp_v5);
    entryTableResetAndInit(0x19,*(unsigned int *)((int)param_1 + *(int *)&param_1[5].field_0x14 * 0x24 + 0x24),
                 0xffffffff,0);
    messageMainRequestBanner();
    messageMainSetTargetFlags(1);
    buttonHelpSetPreset(0xa4);
    temp_v0 = tableGroupFindEntryIndex(*(unsigned int *)&param_1->field_0x14,&LAB_003e3fd0);
    if (-1 < temp_v0) {
      scrScriptProcessStartEntry(param_1->field_0x18,temp_v0);
    }
    temp_v0 = 1;
  }
  else if (temp_v0 != 10) {
    if (temp_v0 != 0xb) {
      if (temp_v0 != 99) {
        return;
      }
      temp_v4 = param_1->field_0x4;
      param_1->field_0x4 = 3;
      param_1->field_0x8 = 0;
      param_1->field_0xc = temp_v4;
      return;
    }
    temp_v0 = gameGlobalsIsActiveStateFour();
    if (temp_v0 == 0) {
      return;
    }
    gameGlobalsSetMenuOpenFlag(0);
    FUN_00333dc8(0);
    gameGlobalsSetOverlayActive(0);
    buttonHelpSetText(0,0xf4f4f4ff);
    temp_v0 = 99;
  }
  else {
    messageDismissNumericBanner(1);
    statusPanelClose();
    FUN_0023b45c(0);
    statusDownRestartTransition();
    temp_v0 = 0xb;
  }
  param_1->field_0x8 = temp_v0;
  return;
}

} /* extern "C" */
