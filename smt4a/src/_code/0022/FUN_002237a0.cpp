/* NON_MATCHING: romwright 0.5.0 decompilation of `FUN_002237a0` (_code @ 0x2237a0, 0x800 bytes) from smt4a.cxi.
 * build.py compiles it with the retail compiler and objdiff compares it with the retail bytes: remove this marker once it matches. */
#include "romwright_types.h"
#include "util/Random.h"
#include "game/GameStateA.h"
#include "code/Code0014.h"
#include "code/Code0015.h"
#include "map/PopupStateA.h"

extern "C" {


int voiceRequestPlayFileByName(...);
int eventQueueAddUnique(...);
int FUN_00234880(void);
int popupTryStartStory(void);
int mapIfStart(void);
int popupQueueInsertUnique(...);
int FUN_00312af0(void);
int mapIfStartNavigation(...);

/* stack frame of void: 1 slot(s), 4 byte(s) */
typedef struct {
    unsigned int sp20; /* 0x20: local_20 */
} void_stack;





extern int saveSlotFindSelected(void);
/* Supplied declaration required: voiceRequestPlayFileByName. */
/* Supplied declaration required: eventQueueAddUnique. */
/* Supplied declaration required: FUN_00234880. */
/* Supplied declaration required: popupTryStartStory. */
/* Supplied declaration required: mapIfStart. */
/* Supplied declaration required: popupQueueInsertUnique. */
/* Supplied declaration required: FUN_00312af0. */
extern int lmapSceneGetUnk0(void);
extern int popupHasActiveValue(void);
extern int countNonZeroRecords24(void);
/* Supplied declaration required: mapIfStartNavigation. */


void FUN_002237a0(void)

{
/* irregular: 7 goto(s); 8 native warning(s); review required */
  const char **message;
  PopupStateA *popup;
  unsigned int temp_v0;
  unsigned int temp_v1;
  int temp_v2;
  int temp_v3;
  
  temp_v0 = messageVoiceFlagsGet();
  popup = g_popupState;
  temp_v0 = temp_v0 | 4;
  temp_v3 = 0;
  switch(g_popupState->state) {
  case 0:
    g_gameState.unk3F2 = 0;
    FUN_00312af0();
  default:
    break;
  case 2:
    g_popupState->timer = g_popupState->timer + 1;
    temp_v2 = saveSlotFindSelected();
    popup = g_popupState;
    if (temp_v2 == 0) break;
    if (g_popupState->timer == 2) {
      message = &g_popupState->message;
      if (*message != NULL) {
        if (g_popupState->speakerId == 0) {
          g_popupState->speakerId = 0xae;
        }
        mapIfStartNavigation(popup->speakerId,*message,1,0,0);
        temp_v1 = messageVoiceBankGet();
        voiceRequestPlayFileByName(g_popupState->messageData,temp_v1,temp_v0,1);
        g_gameState.unk3F2 = 1;
        goto LAB_002238e8;
      }
    }
    else {
LAB_002238e8:
      if ((g_popupState->timer >= 6) && (temp_v2 = popupHasActiveValue(), temp_v2 == 0)) {
        g_gameState.unk3F2 = 0;
      }
    }
    temp_v2 = popupHasActiveValue();
    if (temp_v2) {
      temp_v3 = -0x3c;
    }
    if (g_popupState->timer <= temp_v3 + 0x5a) break;
    popup = g_popupState;
    g_popupState->state = 0;
    popup->timer = 0;
    break;
  case 3:
    temp_v2 = g_popupState->timer;
    g_popupState->timer = temp_v2 + 1;
    if (temp_v2 + 1 == 2) {
      if (popup->message != 0) {
        if (popup->speakerId == 0) {
          popup->speakerId = 0xae;
        }
        mapIfStartNavigation(popup->speakerId,popup->message,1,0,0);
        temp_v1 = messageVoiceBankGet();
        voiceRequestPlayFileByName(g_popupState->messageData,temp_v1,temp_v0,1);
        g_gameState.unk3F2 = 1;
        goto LAB_002239b8;
      }
    }
    else {
LAB_002239b8:
      if (g_popupState->timer >= 6) {
        g_gameState.unk3F2 = 0;
      }
    }
    temp_v2 = popupHasActiveValue();
    if (temp_v2 != 0) {
      temp_v3 = -0x3c;
    }
    if (g_popupState->timer <= temp_v3 + 0x5a) break;
    popup = g_popupState;
    g_popupState->state = 0;
    popup->timer = 0;
    break;
  case 4:
    temp_v2 = g_popupState->timer;
    g_popupState->timer = temp_v2 + 1;
    if (temp_v2 + 1 == 2) {
      if (popup->message != 0) {
        if (popup->speakerId == 0) {
          popup->speakerId = 0xae;
        }
        mapIfStartNavigation(popup->speakerId,popup->message,1,0,0);
        temp_v1 = messageVoiceBankGet();
        voiceRequestPlayFileByName(g_popupState->messageData,temp_v1,temp_v0,1);
        g_gameState.unk3F2 = 1;
        goto LAB_00223a7c;
      }
    }
    else {
LAB_00223a7c:
      if ((g_popupState->timer >= 6) && (temp_v2 = popupHasActiveValue(), temp_v2 == 0)) {
        g_gameState.unk3F2 = 0;
      }
    }
    temp_v2 = popupHasActiveValue();
    if (temp_v2 != 0) {
      temp_v3 = -0x3c;
    }
    if (g_popupState->timer <= temp_v3 + 0x5a) break;
    popup = g_popupState;
    g_popupState->state = 0;
    popup->timer = 0;
    break;
  case 5:
  case 6:
  case 7:
  case 9:
  case 10:
  case 0xb:
  case 0xc:
  case 0x11:
  case 0x16:
    temp_v2 = g_popupState->timer;
    g_popupState->timer = temp_v2 + 1;
    if (temp_v2 + 1 == 2) {
      if (popup->message != 0) {
        if (popup->speakerId == 0) {
          popup->speakerId = 0xae;
        }
        mapIfStartNavigation(popup->speakerId,popup->message,1,0,0);
        temp_v1 = messageVoiceBankGet();
        voiceRequestPlayFileByName(g_popupState->messageData,temp_v1,temp_v0,1);
        g_gameState.unk3F2 = 1;
        goto LAB_00223b4c;
      }
    }
    else {
LAB_00223b4c:
      if ((g_popupState->timer >= 6) && (temp_v2 = popupHasActiveValue(), temp_v2 == 0)) {
        g_gameState.unk3F2 = 0;
      }
    }
    temp_v2 = popupHasActiveValue();
    if (temp_v2 != 0) {
      temp_v3 = -0x3c;
    }
    if (g_popupState->timer <= temp_v3 + 0x5a) break;
    popup = g_popupState;
    g_popupState->state = 0;
    popup->timer = 0;
    break;
  case 8:
    temp_v2 = g_popupState->timer;
    g_popupState->timer = temp_v2 + 1;
    if (temp_v2 + 1 == 8) {
      if (popup->message != 0) {
        if (popup->speakerId == 0) {
          popup->speakerId = 0xae;
        }
        mapIfStartNavigation(popup->speakerId,popup->message,0,0,1);
        temp_v1 = messageVoiceBankGet();
        voiceRequestPlayFileByName(g_popupState->messageData,temp_v1,temp_v0,1);
        g_gameState.unk3F2 = 1;
        goto LAB_00223cf4;
      }
      temp_v2 = popupHasActiveValue();
      if (temp_v2 == 0) {
        g_gameState.unk3F2 = 0;
      }
    }
    else {
LAB_00223cf4:
      if (g_popupState->timer >= 6) {
        temp_v2 = popupHasActiveValue();
        if (temp_v2 == 0) {
          g_gameState.unk3F2 = 0;
        }
      }
    }
    temp_v2 = popupHasActiveValue();
    if (temp_v2 != 0) {
      temp_v3 = -0x3c;
    }
    if (g_popupState->timer <= temp_v3 + 0x5a) break;
    popup = g_popupState;
    g_popupState->state = 0;
    popup->timer = 0;
    break;
  case 0xd:
  case 0xe:
  case 0x10:
  case 0x13:
  case 0x18:
    temp_v2 = g_popupState->timer;
    g_popupState->timer = temp_v2 + 1;
    if (temp_v2 + 1 != 2) {
LAB_00223df0:
      if ((g_popupState->timer >= 6) && (temp_v2 = popupHasActiveValue(), temp_v2 == 0)) {
        g_gameState.unk3F2 = 0;
      }
    }
    else if (popup->message != 0) {
      mapIfStart();
      if (g_popupState->state == 0xd) {
        temp_v1 = 0x10000ba;
      }
      else {
        temp_v1 = 0x1000212;
      }
      eventQueueAddUnique(temp_v1);
      g_gameState.unk3F2 = 1;
      goto LAB_00223df0;
    }
    temp_v2 = popupHasActiveValue();
    if (temp_v2 != 0) {
      temp_v3 = -0x3c;
    }
    if (g_popupState->timer <= temp_v3 + 0x5a) break;
    popup = g_popupState;
    g_popupState->state = 0;
    popup->timer = 0;
    break;
  case 0xf:
  case 0x12:
    temp_v2 = g_popupState->timer;
    g_popupState->timer = temp_v2 + 1;
    if (temp_v2 + 1 == 2) {
      if (popup->message != 0) {
        if (popup->speakerId == 0) {
          popup->speakerId = 0xae;
        }
        mapIfStartNavigation(popup->speakerId,popup->message,1,1,0);
        temp_v1 = messageVoiceBankGet();
        voiceRequestPlayFileByName(g_popupState->messageData,temp_v1,temp_v0,1);
        g_gameState.unk3F2 = 1;
        goto LAB_00223c28;
      }
    }
    else {
LAB_00223c28:
      if ((g_popupState->timer >= 6) && (temp_v2 = popupHasActiveValue(), temp_v2 == 0)) {
        g_gameState.unk3F2 = 0;
      }
    }
    temp_v2 = popupHasActiveValue();
    if (temp_v2 != 0) {
      temp_v3 = -0x3c;
    }
    if (g_popupState->timer <= temp_v3 + 0x5a) break;
    popup = g_popupState;
    g_popupState->state = 0;
    popup->timer = 0;
    break;
  case 0x14:
  case 0x15:
    temp_v3 = g_popupState->timer;
    g_popupState->timer = temp_v3 + 1;
    if (temp_v3 + 1 == 2) {
      if (popup->message == 0) break;
      if (popup->speakerId == 0) {
        popup->speakerId = 0xae;
      }
      mapIfStartNavigation(popup->speakerId,popup->message,1,0,0);
      temp_v1 = messageVoiceBankGet();
      voiceRequestPlayFileByName(g_popupState->messageData,temp_v1,temp_v0,1);
    }
    if (g_popupState->timer < 0x5b) break;
    popup = g_popupState;
    g_popupState->state = 0;
    popup->timer = 0;
    break;
  case 0x17:
    temp_v3 = g_popupState->timer;
    g_popupState->timer = temp_v3 + 1;
    if ((temp_v3 + 1 == 2) && (popup->message != 0)) {
      mapIfStartNavigation(popup->speakerId,popup->message,0,0,0);
      temp_v1 = messageVoiceBankGet();
      voiceRequestPlayFileByName(g_popupState->messageData,temp_v1,temp_v0,1);
    }
    break;
  }
  temp_v3 = lmapSceneGetUnk0();
  if ((temp_v3 == 1) && (g_gameState.unk2E8 = g_gameState.unk2E8 + 1, g_gameState.unk2E8 >= 27000)) {
    if (g_popupState->state == 0) {
      popupTryStartStory();
      FUN_00234880();
      g_gameState.unk2E8 = 0;
      if ((g_popupState->state != 0 && g_popupState->state != 0x12) &&
         (temp_v3 = randRange(99), temp_v3 + 1 < 0xb)) {
        popupQueueInsertUnique(0x12);
      }
    } else {
      g_gameState.unk2E8 = 0;
    }
  }
  temp_v3 = countNonZeroRecords24();
  if (temp_v3 >= 6) {
    g_gameState.popupElapsedFrames = g_gameState.popupElapsedFrames + 1;
  }
  else {
    g_gameState.popupElapsedFrames = 0;
  }
  return;
}

} /* extern "C" */
