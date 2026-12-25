#include "romwright_types.h"
#include "shop/shopMain.h"

extern "C" {

int buttonHelpSetPreset(...);
int buttonHelpSetText(int, unsigned int);
int screenStartOrClear(...);

/* stack frame of param_3: 1 slot(s), 4 byte(s) */
typedef struct {
    unsigned int sp8; /* 0x8: local_8 */
} param_3_stack;

/* Supplied declaration required: buttonHelpSetPreset. */
/* Supplied declaration required: buttonHelpSetText. */
extern int partyPanelIsOutsideDialogState(void);
/* Supplied declaration required: screenStartOrClear. */


void FUN_0049d140(int param_1,unsigned int param_2,unsigned char param_3)

{
/* irregular: 3 native warning(s); review required */
  unsigned int temp_v0;
  int temp_v1;
  unsigned int temp_v2;
  
  *(char *)(param_1 + 4) = (char)param_2;
  *(unsigned char *)(param_1 + 5) = param_3;
  switch(param_2) {
  case 0:
    buttonHelpSetPreset(*(unsigned int *)(param_1 + 0x46c) & 0xffff);
    buttonHelpSetText(0,0xf4f4f4ff);
    break;
  case 2:
    buttonHelpSetPreset(0x106);
    buttonHelpSetText(0,0xf4f4f4ff);
    break;
  case 3:
    buttonHelpSetPreset(0x106);
    temp_v0 = *(unsigned int *)(param_1 + 0xc);
    temp_v2 = 0;
    screenStartOrClear(temp_v0,temp_v2);
    break;
  case 4:
  case 6:
    buttonHelpSetPreset(0x107);
    temp_v0 = *(unsigned int *)(param_1 + 0xc);
    temp_v2 = 1;
    screenStartOrClear(temp_v0,temp_v2);
    break;
  case 7:
  case 8:
  case 9:
    buttonHelpSetPreset(0x115);
    screenStartOrClear(*(unsigned int *)(param_1 + 0xc),1);
    break;
  case 10:
    buttonHelpSetText(0,0xf4f4f4ff);
    return;
  }
  temp_v1 = partyPanelIsOutsideDialogState();
  if (temp_v1 != 0) {
    return;
  }
  buttonHelpSetText(0,0xf4f4f4ff);
  return;
}

} /* extern "C" */
