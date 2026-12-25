/* NON_MATCHING: romwright 0.5.0 decompilation of `FUN_003dc628` (_code @ 0x3dc628, 0x19a8 bytes) from smt4a.cxi.
 * build.py compiles it with the retail compiler and objdiff compares it with the retail bytes: remove this marker once it matches. */
#include "romwright_types.h"
#include "gamedata/GameFlags.h"
#include "camp/UIFade/UIFade.h"
#include "event/2dEvent/SmokeFade.h"
#include "code/Code0013.h"
#include "code/Code0023.h"

extern "C" {

int statusPanelSetOpen(...);
int FUN_0031f718(...);
int FUN_0032d0c8(...);
int statusDisplayBindUnitRecord(...);
int objBInitBlock19D0(...);

int gridNavigationHandleConfirm(...);
int statusPanelClose(void);
int uniteStartOrQueueRequest(...);
int campCecEditReset(void);
int FUN_00284ee4(...);
int FUN_002a7b74(void);
int FUN_002c39dc(...);
int campCecSetObjectValue(...);
int uniteBuildResultUnitRecord(...);
int FUN_003343c0(...);
int FUN_0033449c(...);
int screenSetColor670(...);
int FUN_003a5094(void);

int padQueryLogicalKey(...);
int campReleaseRegisteredTouchRegions(void);
int campReleaseSlotTouchRegions(void);
void campSetSpriteAnimationPreset(int, int, int, unsigned int);
int campShowSelectedEntryHelp(...);
int scrollOwnerSelectIndex(...);
int campMenuRunSelectedItem(void);
int FUN_002a5cf4(void);
int gameGlobalsGetBlock1390(void);
int FUN_002e26c4(...);
int FUN_00319aec(...);
int uniteConfirmResultPair(...);
int FUN_0038800c(...);
int messageDismissNumericBanner(...);
int partyPanelSetHidden(...);

int uiSpriteAdvanceAnimation(int);
int eventQueueAddUniqueIfValid(...);
int buttonHelpSetPreset(...);
int gameFlagIsSet(...);
int buttonHelpSetText(...);
int campChangeState(...);
int unitStatusResetSpriteState(void);
int FUN_0026f7f0(void);
int recordGetModeForId(...);
int listCursorGetRowOfChildIfUnblocked(...);
int campFusionResultCommand(void);
int gameGlobalsSetOverlayActive(...);
int FUN_002f78a0(...);
int flaggedEntrySetValueB(...);
int campCecDestroyOverlay(...);
int dataTable15Sub0FindEntry(...);
int messageBannerInitCounter(...);
int FUN_0037e1b0(...);
int messageRestoreBanner(void);
int dataTable15GetUnlockedEntryId(...); // declcheck: local (romwright prototype; the shared declaration in camp/CampMenuEntry.h does not compile here: more than one instance of overloaded function "FUN_002e26c4" has "C" linkage)

/* stack frame of void: 6 slot(s), 22 byte(s) */
typedef struct {
    unsigned int sp24; /* 0x24: local_24 */
    unsigned int sp34; /* 0x34: local_34 */
    unsigned short spFE; /* 0xfe: local_fe */
    unsigned int sp158; /* 0x158: local_158 */
    unsigned int sp15C; /* 0x15c: local_15c */
    unsigned int sp160; /* 0x160: local_160 */
} void_stack;

extern int DAT_0057f0c8; /* 0x57f0c8 */
extern int g_camp; /* 0x57f108 */
extern int g_campCecEdit; /* 0x57f118 */

/* Supplied declaration required: padQueryLogicalKey. */
/* Supplied declaration required: uiSpriteAdvanceAnimation. */
/* Supplied declaration required: eventQueueAddUniqueIfValid. */
extern int ifTouchGetSelectionMode(void);
extern int ifTouchGetSelectedRegion(void);
extern int ifTouchGetButtonHelpValue(void);
/* Supplied declaration required: buttonHelpSetPreset. */
/* Supplied declaration required: gameFlagIsSet. */
/* Supplied declaration required: buttonHelpSetText. */
extern int uniteStateIsDone(void);
/* Supplied declaration required: campChangeState. */
/* Supplied declaration required: FUN_0020d700. */
/* Supplied declaration required: unitStatusResetSpriteState. */
extern int idListAnyValid(void); // declcheck: local (romwright prototype; its types do not fit camp/CampMenuEntry.h: including it fails to compile)
/* Supplied declaration required: gridNavigationHandleConfirm. */
extern int FUN_0022e714(void);
extern int FUN_0022e750(void);
/* Supplied declaration required: statusPanelClose. */
/* Supplied declaration required: campReleaseRegisteredTouchRegions. */
/* Supplied declaration required: FUN_0023b45c. */
extern int uniteNotBusy(void);
/* Supplied declaration required: uniteStartOrQueueRequest. */
/* Supplied declaration required: campReleaseSlotTouchRegions. */
/* Supplied declaration required: FUN_0026f7f0. */
/* Supplied declaration required: campCecEditReset. */
/* Supplied declaration required: recordGetModeForId. */
/* Supplied declaration required: FUN_00284ee4. */
/* Supplied declaration required: campShowSelectedEntryHelp. */
/* Supplied declaration required: listCursorGetRowOfChildIfUnblocked. */
/* Supplied declaration required: scrollOwnerSelectIndex. */
/* Supplied declaration required: campMenuRunSelectedItem. */
/* Supplied declaration required: FUN_002a5cf4. */
/* Supplied declaration required: statusPanelSetOpen. */
extern int FUN_002a73f8(void);
extern int FUN_002a7410(void);
/* Supplied declaration required: FUN_002a7b74. */
extern int uniteRequestGet(void);
/* Supplied declaration required: campFusionResultCommand. */
extern int widgetSubCallIfVisible(int);
/* Supplied declaration required: FUN_002c39dc. */
/* Supplied declaration required: gameGlobalsGetBlock1390. */
/* Supplied declaration required: gameGlobalsSetOverlayActive. */
/* Supplied declaration required: campCecSetObjectValue. */
/* Supplied declaration required: FUN_002e26c4. */
/* Supplied declaration required: uniteBuildResultUnitRecord. */
/* Supplied declaration required: FUN_002f78a0. */
/* Supplied declaration required: FUN_00319aec. */
extern unsigned int flaggedEntryGetValueB(int);
/* Supplied declaration required: flaggedEntrySetValueB. */
extern int objIsNotInState0xF(void);
/* Supplied declaration required: FUN_0031f718. */
extern int region9100IsClear(void);
/* Supplied declaration required: FUN_0032d0c8. */
/* Supplied declaration required: campCecDestroyOverlay. */
extern int stateAtF4IsActive(void);
extern int gameDataBlocksGetSelectedValue(void);
/* Supplied declaration required: statusDisplayBindUnitRecord. */
/* Supplied declaration required: FUN_003343c0. */
/* Supplied declaration required: objBInitBlock19D0. */
/* Supplied declaration required: FUN_0033449c. */
extern int FUN_0034919c(void);
extern int partyPanelIsActive(void);
/* Supplied declaration required: uniteConfirmResultPair. */
/* Supplied declaration required: screenSetColor670. */
extern int FUN_0035a094(void);
extern int FUN_0035db94(void);
extern int uniteIsPhase26Active(void);
/* Supplied declaration required: dataTable15Sub0FindEntry. */
/* Supplied declaration required: messageBannerInitCounter. */
/* Supplied declaration required: FUN_0037e1b0. */
/* Supplied declaration required: FUN_0038800c. */
/* Supplied declaration required: messageRestoreBanner. */
/* Supplied declaration required: messageDismissNumericBanner. */
/* Supplied declaration required: FUN_003a5094. */
/* Supplied declaration required: partyPanelSetHidden. */
extern int campCecEditRun(void);
/* Supplied declaration required: dataTable15GetUnlockedEntryId. */
extern int gameDataFlagTestBit(void);


/* WARNING: Removing unreachable block (ram,0x0019dec4) */
/* WARNING: Removing unreachable block (ram,0x0019df54) */
/* WARNING: Removing unreachable block (ram,0x0019df6c) */
/* WARNING: Removing unreachable block (ram,0x0019df60) */
/* WARNING: Removing unreachable block (ram,0x0019df90) */
/* WARNING: Removing unreachable block (ram,0x0019df68) */
/* WARNING: Removing unreachable block (ram,0x0019dfb0) */
/* WARNING: Removing unreachable block (ram,0x0019dfb4) */
/* WARNING: Removing unreachable block (ram,0x0019dfbc) */
/* WARNING: Removing unreachable block (ram,0x0019dfc0) */

void FUN_003dc628(void)

{
/* irregular: 5 goto(s); 66 native warning(s); review required */
  char temp_v0;
  unsigned char temp_v1;
  unsigned char temp_v2;
  char temp_v3;
  char temp_v4;
  int temp_v5;
  unsigned int temp_v6;
  int temp_v7;
  int temp_v8;
  unsigned int *puVar10;
  int temp_v9;
  unsigned int *puVar12;
  int temp_v10;
  unsigned int temp_v11;
  unsigned int temp_v12;
  unsigned char temp_v13;
  unsigned char temp_v14;
  unsigned char temp_v15;
  unsigned int temp_v16;
  int temp_v17;
  int temp_v18;
  short temp_v19;
  int temp_v20;
  
  temp_v9 = g_camp;
  puVar12 = &temp_v16;
  uiSpriteAdvanceAnimation(g_camp + 0xd74);
  uiSpriteAdvanceAnimation(temp_v9 + 0xe00);
  temp_v5 = uniteStateIsDone();
  if ((temp_v5 == 0) && (temp_v5 = (int)pairedAvailabilityGetState(0), temp_v5 != 0)) {
    return;
  }
  temp_v5 = uniteStateIsDone();
  if ((((temp_v5 == 0) && (temp_v5 = gameFlagIsSet(0x458), temp_v5 == 0)) &&
      (temp_v5 = uniteRequestGet(), temp_v5 == 0x1a)) && (temp_v5 = uniteNotBusy(), temp_v5 != 0)) {
    gameFlagSetValue(0x458, 1, 1);
    buttonHelpSetPreset(0x52);
    FUN_0037e1b0((int)*(char *)(temp_v9 + 0xb8),1);
    gameGlobalsSetOverlayActive(1);
    unitStatusResetSpriteState();
  }
  temp_v5 = uniteStateIsDone();
  if (((temp_v5 == 0) && (temp_v5 = gameFlagIsSet(0x459), temp_v5 == 0)) &&
     ((temp_v5 = uniteRequestGet(), temp_v5 == 0x19 && (temp_v5 = uniteNotBusy(), temp_v5 != 0)))) {
    gameFlagSetValue(0x459, 1, 1);
  }
  temp_v5 = uniteStateIsDone();
  if (((((temp_v5 == 0) && (temp_v5 = gameFlagIsSet(0x418), temp_v5 == 0)) ||
       ((temp_v5 = uniteStateIsDone(), temp_v5 == 0 &&
        ((temp_v5 = gameFlagIsSet(0x453), temp_v5 != 0 && (temp_v5 = gameFlagIsSet(0x425), temp_v5 == 0))))))
      || (((temp_v5 = uniteStateIsDone(), temp_v5 == 0 && (temp_v5 = region9100IsClear(), temp_v5 == 0)) ||
          (temp_v5 = uniteIsPhase26Active(), temp_v5 != 0)))) ||
     ((((temp_v5 = uniteStateIsDone(), temp_v5 == 0 && (temp_v5 = gameFlagIsSet(0x459), temp_v5 == 0)) &&
       (temp_v5 = uniteRequestGet(), temp_v5 == 0x19)) && (temp_v5 = uniteNotBusy(), temp_v5 == 0)))) {
    temp_v9 = ifTouchGetButtonHelpValue();
    if (temp_v9 == 0xa0 || temp_v9 == 0x9d) {
      return;
    }
    if (temp_v9 == 0x9c) {
      return;
    }
    buttonHelpSetPreset(0xa0);
    return;
  }
  temp_v5 = ifTouchGetButtonHelpValue();
  if (temp_v5 == 0xa0) {
    campFusionResultCommand();
  }
  temp_v5 = FUN_0035a094();
  if (temp_v5 != 0) {
    return;
  }
  temp_v18 = temp_v9 + 0xa7;
  temp_v5 = dataTable15GetUnlockedEntryId((int)*(char *)(temp_v9 + 0xa4),
                       (int)*(char *)(*(char *)(temp_v9 + 0xa4) + temp_v18));
  if ((temp_v5 == 0x35) && (temp_v5 = gameDataBlocksGetSelectedValue(), *(int *)(temp_v9 + 0x33bc) != temp_v5)) {
    temp_v6 = dataTable15Sub0FindEntry(0x35);
    buttonHelpSetText(temp_v6,0xf4f4f4ff);
    *(int *)(temp_v9 + 0x33bc) = temp_v5;
  }
  temp_v5 = objIsNotInState0xF();
  if (temp_v5 == 0) {
    campChangeState(0x2d);
    return;
  }
  temp_v5 = ifTouchGetButtonHelpValue();
  if (((temp_v5 == 4) || (temp_v5 = ifTouchGetButtonHelpValue(), temp_v5 == 2)) && (temp_v5 = partyPanelIsActive(), temp_v5 == 0)
     ) {
    temp_v2 = 1;
    if (*(char *)(temp_v9 + 0xa4) != '\x01') {
      temp_v2 = 3;
    }
    buttonHelpSetPreset(temp_v2);
  }
  temp_v5 = ifTouchGetButtonHelpValue();
  if (((temp_v5 == 3) || (temp_v5 = ifTouchGetButtonHelpValue(), temp_v5 == 1)) && (temp_v5 = partyPanelIsActive(), temp_v5 != 0)
     ) {
    if (*(char *)(temp_v9 + 0xa4) == '\x01') {
      temp_v6 = 2;
    }
    else {
      temp_v6 = 4;
    }
    buttonHelpSetPreset(temp_v6);
  }
  temp_v15 = 0;
  temp_v13 = 0;
  temp_v5 = ifTouchGetSelectionMode();
  temp_v7 = ifTouchGetSelectedRegion();
  temp_v17 = temp_v9 + 0x1b00;
  recordGetModeForId((int)*(short *)(temp_v9 + 0x1b36));
  recordGetModeForId((int)*(short *)(temp_v9 + 0x1b38));
  recordGetModeForId((int)*(short *)(temp_v9 + 0x1b34));
  temp_v20 = 0;
  temp_v0 = *(char *)(temp_v9 + 0xb9);
  temp_v4 = *(char *)(temp_v9 + 0xb8);
  if (temp_v5 != 6) {
    if (temp_v5 == 1 || temp_v5 == 2) {
      temp_v5 = listCursorGetRowOfChildIfUnblocked(temp_v9 + 0x40);
      temp_v10 = 0;
      temp_v8 = widgetSubCallIfVisible(temp_v9 + 0x40);
      if (0 < temp_v8) {
        do {
          temp_v8 = gameFlagIsSet(0x520);
          if ((((temp_v8 != 0) || (temp_v8 = gameFlagIsSet(0x521), temp_v8 != 0)) ||
              (temp_v8 = gameFlagIsSet(0x526), temp_v8 != 0)) ||
             (temp_v8 = gameFlagIsSet(0x527), temp_v8 != 0)) {
            if (*(short *)(temp_v9 + temp_v10 * 2 + 0x1b22) == temp_v7) {
              temp_v6 = flaggedEntryGetValueB(temp_v9 + 0x40);
              flaggedEntrySetValueB(temp_v9 + 0x40,temp_v10);
              temp_v7 = listCursorGetRowOfChildIfUnblocked(temp_v9 + 0x40);
              temp_v13 = temp_v7 == temp_v5;
              if (!temp_v13) {
                flaggedEntrySetValueB(temp_v9 + 0x40,temp_v6);
              }
              temp_v15 = 0;
              *(unsigned char *)(temp_v9 + 0xb9) = 3;
              break;
            }
          }
          else if (*(short *)(temp_v9 + temp_v10 * 2 + 0x1b22) == temp_v7) {
            flaggedEntrySetValueB(temp_v9 + 0x40,temp_v10);
            *(unsigned char *)(temp_v9 + 0xb9) = 3;
            temp_v13 = 1;
            temp_v7 = listCursorGetRowOfChildIfUnblocked(temp_v9 + 0x40);
            if (temp_v7 != temp_v5) {
              eventQueueAddUniqueIfValid(0x100020d);
            }
            break;
          }
          temp_v10 = temp_v10 + 1;
          temp_v8 = widgetSubCallIfVisible(temp_v9 + 0x40);
        } while (temp_v10 < temp_v8);
      }
    }
  }
  else {
    temp_v8 = 0;
    temp_v5 = widgetSubCallIfVisible(temp_v9 + 0x40);
    if (0 < temp_v5) {
      do {
        if (*(short *)(temp_v9 + temp_v8 * 2 + 0x1b22) == temp_v7) {
          *(unsigned char *)(temp_v9 + 0xb9) = 3;
          temp_v15 = 1;
          temp_v5 = gameFlagIsSet(0x520);
          if (((temp_v5 != 0) || (temp_v5 = gameFlagIsSet(0x521), temp_v5 != 0)) ||
             ((temp_v5 = gameFlagIsSet(0x526), temp_v5 != 0 || (temp_v5 = gameFlagIsSet(0x527), temp_v5 != 0))
             )) {
            temp_v8 = 0;
            temp_v5 = widgetSubCallIfVisible(temp_v9 + 0x40);
            if (0 < temp_v5) {
              do {
                if (*(short *)(temp_v9 + temp_v8 * 2 + 0x1b22) == temp_v7) {
                  temp_v5 = listCursorGetRowOfChildIfUnblocked(temp_v9 + 0x40);
                  temp_v16 = flaggedEntryGetValueB(temp_v9 + 0x40);
                  flaggedEntrySetValueB(temp_v9 + 0x40,temp_v8);
                  temp_v10 = listCursorGetRowOfChildIfUnblocked(temp_v9 + 0x40);
                  if (temp_v10 != temp_v5) {
                    flaggedEntrySetValueB(temp_v9 + 0x40,temp_v16);
                    temp_v15 = 0;
                  }
                }
                temp_v8 = temp_v8 + 1;
                temp_v5 = widgetSubCallIfVisible(temp_v9 + 0x40);
              } while (temp_v8 < temp_v5);
            }
          }
          break;
        }
        temp_v8 = temp_v8 + 1;
        temp_v5 = widgetSubCallIfVisible(temp_v9 + 0x40);
      } while (temp_v8 < temp_v5);
    }
    if (((*(short *)(temp_v17 + 0x32) == temp_v7) && (temp_v5 = gameFlagIsSet(0x520), temp_v5 == 0)) &&
       ((temp_v5 = gameFlagIsSet(0x521), temp_v5 == 0 &&
        ((temp_v5 = gameFlagIsSet(0x526), temp_v5 == 0 && (temp_v5 = gameFlagIsSet(0x527), temp_v5 == 0))))))
    {
      temp_v5 = dataTable15GetUnlockedEntryId((int)*(char *)(temp_v9 + 0xa4),
                           (int)*(char *)(*(char *)(temp_v9 + 0xa4) + temp_v18));
      if ((temp_v5 == 0x34) ||
         ((temp_v5 == 0x35 || temp_v5 == 0x36 || ((temp_v5 == 0x37 || temp_v5 == 0x38) || temp_v5 == 0x39))))
      {
        campCecDestroyOverlay(0);
        FUN_0026f7f0();
        temp_v7 = FUN_0034919c();
        if (temp_v7 == 0) {
          messageBannerInitCounter(1,0);
          messageRestoreBanner();
          FUN_002f78a0(temp_v9);
        }
      }
      if ((((temp_v5 == 0x3a || temp_v5 == 0x3b) || (temp_v5 == 0x3c || temp_v5 == 0x3d)) ||
          ((temp_v5 == 0x3e || temp_v5 == 0x3f) || temp_v5 == 0x40)) &&
         (temp_v5 = FUN_0034919c(), temp_v5 == 0)) {
        messageBannerInitCounter(1,0);
        messageRestoreBanner();
        FUN_002f78a0(temp_v9);
      }
      *(unsigned char *)(temp_v9 + 0xa5) = *(unsigned char *)(temp_v9 + 0xa4);
      *(unsigned char *)(temp_v9 + 0xa4) = 4;
      flaggedEntrySetValueB(temp_v9 + 0x40,0);
      temp_v15 = 1;
      temp_v12 = 0;
      temp_v16 = 0;
      temp_v17 = 0;
      do {
        temp_v5 = 0;
        do {
          temp_v7 = dataTable15GetUnlockedEntryId(temp_v12,temp_v5);
          temp_v11 = temp_v12;
          if (temp_v7 == 3) goto LAB_003dcd2c;
          temp_v5 = temp_v5 + 1;
        } while (temp_v5 < 10);
        temp_v12 = temp_v12 + 1;
        temp_v11 = temp_v16;
        temp_v5 = temp_v17;
      } while ((int)temp_v12 < 0xf);
LAB_003dcd2c:
      temp_v17 = temp_v5;
      temp_v16 = temp_v11;
      temp_v12 = 0;
      *(char *)(temp_v16 + temp_v9 + 0xa7) = (char)temp_v17;
      do {
        temp_v5 = 0;
        do {
          temp_v7 = dataTable15GetUnlockedEntryId(temp_v12,temp_v5);
          temp_v11 = temp_v12;
          if (temp_v7 == 0x1a) goto LAB_003dcd84;
          temp_v5 = temp_v5 + 1;
        } while (temp_v5 < 10);
        temp_v12 = temp_v12 + 1;
        temp_v11 = temp_v16;
        temp_v5 = temp_v17;
      } while ((int)temp_v12 < 0xf);
LAB_003dcd84:
      temp_v17 = temp_v5;
      temp_v16 = temp_v11;
      *(char *)(temp_v9 + temp_v16 + 0xa7) = (char)temp_v17;
      temp_v5 = FUN_002e26c4(3);
      temp_v3 = *(char *)(temp_v5 + 2);
      if (temp_v3 != '\0') {
        temp_v12 = 0;
        temp_v16 = 0;
        do {
          temp_v5 = FUN_002e26c4(temp_v12 & 0xff);
          if ((((temp_v5 != 0) && (*(char *)(temp_v5 + 1) == temp_v3)) &&
              ((*(short *)(temp_v5 + 0x56) == 0 || (temp_v7 = gameFlagIsSet(), temp_v7 != 0)))) &&
             ((*(short *)(temp_v5 + 0x58) == 0 || (temp_v5 = gameDataFlagTestBit(), temp_v5 != 0)))) {
            temp_v16 = temp_v16 + 1;
          }
          temp_v12 = temp_v12 + 1;
        } while ((int)temp_v12 < 0x4f);
        if ((int)temp_v16 < 2) {
          FUN_0020d700();
          scrollOwnerSelectIndex(temp_v9 + 0x40,0);
          *(unsigned char *)(temp_v9 + 0x32a8) = 1;
        }
      }
    }
  }
  temp_v5 = FUN_002a7410();
  temp_v1 = 0;
  if (temp_v5 != 0) {
    if (*(char *)(temp_v9 + 0xb7) != '\0') {
      *(char *)(temp_v9 + 0xb9) = temp_v0;
    }
    gameGlobalsGetBlock1390();
    temp_v5 = FUN_0035db94();
    if (temp_v5 < 0) {
      campSetSpriteAnimationPreset(2,4,0xffffffff,0);
    }
    else {
      temp_v5 = FUN_0035db94();
      if (0 < temp_v5) {
        campSetSpriteAnimationPreset(2,3,0xffffffff,0);
      }
    }
    campChangeState(7);
  }
  else {
    if (*(char *)(temp_v9 + 0xb7) != '\0') {
      temp_v5 = 0;
      do {
        temp_v7 = recordGetModeForId((int)*(short *)(temp_v9 + temp_v5 * 2 + 0x1b54));
        temp_v2 = (unsigned char)temp_v5;
        if (temp_v7 != 6) {
          if (temp_v7 == 1 || temp_v7 == 2) {
            *(unsigned char *)(temp_v9 + 0xb9) = temp_v2;
          }
        }
        else if (*(char *)(temp_v9 + 0xb9) == temp_v5) {
          temp_v15 = 1;
        }
        else {
          *(unsigned char *)(temp_v9 + 0xb9) = temp_v2;
        }
        temp_v7 = temp_v9 + temp_v5 * 6;
        temp_v8 = recordGetModeForId((int)*(short *)(temp_v7 + 0x1b5a));
        if ((temp_v8 == 6 || temp_v8 == 1) || temp_v8 == 2) {
          *(unsigned char *)(temp_v9 + 0xb8) = 1;
          *(unsigned char *)(temp_v9 + 0xb9) = temp_v2;
        }
        temp_v8 = recordGetModeForId((int)*(short *)(temp_v7 + 0x1b5c));
        if ((temp_v8 == 6 || temp_v8 == 1) || temp_v8 == 2) {
          *(unsigned char *)(temp_v9 + 0xb8) = 2;
          *(unsigned char *)(temp_v9 + 0xb9) = temp_v2;
        }
        temp_v7 = recordGetModeForId((int)*(short *)(temp_v7 + 0x1b5e));
        if ((temp_v7 == 6 || temp_v7 == 1) || temp_v7 == 2) {
          *(unsigned char *)(temp_v9 + 0xb8) = 0;
          *(unsigned char *)(temp_v9 + 0xb9) = temp_v2;
        }
        temp_v3 = *(char *)(temp_v9 + 0xb9);
        temp_v14 = temp_v3 == temp_v0;
        if (temp_v14) {
          temp_v3 = *(char *)(temp_v9 + 0xb8);
        }
        if (!temp_v14 || temp_v3 != temp_v4) {
          eventQueueAddUniqueIfValid(0x100020d);
        }
        temp_v3 = *(char *)(temp_v9 + 0xb9);
        temp_v14 = temp_v3 == temp_v0;
        if (temp_v14) {
          temp_v3 = *(char *)(temp_v9 + 0xb8);
        }
        if (!temp_v14 || temp_v3 != temp_v4) {
          temp_v1 = 1;
          FUN_0023b45c(0);
          break;
        }
        temp_v5 = temp_v5 + 1;
      } while (temp_v5 < 3);
    }
    temp_v5 = 0;
    padQueryLogicalKey(0,1);
    if (!(temp_v5 == 0 && !temp_v15)) {
      temp_v6 = listCursorGetRowOfChildIfUnblocked(temp_v9 + 0x40);
      temp_v16 = dataTable15GetUnlockedEntryId((int)*(char *)(temp_v9 + 0xa4),temp_v6);
      temp_v5 = FUN_002e26c4();
      temp_v7 = idListAnyValid();
      if (temp_v7 == 0) {
        if ((*(char *)(temp_v9 + 0xb7) != '\0') && ('\x02' >= *(char *)(temp_v9 + 0xb9))) {
          temp_v5 = FUN_002a73f8();
          if (((temp_v5 != 0) && (temp_v5 = gameStateIsNotTransitioning(), temp_v5 != 0)) &&
             (temp_v5 = FUN_0022e750(), temp_v5 != 0)) {
            uniteConfirmResultPair((int)*(char *)(temp_v9 + 0xb9));
            campSetSpriteAnimationPreset(2,3,0xffffffff,0);
            campChangeState(0x23);
            campReleaseRegisteredTouchRegions();
            campReleaseSlotTouchRegions();
            temp_v6 = 0x100020e;
            eventQueueAddUniqueIfValid(temp_v6);
          }
        }
        else {
          temp_v4 = *(char *)(temp_v5 + 2);
          if (temp_v4 != '\0') {
            temp_v11 = 0;
            temp_v12 = temp_v11;
            do {
              temp_v7 = FUN_002e26c4(temp_v11 & 0xff);
              if ((((temp_v7 != 0) && (*(char *)(temp_v7 + 1) == temp_v4)) &&
                  ((*(short *)(temp_v7 + 0x56) == 0 || (temp_v8 = gameFlagIsSet(), temp_v8 != 0)))) &&
                 ((*(short *)(temp_v7 + 0x58) == 0 || (temp_v7 = gameDataFlagTestBit(), temp_v7 != 0)))) {
                temp_v12 = temp_v12 + 1;
              }
              temp_v11 = temp_v11 + 1;
            } while ((int)temp_v11 < 0x4f);
            if ((int)temp_v12 < 2) {
              *(unsigned char *)(temp_v9 + 0xa4) = *(unsigned char *)(temp_v5 + 2);
              FUN_0020d700();
              scrollOwnerSelectIndex(temp_v9 + 0x40,0);
              *(unsigned char *)(temp_v9 + 0x32a8) = 1;
            }
          }
          campMenuRunSelectedItem();
          if ((*(char *)(temp_v5 + 2) == '\0') || (*(char *)(temp_v9 + 0x32a8) != '\0')) {
            if (*(int *)(temp_v9 + 0x1c) != 6) {
              campShowSelectedEntryHelp(0);
              temp_v15 = (*(unsigned char *)(temp_v5 + 3) & 0xf0) != 0;
              temp_v12 = (unsigned int)*(unsigned char *)(temp_v5 + 3);
              if (temp_v15) {
                temp_v12 = temp_v16;
              }
              if (temp_v15 && temp_v12 != 10) {
                messageDismissNumericBanner(1);
              }
              campReleaseRegisteredTouchRegions();
            }
          }
          else {
            temp_v7 = *(int *)(temp_v9 + 0x24);
            if (temp_v7 != 0x41) {
              if (!(temp_v7 == 0x46 || temp_v7 == 0x3d)) {
                partyPanelSetHidden(0);
                *(unsigned char *)(temp_v9 + 0xa6) = *(unsigned char *)(temp_v5 + 2);
                temp_v2 = listCursorGetRowOfChildIfUnblocked(temp_v9 + 0x40);
                *(unsigned char *)(*(char *)(temp_v9 + 0xa4) + temp_v18) = temp_v2;
                if ((*(unsigned char *)(temp_v5 + 3) & 0xf) == 0) {
                  dataTable15GetUnlockedEntryId((int)*(char *)(temp_v9 + 0xa6),0);
                  temp_v7 = FUN_002e26c4();
                  if ((*(unsigned char *)(temp_v7 + 3) & 0xf) != 0) {
                    FUN_002a5cf4();
                  }
                }
                if (*(unsigned char *)(temp_v5 + 3) >> 4 == 0) {
                  dataTable15GetUnlockedEntryId((int)*(char *)(temp_v9 + 0xa6),0);
                  temp_v5 = FUN_002e26c4();
                  if ((*(unsigned char *)(temp_v5 + 3) & 0xf0) != 0) {
                    messageDismissNumericBanner(1);
                  }
                }
                campReleaseRegisteredTouchRegions();
                campChangeState(3);
              }
              else {
                campReleaseRegisteredTouchRegions();
                buttonHelpSetText(0,0xf4f4f4ff);
                campSetSpriteAnimationPreset(2,3,0xffffffff,0);
                *(unsigned int *)(temp_v9 + 0x1c) = *(unsigned int *)(temp_v9 + 0x24);
              }
            }
            else {
              temp_v5 = stateAtF4IsActive();
              if (temp_v5 != 0) {
                campReleaseRegisteredTouchRegions();
                FUN_0038800c(4);
                FUN_00319aec(0);
                campSetSpriteAnimationPreset(2,3,0xffffffff,0);
                *(unsigned int *)(temp_v9 + 0x1c) = *(unsigned int *)(temp_v9 + 0x24);
              }
            }
          }
          eventQueueAddUniqueIfValid(0x100020e);
        }
      }
    }
    else {
      temp_v5 = gameFlagIsSet(0x520);
      if (((temp_v5 == 0) && (temp_v5 = gameFlagIsSet(0x521), temp_v5 == 0)) &&
         ((temp_v5 = gameFlagIsSet(0x526), temp_v5 == 0 && (temp_v5 = gameFlagIsSet(0x527), temp_v5 == 0)))) {
        temp_v5 = 1;
        padQueryLogicalKey();
        if (temp_v5 != 0) {
          temp_v1 = 1;
          temp_v12 = 0;
          do {
            temp_v5 = FUN_002e26c4(temp_v12 & 0xff);
            if ((temp_v5 != 0) &&
               (((((*(short *)(temp_v5 + 0x5a) != 0 && (temp_v7 = gameFlagIsSet(), temp_v7 != 0)) ||
                  (((*(short *)(temp_v5 + 0x5c) != 0 && (temp_v7 = gameFlagIsSet(), temp_v7 != 0)) ||
                   ((*(short *)(temp_v5 + 0x5e) != 0 && (temp_v7 = gameFlagIsSet(), temp_v7 != 0)))))) ||
                 ((*(short *)(temp_v5 + 0x60) != 0 && (temp_v7 = gameFlagIsSet(), temp_v7 != 0)))) ||
                ((*(short *)(temp_v5 + 0x62) != 0 && (temp_v5 = gameFlagIsSet(), temp_v5 != 0)))))) {
              temp_v1 = 0;
            }
            temp_v12 = temp_v12 + 1;
          } while ((int)temp_v12 < 0x4f);
          if (temp_v1) {
            temp_v6 = 0x100020f;
            if (((*(char *)(temp_v9 + 0xb7) == '\0') || ('\x02' < *(char *)(temp_v9 + 0xb9))) ||
               (temp_v13 || temp_v15)) {
              if (*(char *)(temp_v9 + 0xa4) != '\x01') {
                temp_v12 = 0;
                do {
                  temp_v5 = FUN_002e26c4(temp_v12 & 0xff);
                  if ((temp_v5 != 0) && ((unsigned int)*(unsigned char *)(temp_v5 + 2) == (int)*(char *)(temp_v9 + 0xa4)))
                  {
                    *(unsigned char *)(temp_v9 + 0xa6) = *(unsigned char *)(temp_v5 + 1);
                    break;
                  }
                  temp_v12 = temp_v12 + 1;
                } while ((int)temp_v12 < 0x4f);
                if ((*(unsigned char *)(temp_v5 + 3) & 0xf) != 0) {
                  dataTable15GetUnlockedEntryId((int)*(char *)(temp_v9 + 0xa4),
                               (int)*(char *)(*(char *)(temp_v9 + 0xa4) + temp_v18));
                  temp_v7 = FUN_002e26c4();
                  if ((*(unsigned char *)(temp_v7 + 3) & 0xf) == 0) {
                    FUN_002a5cf4();
                  }
                }
                if ((*(unsigned char *)(temp_v5 + 3) & 0xf0) != 0) {
                  dataTable15GetUnlockedEntryId((int)*(char *)(temp_v9 + 0xa4),
                               (int)*(char *)(*(char *)(temp_v9 + 0xa4) + temp_v18));
                  temp_v5 = FUN_002e26c4();
                  if (*(unsigned char *)(temp_v5 + 3) >> 4 == 0) {
                    messageDismissNumericBanner(1);
                  }
                }
                temp_v5 = dataTable15GetUnlockedEntryId((int)*(char *)(temp_v9 + 0xa4),
                                     (int)*(char *)(*(char *)(temp_v9 + 0xa4) + temp_v18));
                temp_v7 = dataTable15GetUnlockedEntryId((int)*(char *)(temp_v9 + 0xa6),
                                     (int)*(char *)(*(char *)(temp_v9 + 0xa6) + temp_v18));
                if (((temp_v5 == 0x48 || temp_v5 == 0x49) || (temp_v5 == 0x4a || temp_v5 == 0x4b)) ||
                   ((temp_v5 == 0x4c || temp_v5 == 0x4d) || temp_v5 == 0x4e)) {
                  temp_v8 = temp_v7;
                  FUN_003a5094();
                  if (temp_v8 != 0) {
                    campReleaseRegisteredTouchRegions();
                    *(unsigned int *)(temp_v9 + 0x1c) = 0x41;
                    temp_v9 = g_campCecEdit;
                    if (g_campCecEdit == 0) {
                      return;
                    }
                    if (*(int *)(g_campCecEdit + 0xe8) != 0x10) {
                      return;
                    }
                    *(unsigned int *)(g_campCecEdit + 0xe8) = 0xffffffff;
                    *(unsigned int *)(temp_v9 + 0xec) = 0x11;
                    *(unsigned int *)(temp_v9 + 0xf8) = 2;
                    *(unsigned int *)(temp_v9 + 0x18c) = 0;
                    buttonHelpSetPreset(0xe4);
                    temp_v9 = DAT_0057f0c8;
                    *(unsigned int *)(DAT_0057f0c8 + 0x5ec) = 0xf4f4f4ff;
                    *(unsigned int *)(temp_v9 + 0x670) = 0;
                    *(unsigned char *)(temp_v9 + 0x674) = 0xff;
                    *(unsigned char *)(temp_v9 + 0x5ea) = 0;
                    return;
                  }
                  FUN_0038800c(0);
                  campCecSetObjectValue(0);
                }
                if (((temp_v5 == 0x3a || temp_v5 == 0x3b) || (temp_v5 == 0x3c || temp_v5 == 0x3d)) ||
                   ((temp_v5 == 0x3e || temp_v5 == 0x3f) || temp_v5 == 0x40)) {
                  temp_v8 = campCecEditRun();
                  if (temp_v8 == 0) {
                    return;
                  }
                  campCecEditReset();
                  temp_v8 = FUN_0034919c();
                  if (temp_v8 == 0) {
                    messageBannerInitCounter(1,0);
                    messageRestoreBanner();
                    FUN_002f78a0(temp_v9);
                  }
                }
                campChangeState(3);
                if (((temp_v5 == 0x34 || temp_v5 == 0x35) || (temp_v5 == 0x36 || temp_v5 == 0x37)) ||
                   (temp_v5 == 0x38 || temp_v5 == 0x39)) {
                  campCecDestroyOverlay(0);
                  FUN_0026f7f0();
                  temp_v8 = FUN_0034919c();
                  if (temp_v8 == 0) {
                    messageBannerInitCounter(1,0);
                    messageRestoreBanner();
                    FUN_002f78a0(temp_v9);
                  }
                  FUN_002c39dc(1,0,0xffffffff);
                  FUN_00284ee4(1);
                }
                if ((temp_v7 == 7) &&
                   (((temp_v5 == 0x23 || temp_v5 == 0x24 || (temp_v5 == 0x30 || temp_v5 == 0x31)) ||
                    (temp_v5 == 0x26 || temp_v5 == 0x32)))) {
                  FUN_002a7b74();
                  uniteStartOrQueueRequest(0x10);
                  campChangeState(0x21);
                  temp_v20 = 1;
                  buttonHelpSetPreset(0xa0);
                }
                if (((temp_v5 == 0x2c || temp_v5 == 0x2d) || (temp_v5 == 0x2e || temp_v5 == 0x2f)) &&
                   (temp_v5 = uniteRequestGet(), temp_v5 != 0)) {
                  FUN_002a7b74();
                  uniteStartOrQueueRequest(0);
                }
                eventQueueAddUniqueIfValid(0x100020f);
              }
              else {
                campSetSpriteAnimationPreset(2,3,0xffffffff,0);
                FUN_002a5cf4();
                messageDismissNumericBanner(1);
                campChangeState(0x33);
              }
              campReleaseRegisteredTouchRegions();
            }
            else {
              *(unsigned char *)(temp_v9 + 0xb9) = 3;
              eventQueueAddUniqueIfValid(temp_v6);
            }
          }
        }
        else if ((*(char *)(temp_v9 + 0xb7) != '\0') &&
                ((temp_v4 = *(char *)(temp_v9 + 0xb9), '\x02' >= temp_v4 || (temp_v1)))) {
          temp_v5 = gameFlagIsSet(0x458);
          if (temp_v5 != 0) {
            temp_v5 = 5;
            padQueryLogicalKey(5,1);
            if (temp_v5 != 0) {
              temp_v3 = *(char *)(temp_v9 + 0xb9) - '\x01';
              *(char *)(temp_v9 + 0xb9) = temp_v3;
              while (-1 < temp_v3) {
                if ((temp_v3 == '\x03') ||
                   (puVar10 = &temp_v16,
                   uniteBuildResultUnitRecord(&temp_v16,(int)*(char *)(temp_v9 + 0xb9),
                                (int)*(char *)(temp_v9 + 0xb8)), puVar10 != (unsigned int *)0x0))
                goto LAB_003dda0c;
                temp_v3 = *(char *)(temp_v9 + 0xb9) - '\x01';
                *(char *)(temp_v9 + 0xb9) = temp_v3;
              }
              *(unsigned char *)(temp_v9 + 0xb9) = 3;
LAB_003dda0c:
              temp_v3 = *(char *)(temp_v9 + 0xb9);
              if (temp_v3 != temp_v4) {
                FUN_0023b45c(0);
                temp_v6 = 0x100020d;
                eventQueueAddUniqueIfValid(temp_v6);
              }
            }
            else {
              temp_v5 = 6;
              padQueryLogicalKey(6,1);
              if (temp_v5 != 0) {
                temp_v3 = *(char *)(temp_v9 + 0xb9) + '\x01';
                *(char *)(temp_v9 + 0xb9) = temp_v3;
                if ('\x03' < temp_v3) {
                  *(unsigned char *)(temp_v9 + 0xb9) = 0;
                }
                while ((temp_v3 != '\x03' &&
                       (puVar10 = &temp_v16,
                       uniteBuildResultUnitRecord(&temp_v16,(int)*(char *)(temp_v9 + 0xb9),
                                    (int)*(char *)(temp_v9 + 0xb8)), puVar10 == (unsigned int *)0x0))) {
                  temp_v3 = *(char *)(temp_v9 + 0xb9) + '\x01';
                  *(char *)(temp_v9 + 0xb9) = temp_v3;
                  if ('\x03' < temp_v3) {
                    *(unsigned char *)(temp_v9 + 0xb9) = 0;
                  }
                }
                temp_v3 = *(char *)(temp_v9 + 0xb9);
                if (temp_v3 != temp_v4) {
                  FUN_0023b45c(0);
                  temp_v6 = 0x100020d;
                  eventQueueAddUniqueIfValid(temp_v6);
                }
              }
              else {
                temp_v5 = 4;
                padQueryLogicalKey(4,1);
                if (temp_v5 != 0) {
                  temp_v4 = *(char *)(temp_v9 + 0xb8) - '\x01';
                  *(char *)(temp_v9 + 0xb8) = temp_v4;
                  if (temp_v4 < '\0') {
                    temp_v2 = 2;
                    *(unsigned char *)(temp_v9 + 0xb8) = temp_v2;
                  }
                  FUN_0023b45c(0);
                  temp_v6 = 0x100020d;
                  eventQueueAddUniqueIfValid(temp_v6);
                }
                else {
                  temp_v5 = 3;
                  padQueryLogicalKey(3,1);
                  if (temp_v5 != 0) {
                    temp_v4 = *(char *)(temp_v9 + 0xb8) + '\x01';
                    *(char *)(temp_v9 + 0xb8) = temp_v4;
                    if ('\x02' < temp_v4) {
                      temp_v2 = 0;
                      *(unsigned char *)(temp_v9 + 0xb8) = temp_v2;
                    }
                    FUN_0023b45c(0);
                    temp_v6 = 0x100020d;
                    eventQueueAddUniqueIfValid(temp_v6);
                  }
                }
              }
            }
          }
        }
        else if (*(char *)(temp_v9 + 0xb9) == '\x03') {
          if (*(char *)(temp_v9 + 0xb7) != '\0') {
            temp_v5 = 5;
            padQueryLogicalKey(5,1);
            if (((temp_v5 == 0) || (temp_v13)) || (temp_v15)) {
              if (*(char *)(temp_v9 + 0xb7) != '\0') {
                temp_v5 = 6;
                padQueryLogicalKey(6,1);
                if (((temp_v5 == 0) || (temp_v13)) || (temp_v15)) {
                  temp_v5 = temp_v9 + 0x40;
                  gridNavigationHandleConfirm(temp_v5,1);
                  if (temp_v5 != 0 || temp_v13) {
                    temp_v2 = listCursorGetRowOfChildIfUnblocked(temp_v9 + 0x40);
                    *(unsigned char *)(*(char *)(temp_v9 + 0xa4) + temp_v18) = temp_v2;
                    temp_v6 = listCursorGetRowOfChildIfUnblocked(temp_v9 + 0x40);
                    temp_v5 = dataTable15GetUnlockedEntryId((int)*(char *)(temp_v9 + 0xa4),temp_v6);
                    temp_v6 = dataTable15Sub0FindEntry();
                    buttonHelpSetText(temp_v6,0xf4f4f4ff);
                    if (temp_v5 == 0x2f) {
                      screenSetColor670(0x48c722ff,1,0x12,0x15);
                    }
                  }
                }
                else {
                  temp_v3 = *(char *)(temp_v9 + 0xb9);
                  temp_v4 = temp_v3 + '\x01';
                  *(char *)(temp_v9 + 0xb9) = temp_v4;
                  if ('\x03' < temp_v4) {
                    *(unsigned char *)(temp_v9 + 0xb9) = 0;
                  }
                  while ((temp_v4 != '\x03' &&
                         (puVar10 = &temp_v16,
                         uniteBuildResultUnitRecord(&temp_v16,(int)*(char *)(temp_v9 + 0xb9),
                                      (int)*(char *)(temp_v9 + 0xb8)), puVar10 == (unsigned int *)0x0))) {
                    temp_v4 = *(char *)(temp_v9 + 0xb9) + '\x01';
                    *(char *)(temp_v9 + 0xb9) = temp_v4;
                    if ('\x03' < temp_v4) {
                      *(unsigned char *)(temp_v9 + 0xb9) = 0;
                    }
                  }
                  if (*(char *)(temp_v9 + 0xb9) != temp_v3) {
                    temp_v6 = 0x100020d;
                    eventQueueAddUniqueIfValid(temp_v6);
                  }
                }
              }
              else {
                temp_v5 = temp_v9 + 0x40;
                gridNavigationHandleConfirm(temp_v5,1);
                if (temp_v5 != 0 || temp_v13) {
                  temp_v2 = listCursorGetRowOfChildIfUnblocked(temp_v9 + 0x40);
                  *(unsigned char *)(*(char *)(temp_v9 + 0xa4) + temp_v18) = temp_v2;
                  temp_v6 = listCursorGetRowOfChildIfUnblocked(temp_v9 + 0x40);
                  temp_v5 = dataTable15GetUnlockedEntryId((int)*(char *)(temp_v9 + 0xa4),temp_v6);
                  temp_v6 = dataTable15Sub0FindEntry();
                  buttonHelpSetText(temp_v6,0xf4f4f4ff);
                  if (temp_v5 == 0x2f) {
                    screenSetColor670(0x48c722ff,1,0x12,0x15);
                  }
                }
              }
            }
            else {
              temp_v3 = *(char *)(temp_v9 + 0xb9);
              temp_v4 = temp_v3 - '\x01';
              *(char *)(temp_v9 + 0xb9) = temp_v4;
              while (-1 < temp_v4) {
                if ((temp_v4 == '\x03') ||
                   (puVar10 = &temp_v16,
                   uniteBuildResultUnitRecord(&temp_v16,(int)*(char *)(temp_v9 + 0xb9),
                                (int)*(char *)(temp_v9 + 0xb8)), puVar10 != (unsigned int *)0x0))
                goto LAB_003ddbfc;
                temp_v4 = *(char *)(temp_v9 + 0xb9) - '\x01';
                *(char *)(temp_v9 + 0xb9) = temp_v4;
              }
              *(unsigned char *)(temp_v9 + 0xb9) = 3;
LAB_003ddbfc:
              if (*(char *)(temp_v9 + 0xb9) == temp_v3) goto LAB_003ddd08;
              temp_v6 = 0x100020d;
              eventQueueAddUniqueIfValid(temp_v6);
            }
          }
          else {
            temp_v5 = temp_v9 + 0x40;
            gridNavigationHandleConfirm(temp_v5,1);
            if (temp_v5 != 0 || temp_v13) {
              temp_v2 = listCursorGetRowOfChildIfUnblocked(temp_v9 + 0x40);
              *(unsigned char *)(*(char *)(temp_v9 + 0xa4) + temp_v18) = temp_v2;
              temp_v6 = listCursorGetRowOfChildIfUnblocked(temp_v9 + 0x40);
              temp_v5 = dataTable15GetUnlockedEntryId((int)*(char *)(temp_v9 + 0xa4),temp_v6);
              temp_v6 = dataTable15Sub0FindEntry();
              buttonHelpSetText(temp_v6,0xf4f4f4ff);
              if (temp_v5 == 0x2f) {
                screenSetColor670(0x48c722ff,1,0x12,0x15);
              }
            }
          }
        }
      }
    }
  }
LAB_003ddd08:
  if (*(char *)(temp_v9 + 0xb7) == '\0') {
    return;
  }
  if (temp_v20 == 0) {
    if ((!temp_v13) || (temp_v5 = gameStateIsNotTransitioning(), temp_v5 != 0)) {
      if (*(char *)(temp_v9 + 0xb9) == '\x03') {
        if (temp_v0 == '\x03') {
          return;
        }
        FUN_002a7b74();
        uniteStartOrQueueRequest(0);
        buttonHelpSetPreset(0x51);
        temp_v6 = listCursorGetRowOfChildIfUnblocked(temp_v9 + 0x40);
        temp_v9 = dataTable15GetUnlockedEntryId((int)*(char *)(temp_v9 + 0xa4),temp_v6);
        temp_v6 = dataTable15Sub0FindEntry();
        buttonHelpSetText(temp_v6,0xf4f4f4ff);
        if (temp_v9 == 0x2f) {
          screenSetColor670(0x48c722ff,1,0x12,0x15);
        }
        FUN_0033449c(0);
        FUN_0037e1b0(0xffffffff,1);
        statusPanelClose();
        return;
      }
      if ((*(char *)(temp_v9 + 0xb9) != temp_v0) && (temp_v0 == '\x03')) {
        temp_v5 = gameFlagIsSet(0x458);
        if ((temp_v5 == 0) && (temp_v5 = uniteRequestGet(), temp_v5 != 0x1a)) {
          FUN_002a7b74();
          uniteStartOrQueueRequest(0x1a);
          buttonHelpSetPreset(0xa0);
        }
        else {
          FUN_002a7b74();
          buttonHelpSetPreset(0x52);
          FUN_0037e1b0((int)*(char *)(temp_v9 + 0xb8),1);
          gameGlobalsSetOverlayActive(1);
          unitStatusResetSpriteState();
        }
      }
      temp_v5 = gameStateIsNotTransitioning();
      if (temp_v5 == 0) {
        return;
      }
      if (*(int *)(temp_v9 + 0x1c) != 6) {
        return;
      }
      temp_v5 = FUN_0022e714();
      if (temp_v5 != 0) {
        return;
      }
      uniteBuildResultUnitRecord(&temp_v16,(int)*(char *)(temp_v9 + 0xb9),(int)*(char *)(temp_v9 + 0xb8));
      if (puVar12 == (unsigned int *)0x0) {
        return;
      }
      if (*(char *)(temp_v9 + 0xb8) != '\0') {
        FUN_003343c0();
        FUN_0033449c(0);
        statusDisplayBindUnitRecord(&temp_v16,0,1);
      }
      else {
        FUN_0033449c(1);
        FUN_0031f718((int)temp_v19,0);
        objBInitBlock19D0(&temp_v16,1,0);
        FUN_003343c0(0);
      }
      FUN_0032d0c8(0,1,temp_v19,&temp_v16);
      FUN_0037e1b0((int)*(char *)(temp_v9 + 0xb8),1);
      statusPanelSetOpen(1);
      return;
    }
    temp_v9 = uniteRequestGet();
    if (temp_v9 != 0x10) {
      FUN_002a7b74();
      uniteStartOrQueueRequest(0);
    }
    FUN_0033449c(0);
    FUN_0037e1b0(0xffffffff,1);
  }
  statusPanelClose();
  FUN_0023b45c(0);
  return;
}

} /* extern "C" */
